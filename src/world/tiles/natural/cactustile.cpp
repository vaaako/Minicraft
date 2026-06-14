#include "world/tiles/natural/cactustile.hpp"
#include "gfx/pallete.hpp"
#include "world/tiles/natural/sandtile.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/level/tile/CactusTile.cpp

void CactusTile::render(Renderer& renderer, const World& world, const s32 x, const s32 y) noexcept {
	const Palette col_pal = Palette {
		RGBA(  0, 102,  0, 255), // idx 0: 20
		RGBA(  0, 204,  0, 255), // idx 1: 40
		RGBA(  0, 255,  0, 255), // idx 2: 50
		RGBA(  0,   0,  0,   0), // idx 3: -1 (render sand below)
	};

	// render sand underneath first
	SandTile::render(renderer, world, x, y);

	Sprite s;
	s.x = 0;
	s.y = 0;
	s.w = 1;
	s.h = 1;
	s.palette = col_pal;

	// top-left
	s.x = 8;
	s.y = 2;
	renderer.draw(s, x * 16, y * 16);

	// top-right
	s.x = 9;
	s.y = 2;
	renderer.draw(s, x * 16 + 8, y * 16);

	// bottom-left
	s.x = 8;
	s.y = 3;
	renderer.draw(s, x * 16, y * 16 + 8);

	// bottom-right
	s.x = 9;
	s.y = 3;
	renderer.draw(s, x * 16 + 8, y * 16 + 8);
}
