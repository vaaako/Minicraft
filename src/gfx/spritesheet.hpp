#pragma once

#include "pallete.hpp"
#include "psptypes.h"
#include <oslib/oslib.h>
#include <unordered_map>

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

		// Stores spritesheet colorized and return it if already cached
		OSL_IMAGE* get_colorized(
			const u32 tx, const u32 ty,
			const u32 tw, const u32 th,
			const Palette& palette
		);

	private:
		// Maximum number of palettes cached until start deleting the oldest
		static constexpr u8 MAX_CACHED = 16;

		std::unordered_map<size_t, OSL_IMAGE*> cache;
		OSL_IMAGE* image = nullptr;
		const u8 tile_size;
};
