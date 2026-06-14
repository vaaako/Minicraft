#include "world/worldgen.hpp"
#include "world/mapdata.hpp"
#include "world/noisegen.hpp"
#include "world/tiles/tile.hpp"

#include <cstring>
#include <oslib/oslib.h>

Random* WorldGen::random = nullptr;

WorldGen::WorldGen(const u32 w, const u32 h) noexcept : w(w), h(h) {}

MapData WorldGen::create_and_validate_top_map() noexcept {
	while(true) {
		MapData result = this->create_top_map();

		// Count how many tiles of each type were generated
		u32 count[256] = {0};
		for(u32 i = 0; i < this->w * this->h; i++) count[result.tiles[i]]++;

		// Reject map if minimum criteria wasn't achived
		if(count[Tile::TILE_ROCK]       < 100) { delete[] result.tiles; delete[] result.data; continue; }
		if(count[Tile::TILE_SAND]       < 100) { delete[] result.tiles; delete[] result.data; continue; }
		if(count[Tile::TILE_GRASS]      < 100) { delete[] result.tiles; delete[] result.data; continue; }
		if(count[Tile::TILE_TREE]       < 100) { delete[] result.tiles; delete[] result.data; continue; }
		if(count[Tile::TILE_STAIR_DOWN] <   2) { delete[] result.tiles; delete[] result.data; continue; }

		return result;
	}
}

