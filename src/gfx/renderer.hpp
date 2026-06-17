#pragma once

#include <oslib/oslib.h>
#include <unordered_map>
#include "dimensions.hpp"
#include "gfx/sprite.hpp"
#include "psptypes.h"

class Renderer {
	public:
		// Maximum number of sprites cached until start deleting begin
		static constexpr u8 MAX_CACHED = 255; // 64klb
		// Individual tile size in the sprite sheet
		static constexpr u8 TILE_SIZE = 8;
		static constexpr u32 WIDTH = Dimensions::PSP_WIDTH2;
		static constexpr u32 HEIGHT = Dimensions::PSP_HEIGHT2;
		static constexpr u32 WIDTH2 = Dimensions::PSP_WIDTH4;
		static constexpr u32 HEIGHT2 = Dimensions::PSP_HEIGHT4;

		// Global tick for animations
		static u64 tick; // billions years to overflow

		Renderer(const char* path) noexcept;
		~Renderer() noexcept;

		// Clears the buffer to black
		void clear(const u32 color = RGBA(0, 0, 0, 255)) noexcept;
		// Locks the buffer for pixel writting. Call once at the start of each frame 
		void begin_draw() noexcept;
		// Copies a colorized sprite region into the buffer
		void draw(const Sprite& sprite, const u32 x, const u32 y) noexcept;
		// Unlocks and draws the buffer to the display. Call once at the end of each frame
		void flush() noexcept;

		// Sets a global drawing offset applied to all subsequent draw calls.
		// Used to implment camera scrolling, instead of adjusting every tile's screen position
		void set_offset(const s32 x, const s32 y) noexcept;

		// Colorize and cache sprites
		OSL_IMAGE* get_colorized(
			const u32 tx, const u32 ty,
			const u32 tw, const u32 th,
			const Palette& palette
		);

		OSL_IMAGE* buffer;
	private:
		// Sprites are apprended to buffer
		// then buffer is draw with one draw call
		// OSL_IMAGE* buffer;
		// Sprite sheet
		OSL_IMAGE* sheet;
		std::unordered_map<size_t, OSL_IMAGE*> cache;

		s32 offset_x, offset_y;
};
