#include "world/tiles/dirttile.hpp"
#include "gfx/pallete.hpp"
#include "world/tiles/tile.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/level/tile/DirtTile.cpp

void DirtTile::render(Renderer& renderer, const World& world, const s32 x, const s32 y) noexcept {
	const Palette col_pal = Palette {
		world.DIRT_COLOR, // idx 0: dirtColor 322
		world.DIRT_COLOR, // idx 1: dirtColor 322
		RGBA( 87,  57,  57, 255), // idx 2: dirtColor - 111
		RGBA( 87,  57,  57, 255)  // idx 3: dirtColor - 111
	};

	Sprite s;
	s.palette = col_pal;

	s.x = 0;
	s.y = 0;
	renderer.draw(s, x * 16, y * 16);

	s.x = 1;
	s.y = 0;
	renderer.draw(s, x * 16 + 8, y * 16);

	s.x = 2;
	s.y = 0;
	renderer.draw(s, x * 16, y * 16 + 8);

	s.x = 3;
	s.y = 0;
	renderer.draw(s, x * 16 + 8, y * 16 + 8);
}
