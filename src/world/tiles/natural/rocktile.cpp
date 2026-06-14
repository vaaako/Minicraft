#include "world/tiles/natural/rocktile.hpp"
#include "world/tiles/tile.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/level/tile/RockTile.cpp

// NOTE: (X: 5, 6, 7) are internal rock tiles, that's the reason of flipping

void RockTile::render(Renderer& renderer, const World& world, const s32 x, const s32 y) noexcept {
	const Palette col_pal = Palette {
		RGBA(204, 204, 204, 255), // idx 0: 444
		RGBA(204, 204, 204, 255), // idx 1: 444
		RGBA(153, 153, 153, 255), // idx 2: 333
		RGBA(153, 153, 153, 255), // idx 3: 333
	};

	const Palette trans_pal = Palette {
		RGBA( 51,  51,  51, 255), // idx 0: 111
		RGBA(204, 204, 204, 255), // idx 1: 444
		RGBA(255, 255, 255, 255), // idx 2: 555
		RGBA(153, 102, 102, 255), // idx 3: 322 (dirt color)
	};

	// check cardinal neighbors
	const bool u = world.map.get_tile(x, y - 1) != Tile::TILE_ROCK; // up
	const bool d = world.map.get_tile(x, y + 1) != Tile::TILE_ROCK; // down
	const bool l = world.map.get_tile(x - 1, y) != Tile::TILE_ROCK; // left
	const bool r = world.map.get_tile(x + 1, y) != Tile::TILE_ROCK; // right

	// check diagonal neighbors
	const bool ul = world.map.get_tile(x - 1, y - 1) != Tile::TILE_ROCK; // up-left
	const bool dl = world.map.get_tile(x - 1, y + 1) != Tile::TILE_ROCK; // down-left
	const bool ur = world.map.get_tile(x + 1, y - 1) != Tile::TILE_ROCK; // up-right
	const bool dr = world.map.get_tile(x + 1, y + 1) != Tile::TILE_ROCK; // down-right

	Sprite s;
	s.x = 0;
	s.y = 0;
	s.w = 1;
	s.h = 1;

	// top-left
	if(!u && !l) {
		if(!ul) {
			s.x = 0;
			s.y = 0;
			s.palette = col_pal;
			s.flip_x = false;
			s.flip_y = false;
		} else {
			s.x = 7;
			s.y = 0;
			s.palette = trans_pal;
			s.flip_x = true;
			s.flip_y = true;
		}
	} else {
		s.x = (l) ? 6 : 5;
		s.y = (u) ? 2 : 1;
		s.palette = trans_pal;
		s.flip_x = true;
		s.flip_y = true;
	}
	renderer.draw(s, x * 16, y * 16);

	// top-right
	if(!u && !r) {
		if(!ur) {
			s.x = 1;
			s.y = 0;
			s.palette = col_pal;
			s.flip_x = false;
			s.flip_y = false;
		} else {
			s.x = 8;
			s.y = 0;
			s.palette = trans_pal;
			s.flip_x = true;
			s.flip_y = true;
		}
	} else {
		s.x = (r) ? 4 : 5;
		s.y = (u) ? 2 : 1;
		s.palette = trans_pal;
		s.flip_x = true;
		s.flip_y = true;
	}
	renderer.draw(s, x * 16 + 8, y * 16);

	// bottom-left
	if(!d && !l) {
		if(!dl) {
			s.x = 2;
			s.y = 0;
			s.palette = col_pal;
			s.flip_x = false;
			s.flip_y = false;
		} else {
			s.x = 7;
			s.y = 1;
			s.palette = trans_pal;
			s.flip_x = true;
			s.flip_y = true;
		}
	} else {
		s.x = (l) ? 6 : 5;
		s.y = !d;
		s.palette = trans_pal;
		s.flip_x = true;
		s.flip_y = true;
	}
	renderer.draw(s, x * 16, y * 16 + 8);

	// bottom-right
	if(!d && !r) {
		if(!dr) {
			s.x = 3;
			s.y = 0;
			s.palette = col_pal;
			s.flip_x = false;
			s.flip_y = false;
		} else {
			s.x = 8;
			s.y = 1;
			s.palette = trans_pal;
			s.flip_x = true;
			s.flip_y = true;
		}
	} else {
		s.x = (r) ? 4 : 5;
		s.y = !d;
		s.palette = trans_pal;
		s.flip_x = true;
		s.flip_y = true;
	}
	renderer.draw(s, x * 16 + 8, y * 16 + 8);
}
