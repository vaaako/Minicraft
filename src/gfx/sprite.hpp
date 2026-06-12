#pragma once

#include "psptypes.h"
#include "spritesheet.hpp"

struct Sprite {
	static SpriteSheet* sheet;
	// Each tile size on sheet
	static constexpr u8 TILE_SIZE = 8;

	Palette palette = { 255, 255, 255, 255 };
	// Position on spritesheet
	u32 x, y;
	// Sprite size
	u32 w, h;
	u8 scale;
	bool flip_x = false;
	bool flip_y = false;

	void draw(const u32 x, const u32 y) const noexcept;
};
