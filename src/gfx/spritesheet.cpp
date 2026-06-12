#include "spritesheet.hpp"
#include "drawing.h"

SpriteSheet::SpriteSheet(const char* path, const u8 tile_size)
	// Load on RAM. Limited to ~2MB
	: image(oslLoadImageFilePNG(const_cast<char*>(path), OSL_IN_RAM, OSL_PF_8888)), tile_size(tile_size) {

	// Set magenta to transparent
	// if(this->image) oslSetTransparentColor(RGBA(255, 0, 255, 255));
}

SpriteSheet::~SpriteSheet() {
	if(this->image) {
		oslDeleteImage(this->image);
		this->image = nullptr;
	}
}

// TODO: optimize. remove image delete and creation every frame
void SpriteSheet::draw(
	const u32 x,
	const u32 y,
	const u32 sx,
	const u32 sy,
	const u32 w,
	const u32 h,
	const u8 scale,
	const Palette& palette,
	const bool flip_x,
	const bool flip_y
) {
	if(!this->image) return;

	const u32 tw = w * this->tile_size;
	const u32 th = h * this->tile_size;
	const u32 tx = sx * this->tile_size;
	const u32 ty = sy * this->tile_size;

	// Current framebuffer
	OSL_IMAGE* tmp = oslCreateImage(tw, th, OSL_IN_RAM, OSL_PF_8888);
	if(!tmp) return;

	oslLockImage(this->image);
	oslLockImage(tmp);

	// Flip sprite and colorize
	for(u32 py = 0; py < th; py++) {
		for(u32 px = 0; px < tw; px++) {
			const u32 src_x = (flip_x) ? (tx + tw - 1 - px) : (tx + px);
			const u32 src_y = (flip_y) ? (ty + th - 1 - py) : (ty + py);

			u32 pixel = oslGetImagePixel(this->image, src_x, src_y);
			u8 idx = Palette::pixel_to_index(pixel); // Extract color index
			u32 dst_color = palette.colors[idx];
			oslSetImagePixel(tmp, px, py, dst_color);
		}
	}

	oslUnlockImage(this->image);
	oslUnlockImage(tmp);

	tmp->x = x;
	tmp->y = y;
	tmp->stretchX = w * scale;
	tmp->stretchY = h * scale;
	oslDrawImage(tmp);
	oslDeleteImage(tmp);
}
