#pragma once

#include "psptypes.h"

// 0 = black
// 1 = dark gray
// 2 = light gray
// 3 = white
// Alpha 0 = transparent
struct Palette {
	int colors[4];

	// Pixel index (0, 1, 2 or 3)
	static inline u8 pixel_to_index(const u32 pixel) noexcept {
		u8 lum = pixel & 0xFF; // R channel on PSP 'ABGR'
		return lum >> 6; // 0-63=0, 64-127=1, 128-191=2, 192-255=3
	}
};
