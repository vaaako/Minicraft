#include "world/tiles/natural/sandtile.hpp"
#include "world/tiles/tile.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/level/tile/SandTile.cpp

void SandTile::render(Renderer& renderer, const World& world, const s32 x, const s32 y) noexcept {
	const Palette col_pal = Palette {
		RGBA(247, 247, 156, 255), // idx 0: sandcolor + 2
		world.SAND_COLOR,         // idx 1: sandcolor
		RGBA(194, 194,  72, 255),   // idx 2: sandcolor - 110
		RGBA(194, 194,  72, 255)   // idx 3: sandcolor - 110
	};

	const Palette trans_pal = Palette {
		RGBA(194, 194,  72, 255), // idx 0: sandcolor - 110
		world.SAND_COLOR,       // idx 1: sandcolor
		RGBA(194, 194,  72, 255) , // idx 2: sandcolor - 110
		world.DIRT_COLOR        // idx 3: dirtcolor
	};

	// returns true if the neighboring tile should not show a sand border transition
	// sand, cactus and water all suppress the border on the sand tile side
	auto connects_to_sand = [&](const s32 tx, const s32 ty) {
		const u8 t = world.map.get_tile(tx, ty);
		return t == Tile::TILE_SAND   ||
			t == Tile::TILE_CACTUS ||
			t == Tile::TILE_WATER;  // not on original, because it uses other rendering system
	};

	const bool u = !connects_to_sand(x, y - 1); // up
	const bool d = !connects_to_sand(x, y + 1); // down
	const bool l = !connects_to_sand(x - 1, y); // left
	const bool r = !connects_to_sand(x + 1, y); // right

	Sprite s;
	s.w = 1;
	s.h = 1;

	// top-left
	if(!u && !l) {
		s.x = 0;
		s.y = 0;
		s.palette = col_pal;
	} else {
		s.x = (l) ? 11 : 12;
		s.y = !u;
		s.palette = trans_pal;
	}
	renderer.draw(s, x * 16, y * 16);

	// top-right
	if(!u && !r) {
		s.x = 1;
		s.y = 0;
		s.palette = col_pal;
	} else {
		s.x = (r) ? 13 : 12;
		s.y = !u;
		s.palette = trans_pal;
	}
	renderer.draw(s, x * 16 + 8, y * 16);

	// bottom-left
	if(!d && !l) {
		s.x = 2;
		s.y = 0;
		s.palette = col_pal;
	} else {
		s.x = (l) ? 11 : 12;
		s.y = (d) ? 2 : 1;
		s.palette = trans_pal;
	}
	renderer.draw(s, x * 16, y * 16 + 8);

	// bottom-right
	if(!d && !r) {
		s.x = 3;
		s.y = 0;
		s.palette = col_pal;
	} else {
		s.x = (r) ? 13 : 12;
		s.y = (d) ? 2 : 1;
		s.palette = trans_pal;
	}
	renderer.draw(s, x * 16 + 8, y * 16 + 8);
}
