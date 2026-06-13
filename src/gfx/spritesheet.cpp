#include "spritesheet.hpp"
#include "drawing.h"

SpriteSheet::SpriteSheet(const char* path, const u8 tile_size)
	// Load on RAM. Limited to ~2MB
	: image(oslLoadImageFilePNG(const_cast<char*>(path), OSL_IN_RAM, OSL_PF_8888)),
	tile_size(tile_size) {
}

SpriteSheet::~SpriteSheet() {
	for(auto& pair : cache) oslDeleteImage(pair.second);
	oslDeleteImage(this->image);
}

OSL_IMAGE* SpriteSheet::get_colorized(const u32 tx, const u32 ty, const u32 tw, const u32 th, const Palette& palette) {
	const size_t key = palette.hash(tx, ty, tw, th);
	auto it = this->cache.find(key);
	if(it != this->cache.end()) return it->second;

	// Delete oldest
	if(this->cache.size() >= SpriteSheet::MAX_CACHED) {
		oslDeleteImage(this->cache.begin()->second);
		this->cache.erase(this->cache.begin());
	}

	// Get sprite
	OSL_IMAGE* result = oslCreateImage(tw, th, OSL_IN_RAM, OSL_PF_8888);

	oslLockImage(this->image);
	oslLockImage(result);

	// Colorize pixels
	for(u32 y = 0; y < th; y++) {
		for(u32 x = 0; x < tw; x++) {
			const u32 pixel = oslGetImagePixel(this->image, tx + x, ty + y); // Get color index
			const u8 idx = Palette::pixel_to_index(pixel);
			oslSetImagePixel(result, x, y, palette.colors[idx]);
		}
	}

	oslUnlockImage(this->image);
	oslUnlockImage(result);

	this->cache[key] = result;
	return result;
}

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

	const u32 tx = sx * this->tile_size;
	const u32 ty = sy * this->tile_size;
	const u32 tw = w * this->tile_size;
	const u32 th = h * this->tile_size;

	// Get colorized spritesheet
	OSL_IMAGE* img = this->get_colorized(tx, ty, tw, th, palette);

	oslSetImageTileSize(img, tx, ty, tw, th); // Extract sprite
	img->stretchX = tw * scale;
	img->stretchY = th * scale;
	if(flip_x) oslMirrorImageH(img);
	if(flip_y) oslMirrorImageV(img);
	oslDrawImageXY(img, x, y);
}
