#include "gfx/renderer.hpp"
#include "gfx/sprite.hpp"

Renderer::Renderer(const char* path) noexcept {
	this->buffer = oslCreateImage(Renderer::WIDTH, Renderer::HEIGHT,
		OSL_IN_RAM, OSL_PF_8888 // IN RAM for operations like flip
	);

	this->sheet = oslLoadImageFilePNG(const_cast<char*>(path), OSL_IN_RAM, OSL_PF_8888);
}

Renderer::~Renderer() noexcept {
	oslDeleteImage(this->buffer);
	for(auto& pair : cache) oslDeleteImage(pair.second);
	oslDeleteImage(this->sheet);
}


OSL_IMAGE* Renderer::get_colorized(const u32 tx, const u32 ty, const u32 tw, const u32 th, const Palette& palette) {
	const size_t key = palette.hash(tx, ty, tw, th);
	auto it = this->cache.find(key);
	if(it != this->cache.end()) return it->second;

	// Delete oldest
	if(this->cache.size() >= Renderer::MAX_CACHED) {
		oslDeleteImage(this->cache.begin()->second);
		this->cache.erase(this->cache.begin());
	}

	// Get sprite
	OSL_IMAGE* result = oslCreateImage(tw, th, OSL_IN_RAM, OSL_PF_8888);

	oslLockImage(this->sheet);
	oslLockImage(result);

	// Colorize pixels
	for(u32 y = 0; y < th; y++) {
		for(u32 x = 0; x < tw; x++) {
			const u32 pixel = oslGetImagePixel(this->sheet, tx + x, ty + y); // Get color index
			const u8 idx = Palette::pixel_to_index(pixel);
			oslSetImagePixel(result, x, y, palette.colors[idx]);
		}
	}

	oslUnlockImage(this->sheet);
	oslUnlockImage(result);

	this->cache[key] = result;
	return result;
}


void Renderer::begin_draw() noexcept {
	oslLockImage(this->buffer);
	oslStartDrawing();
}

void Renderer::clear(const u32 color) noexcept {
	oslClearImage(this->buffer, color);
}

void Renderer::draw(const Sprite& sprite, const u32 x, const u32 y) noexcept {
	const u32 tx = sprite.x * Renderer::TILE_SIZE;
	const u32 ty = sprite.y * Renderer::TILE_SIZE;
	const u32 tw = sprite.w * Renderer::TILE_SIZE;
	const u32 th = sprite.h * Renderer::TILE_SIZE;

	// Colorize sprite
	OSL_IMAGE* img = this->get_colorized(tx, ty, tw, th, sprite.palette);

	// Copy pixels into buffer
	for(u32 py = 0; py < th; py++) {
		for(u32 px = 0; px < tw; px++) {
			const u32 src_px = (sprite.flip_x) ? (tw - 1 - px) : px;
			const u32 src_py = (sprite.flip_y) ? (th - 1 - py) : py;
			const u32 pixel = oslGetImagePixel(img, src_px, src_py);
			if(pixel == 0) continue;
			oslSetImagePixel(this->buffer, x + px, y + py, pixel);
		}
	}
}

void Renderer::flush() noexcept {
	oslUnlockImage(this->buffer);
	oslDrawImageXY(this->buffer, 0, 0);

	oslEndDrawing();
	oslSwapBuffers();
}
