#include "world/tiles/natural/watertile.hpp"
#include "gfx/pallete.hpp"
#include "world/tiles/tile.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/level/tile/WaterTile.cpp

void WaterTile::render(Renderer& renderer, const World& world, const s32 x, const s32 y) {
	const Palette col_pal = Palette {
		RGBA(  0,   0, 255, 255), // idx 0: 5
		RGBA(  0,   0, 255, 255), // idx 1: 5
		RGBA( 51,  51, 255, 255), // idx 2: 115
		RGBA( 51,  51, 255, 255)  // idx 3: 115
	};

	const Palette trans_dirt_pal = Palette{
		RGBA(  0,   0, 153, 255), // idx 0: 3
		RGBA(  0,   0, 255, 255), // idx 1: 5
		RGBA(102,  51,  51, 255), // idx 2: dirtcolor - 111
		RGBA(153, 102, 102, 255)  // idx 3: dirtcolor
	};

	const Palette trans_sand_pal = Palette {
		RGBA(  0,   0, 153, 255), // idx 0: 3
		RGBA(  0,   0, 255, 255), // idx 1: 5
		RGBA(204, 204,   0, 255), // idx 2: sandcolor - 110
		RGBA(255, 255,   0, 255)  // idx 3: sandcolor
	};

	// check if each neighbor connects to grass
	const bool u = world.map.get_tile(x, y - 1) != Tile::TILE_WATER; // up
	const bool d = world.map.get_tile(x, y + 1) != Tile::TILE_WATER; // down
	const bool l = world.map.get_tile(x - 1, y) != Tile::TILE_WATER; // left
	const bool r = world.map.get_tile(x + 1, y) != Tile::TILE_WATER; // right

	// check if each neighbor connects to grass
	const bool su = u && world.map.get_tile(x, y - 1) == Tile::TILE_SAND; // up
	const bool sd = d && world.map.get_tile(x, y + 1) == Tile::TILE_SAND; // down
	const bool sl = l && world.map.get_tile(x - 1, y) == Tile::TILE_SAND; // left
	const bool sr = r && world.map.get_tile(x + 1, y) == Tile::TILE_SAND; // right

	// Deterministic random variation based on position, avoids flickering
	const u32 anim = Renderer::tick / 20;
	// Up to 4 sprites
	const u32 phase = (x * 3 + y * 7) % 4; // unique offset per tile
	const u32 var   = (phase + anim) % 4;  // each tile animates at different phase
	const u32 flip  = (x * 5 + y * 3) % 4; // flip is static, no animation

	const bool should_flip_x = (!u && !d && !l && !r) && (flip & 1);
	const bool should_flip_y = (!u && !d && !l && !r) && (flip & 2);

	Sprite s;
	s.x = 0;
	s.y = 0;
	s.w = 1;
	s.h = 1;

	// top-left
	if(!u && !l) {
		s.x = 17 + var;
		s.y = 0;
		s.palette = col_pal;
	} else {
		s.x = (l) ? 14 : 15;
		s.y = !u;
		s.palette = (su || sl) ? trans_sand_pal : trans_dirt_pal;
	}
	renderer.draw(s, x * 16, y * 16);

	// top-right
	if(!u && !r) {
		s.x = 17 + var;
		s.y = 0;
		s.palette = col_pal;
	} else {
		s.x = (r) ? 16 : 15;
		s.y = !u;
		s.palette = (su || sr) ? trans_sand_pal : trans_dirt_pal;
	}
	renderer.draw(s, x * 16 + 8, y * 16);

	// bottom-left quadrant
	if(!d && !l) {
		s.x = 17 + var;
		s.y = 0;
		s.palette = col_pal;
	} else {
		s.x = (l) ? 14 : 15;
		s.y = (d) ? 2 : 1;
		s.palette = (sd || sl) ? trans_sand_pal : trans_dirt_pal;
	}
	renderer.draw(s, x * 16, y * 16 + 8);

	// bottom-right quadrant
	if(!d && !r) {
		s.x = 17 + var;
		s.y = 0;
		s.palette = col_pal;
	} else {
		s.x = (r) ? 16 : 15;
		s.y = (d) ? 2 : 1;
		s.palette = (sd || sr) ? trans_sand_pal : trans_dirt_pal;
	}

	if(!u && !d && !l && !r) {
		s.flip_x = should_flip_x;
		s.flip_y = should_flip_y;
	}

	renderer.draw(s, x * 16 + 8, y * 16 + 8);
}