MapData WorldGen::create_top_map() const noexcept {
	// noise1, noise2 = feature_size 32 = large terrain (val)
	// mnoise1, mnoise2, mnoise3 = feature_size 16 = fine details (mval)
	//
	// Per tile logic:
	// val = |noise1 - noise2| * 3 - 2
	// mval = ||mnoise1 - mnoise2| - mnoise3| * 3 - 2
	//
	// Apply 'dist' which makes the borders become water
	// 'val < -0.5': water
	// 'val > 0.5 && mval < -1.5': rock
	// everything else: grass

	NoiseGen mnoise1 = NoiseGen(w, h, 16);
	NoiseGen mnoise2 = NoiseGen(w, h, 16);
	NoiseGen mnoise3 = NoiseGen(w, h, 16);
	NoiseGen noise1  = NoiseGen(w, h, 32);
	NoiseGen noise2  = NoiseGen(w, h, 32);

	u8* tiles = new u8[w * h];
	u8* data  = new u8[w * h];
	std::memset(data, 0, w * h * sizeof(u8));

	for(u32 y = 0; y < h; y++) {
		for(u32 x = 0; x < w; x++) {
			const u32 i = x + y * w;

			// Combine noise layers to get terrain and mountain values
			float val  = oslAbs(noise1.values[i] - noise2.values[i]) * 3 - 2;
			float mval = oslAbs(mnoise1.values[i] - mnoise2.values[i]);
			mval       = oslAbs(mval - mnoise3.values[i]) * 3 - 2;

			// Calculate distancee from center to force water at edges
			float xd = oslAbs(x / (w - 1.0f) * 2 - 1);
			float yd = oslAbs(y / (h - 1.0f) * 2 - 1);
			float dist = (xd >= yd) ? xd : yd;
			
			// Sharpen the distance falloff toward edges
			if(dist != 1.0f) {
				// oslPowf gives the wrong result (??)
				dist *= dist; // x^2
				dist *= dist; // x^4
				dist *= dist; // x^8
				dist *= dist; // x^16
			}

			val = val + 1 - dist * 20;

			// Assign base tile type
			if(val < -0.5f) {
				tiles[i] = Tile::TILE_WATER;
			} else if(val > 0.5f && mval < -1.5f) {
				tiles[i] = Tile::TILE_ROCK;
			} else {
				tiles[i] = Tile::TILE_GRASS;
			}
		}
	}

	// Scatter sand patches across grass tiles.
	// This generates organic and irregular sand points
	for(u32 i = 0; i < w * h / 2800; i++) { // How many sand center there is
		const s32 xs = WorldGen::random->next_int(w);
		const s32 ys = WorldGen::random->next_int(h);
		// Groups around this center
		for(u32 k = 0; k < 10; k++) {
			const s32 x = xs + WorldGen::random->next_int(21) - 10; // Dislocate up to 10 tiles
			const s32 y = ys + WorldGen::random->next_int(21) - 10;
			// Random points on sub-patches
			for(u32 j = 0; j < 100; j++) {
				const s32 xo = x + WorldGen::random->next_int(5) - WorldGen::random->next_int(5);
				const s32 yo = y + WorldGen::random->next_int(5) - WorldGen::random->next_int(5);
				// 3x3 square around each point
				for(s32 yy = yo - 1; yy <= yo + 1; yy++) {
					for(s32 xx = xo - 1; xx <= xo + 1; xx++) {
						if((xx >= 0 && yy >= 0) && ( xx < w && yy < h)) {
							if(tiles[xx + yy * w] == Tile::TILE_GRASS)
								tiles[xx + yy * w] = Tile::TILE_SAND;
						}
					}
				}
			}
		}
	}

	// Scatter tree patches across grass tiles
	for(u32 i = 0; i < w * h / 400; i++) {
		const u32 x = WorldGen::random->next_int(w);
		const u32 y = WorldGen::random->next_int(h);
		// Tree points
		for(u32 j = 0; j < 200; j++) {
			const s32 xx = x + WorldGen::random->next_int(15) - WorldGen::random->next_int(15);
			const s32 yy = y + WorldGen::random->next_int(15) - WorldGen::random->next_int(15);
			if((xx >= 0 && yy >= 0) && (xx < w && yy < h)) {
				if(tiles[xx + yy * w] == Tile::TILE_GRASS)
					tiles[xx + yy * w] = Tile::TILE_TREE;
			}
		}
	}

	// Scatter flower patches across grass tiles
	for(u32 i = 0; i < w * h / 400; i++) {
		const u32 x = WorldGen::random->next_int(w);
		const u32 y = WorldGen::random->next_int(h);

		// Each patch has a fixed base color, with random variation per flower
		const u32 col = WorldGen::random->next_int(4);
		for(u32 j = 0; j < 30; j++) {
			const s32 xx = x + WorldGen::random->next_int(5) - WorldGen::random->next_int(5);
			const s32 yy = y + WorldGen::random->next_int(5) - WorldGen::random->next_int(5);
			if((xx >= 0 && yy >= 0) && (xx < w && yy < h)) {
				if(tiles[xx + yy * w] == Tile::TILE_GRASS) {
					tiles[xx + yy * w] = Tile::TILE_FLOWER;
					// Store color in data array: low 4 bits = base col, high 4 bits = variation
					data[xx + yy * w] = (u8)(col + WorldGen::random->next_int(4) * 16);
				}
			}
		}
	}

	// Place cactus randomly on sand tiles
	for(u32 i = 0; i < w * h / 100; i++) {
		// Always inside the range, no need to check
		const u32 xx = WorldGen::random->next_int(w);
		const u32 yy = WorldGen::random->next_int(h);
		if(tiles[xx + yy * w] == Tile::TILE_SAND) {
			tiles[xx + yy * w] = Tile::TILE_CACTUS;
		}
	}

	// Place stairs down only in areas with a full 3x3 of rock tiles
	u32 count = 0; // How many stairs on the world
	u32 i = 0;
	const u32 repeats = w * h / 100; // Tries, avoid infinite loop
	while(i < repeats) {
		const s32 x = WorldGen::random->next_int(w - 2) + 1;
		const s32 y = WorldGen::random->next_int(h - 2) + 1;

		// Check if all 8 neighbors and center are rock
		bool valid = true;
		for(s32 yy = y - 1; yy <= (y + 1) && valid; yy++) {
			for(s32 xx = x - 1; xx <= (x + 1) && valid; xx++) {
				if(tiles[xx + yy * w] != Tile::TILE_ROCK)  valid = false;
			}
		}

		if(valid) {
			tiles[x + y * w] = Tile::TILE_STAIR_DOWN;
			count++;
			if(count == 4) break;
		}
		i++;
	}

	// Return the generated map and auxiliary data
	MapData result;
	result.tiles = tiles;
	result.data  = data;
	result.w     = w;
	result.h     = h;
	return result;
}
