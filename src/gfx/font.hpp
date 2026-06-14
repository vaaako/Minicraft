#pragma once

#include "gfx/renderer.hpp"
#include <string>

class Font {
	public:
		static constexpr Palette white_tex = Palette {
			RGBA(  0,   0,   0,   0), // idx 0: -1 (transparent)
			RGBA(255, 255, 255, 255), // idx 1: 555
			RGBA(255, 255, 255, 255), // idx 2: 555
			RGBA(255, 255, 255, 255), // idx 3: 555
		};

		// draws a text string
		static void draw(Renderer& renderer, const std::string& msg, const u32 x, const u32 y, const Palette& pal = white_tex);
		// draws a bordered frame with a title
		static void render_frame(Renderer& renderer, const std::string& title, const s32 x0, const s32 y0, const s32 x1, const s32 y1);

	private:
		// character lookup table, same positions on sprite sheet
		static const std::string chars;
};
