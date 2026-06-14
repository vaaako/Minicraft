#include "world/tiles/sandtile.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/level/tile/SandTile.cpp

void SandTile::render(Renderer& renderer, const MapData& map, const s32 x, const s32 y) noexcept {
	Palette col_pal = Palette {
		RGBA(255, 255, 102, 255), // idx 0: 552 (sandcolor + 2)
		RGBA(255, 255,   0, 255), // idx 1: 550 (sandcolor)
		RGBA(204, 204,   0, 255), // idx 2: 440 (sandcolor - 110)
		RGBA(204, 204,   0, 255), // idx 3: 440 (sandcolor - 110)
	};

	Palette trans_pal = Palette {
		RGBA(204, 204,   0, 255), // idx 0: 440 (sandcolor - 110)
		RGBA(255, 255,   0, 255), // idx 1: 550 (sandcolor)
		RGBA(204, 204,   0, 255), // idx 2: 440 (sandcolor - 110)
		RGBA(153, 102, 102, 255), // idx 3: 322 (dirtcolor)
	};

	// a tile connects to sand if is sand or cactus
	
	u8 t = map.get_tile(x, y - 1);
	const bool u = t != (Tile::TILE_SAND) && t != (Tile::TILE_CACTUS); // up
	t = map.get_tile(x, y + 1);
	const bool d = t != (Tile::TILE_SAND) && t != (Tile::TILE_CACTUS); // down
	t = map.get_tile(x - 1, y);
	const bool l = t != (Tile::TILE_SAND) && t != (Tile::TILE_CACTUS); // left
	t = map.get_tile(x + 1, y);
	const bool r = t != (Tile::TILE_SAND) && t != (Tile::TILE_CACTUS); // right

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
