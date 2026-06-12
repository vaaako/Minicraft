#pragma once

#include "pallete.hpp"
#include "psptypes.h"
#include <oslib/oslib.h>

class SpriteSheet {
	public:
		SpriteSheet(const char* path, const u8 tile_size);
		~SpriteSheet();

		// Draw a sprite from spritesheet
		void draw(
			const u32 x,
			const u32 y,
			const u32 sx,
			const u32 sy,
			const u32 w,
			const u32 h,
			const u8 scale,
			const Palette& palette = { 255, 255, 255, 255 },
			const bool flip_x = false,
			const bool flip_y = false
		);

	private:
		OSL_IMAGE* image = nullptr;
		const u8 tile_size;
};
