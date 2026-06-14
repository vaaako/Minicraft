#pragma once

#include "gfx/renderer.hpp"
#include <string>

class Font {
	public:
		// draws a text string
		static void draw(const std::string& msg, Renderer& renderer, s32 x, s32 y, const Palette& pal);
		// draws a bordered frame with a title
		static void render_frame(Renderer& renderer, const std::string& title, s32 x0, s32 y0, s32 x1, s32 y1);

	private:
		// character lookup table, same positions on sprite sheet
		static const std::string chars;
};
