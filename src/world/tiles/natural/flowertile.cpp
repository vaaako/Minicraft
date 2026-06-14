#include "world/tiles/natural/flowertile.hpp"
#include "world/tiles/natural/grasstile.hpp"
#include "gfx/pallete.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/level/tile/FlowerTile.cpp

void FlowerTile::render(Renderer& renderer, const World& world, const s32 x, const s32 y) noexcept {
	const Palette col_pal = Palette {
		RGBA(  0,  51,   0, 255), // idx 0: 10
		world.GRASS_COLOR, // idx 1: grasscolor
		RGBA(255, 255, 255, 255), // idx 2: 555
		RGBA(204, 204,   0, 255), // idx 3: 440
	};

	// render grass underneath first
	GrassTile::render(renderer, world, x, y);

	Sprite s;
	s.x = 1;
	s.y = 1;
	s.w = 1;
	s.h = 1;
	s.palette = col_pal;

	// shape determines which diagonal pair of quadrants gets the flower sprite
	const u8 data  = world.map.data[x + y * world.map.w];
	const u8 shape = (data / 16) % 2;

	// shape 0: flowers on top-left and bottom-right
	// shape 1: flowers on top-right and bottom-left
	if(shape == 0) renderer.draw(s, x * 16,     y * 16);
	if(shape == 1) renderer.draw(s, x * 16 + 8, y * 16);
	if(shape == 1) renderer.draw(s, x * 16,     y * 16 + 8);
	if(shape == 0) renderer.draw(s, x * 16 + 8, y * 16 + 8);
}
