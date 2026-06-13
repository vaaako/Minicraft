#pragma once

#include "gfx/pallete.hpp"
#include "psptypes.h"

struct Sprite {
	Palette palette = { 255, 255, 255, 255 };
	// Position on spritesheet
	u32 x, y;
	// Sprite size
	u32 w, h;
	u8 scale = 1;
	bool flip_x = false;
	bool flip_y = false;
};
