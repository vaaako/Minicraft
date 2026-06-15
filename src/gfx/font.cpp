#include "gfx/font.hpp"
#include <algorithm>

// https://github.com/konchunas/minicraft-psp/blob/master/Font.cpp

const std::string Font::chars = ""  \
	"ABCDEFGHIJKLMNOPQRSTUVWXYZ      "  \
	"0123456789.,!?'\"-+=/\\%()<>:;     " \
	"";

void Font::draw(Renderer& renderer, const std::string& msg, const u32 x, const u32 y, const Palette& pal) {
	std::string upper = msg;
	// font only has uppercase characters
	std::transform(upper.begin(), upper.end(), upper.begin(), ::toupper);

	Sprite s;
	s.palette = pal;

	for(u32 i = 0; i < upper.length(); i++) {
		const s32 ix = chars.find_first_of(upper.at(i));
		if(ix >= 0) {
			s.x = ix % 32;      // column within row
			s.y = 30 + ix / 32; // row 30 + overflow rows
			renderer.draw(s, x + i * 8, y);
		}
	}
}

void Font::render_frame(Renderer& renderer, const std::string& title, const s32 x0, const s32 y0, const s32 x1, const s32 y1) {
	static const Palette frame_pal = Palette {
		RGBA(  0,   0,   0,   0), // idx 0: -1
		RGBA(  2,   2,  32, 255), // idx 1: 1
		RGBA( 11,  11, 164, 255), // idx 2: 5
		RGBA(206, 206, 236, 255), // idx 3: 445
	};

	static const Palette bg_pal = Palette {
		RGBA( 11,  11, 164, 255), // idx 0: 5
		RGBA( 11,  11, 164, 255), // idx 1: 5
		RGBA( 11,  11, 164, 255), // idx 2: 5
		RGBA( 11,  11, 164, 255), // idx 3: 5
	};

	static const Palette title_pal = Palette {
		RGBA( 11,  11, 164, 255), // idx 0: 5
		RGBA( 11,  11, 164, 255), // idx 1: 5
		RGBA( 11,  11, 164, 255), // idx 2: 5
		RGBA(243, 243,  90, 255), // idx 3: 550
	};

	Sprite s;

	for(s32 y = y0; y <= y1; y++) {
		for(s32 x = x0; x <= x1; x++) {
			s.flip_x = false; s.flip_y = false;
			s.palette = frame_pal;

			if(x == x0 && y == y0) {
				// top-left
				s.x = 0;
				s.y = 13;
			} else if(x == x1 && y == y0) {
				// top-right
				s.x = 0;
				s.y = 13;
				s.flip_x = true;
			} else if(x == x0 && y == y1) {
				// bottom-left
				s.x = 0;
				s.y = 13;
				s.flip_y = true;
			} else if(x == x1 && y == y1) {
				// bottom-right
				s.x = 0;
				s.y = 13;
				s.flip_x = true;
				s.flip_y = true;
			} else if(y == y0) {
				// top edge
				s.x = 1;
				s.y = 13;
			} else if(y == y1) {
				// bottom edge
				s.x = 1;
				s.y = 13;
				s.flip_y = true;
			} else if(x == x0) {
				// left edge
				s.x = 2;
				s.y = 13;
			} else if(x == x1) {
				// right edge
				s.x = 2;
				s.y = 13;
				s.flip_x = true;
			} else {
				// background
				s.x = 2;
				s.y = 13;
				s.palette = bg_pal;
			}
			renderer.draw(s, x * 8, y * 8);
		}
	}

	// draw title on top edge
	Font::draw(renderer, title, x0 * 8 + 8, y0 * 8, title_pal);
}
