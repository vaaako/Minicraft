#include "world/tiles/natural/stairstile.hpp"
#include "gfx/pallete.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/level/tile/FlowerTile.cpp

void StairsTile::render(Renderer& renderer, const World& world, const s32 x, const s32 y) noexcept {
	const Palette col_pal = Palette {
		world.DIRT_COLOR, // idx 0: dirtycolor
		RGBA(  0,   0,   0, 255), // idx 1: 0
		RGBA(153, 153, 153, 255), // idx 2: 333
		RGBA(203, 203, 203, 255), // idx 3: 444
	};

	// xt = 0 for stairs down, 2 for stairs up
	const s32 xt = 0; // TILE_STAIR_DOWN

	Sprite s;
	s.x = 1;
	s.y = 1;
	s.w = 1;
	s.h = 1;
	s.palette = col_pal;

	s.x = xt + 0;
	s.y = 2;
	renderer.draw(s, x * 16, y * 16);

	s.x = xt + 1;
	s.y = 2;
	renderer.draw(s, x * 16 + 8, y * 16);

	s.x = xt + 0;
	s.y = 3;
	renderer.draw(s, x * 16, y * 16 + 8);

	s.x = xt + 1;
	s.y = 3;
	renderer.draw(s, x * 16 + 8, y * 16 + 8);
}
