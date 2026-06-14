#include "world/tiles/natural/grasstile.hpp"
#include "gfx/pallete.hpp"
#include "world/tiles/tile.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/level/tile/GrassTile.cpp

void GrassTile::render(Renderer& renderer, const World& world, const s32 x, const s32 y) noexcept {
	const Palette col_pal = Palette {
		RGBA( 51, 204,  51, 255), // idx 0: 141
		RGBA( 51, 204,  51, 255), // idx 1: 141
		RGBA(102, 255, 102, 255), // idx 2: 252
		RGBA(102, 255, 102, 255), // idx 3: 252
	};

	const Palette transition_pal = Palette {
		RGBA(  0, 153,   0, 255), // idx 0: 30
		RGBA( 51, 204,  51, 255), // idx 1: 141
		RGBA(102, 255, 102, 255), // idx 2: 252
		RGBA(153, 102, 102, 255), // idx 3: 322
	};

	// returns true if the neighboring tile should not show a grass border transition
	auto connects_to_grass = [&](const s32 tx, const s32 ty) {
		const u8 t = world.map.get_tile(tx, ty);
		return t == Tile::TILE_GRASS || t == Tile::TILE_TREE || t == Tile::TILE_FLOWER;
	};

	// check if each neighbor connects to grass
	const bool u = !connects_to_grass(x, y - 1); // up
	const bool d = !connects_to_grass(x, y + 1); // down
	const bool l = !connects_to_grass(x - 1, y); // left
	const bool r = !connects_to_grass(x + 1, y); // right

	Sprite s;
	s.x = 0;
	s.y = 0;
	s.w = 1;
	s.h = 1;

	// top-left
	if(!u && !l) {
		s.palette = col_pal;
	} else {
		s.x = (l) ? 11 : 12;
		s.y = !u;
		s.palette = transition_pal;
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
		s.palette = transition_pal;
	}
	renderer.draw(s, x * 16 + 8, y * 16);

	// bottom-left quadrant
	if(!d && !l) {
		s.x = 2;
		s.y = 0;
		s.palette = col_pal;
	} else {
		s.x = (l) ? 11 : 12;
		s.y = (d) ? 2 : 1;
		s.palette = transition_pal;
	}
	renderer.draw(s, x * 16, y * 16 + 8);

	// bottom-right quadrant
	if(!d && !r) {
		s.x = 3;
		s.y = 0;
		s.palette = col_pal;
	} else {
		s.x = (r) ? 13 : 12;
		s.y = (d) ? 2 : 1;
		s.palette = transition_pal;
	}
	renderer.draw(s, x * 16 + 8, y * 16 + 8);
}
