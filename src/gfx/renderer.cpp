#include "gfx/renderer.hpp"
#include "dimensions.hpp"
#include "drawing.h"
#include "gfx/sprite.hpp"

u64 Renderer::tick = 0;

// NOTE: Using (WIDTH / 2) and (HEIGHT / 2) to make a zoom effect

Renderer::Renderer(const char* path) noexcept {
	this->buffer = oslCreateImage(Dimensions::PSP_WIDTH2, Dimensions::PSP_HEIGHT2,
		OSL_IN_RAM, // Can change to VRAM, but i dont think is safe
		OSL_PF_8888 // IN RAM for operations like flip
	);

	this->sheet = oslLoadImageFilePNG(
		const_cast<char*>(path),
		OSL_IN_RAM,
		OSL_PF_4444 // 16-bits, Sprites are black and white
	);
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
	OSL_IMAGE* result = oslCreateImage(tw, th,
		OSL_IN_VRAM, // Since never stored, store on VRAM for fast access
		OSL_PF_8888
	);

	oslLockImage(this->sheet);
	oslLockImage(result);

	// Desaturate: mix color with its grayscale equivalent
	auto desaturate = [](const u32 color, const float amount) -> u32 {
		const u8 r = (color >>  0) & 0xFF;
		const u8 g = (color >>  8) & 0xFF;
		const u8 b = (color >> 16) & 0xFF;
		const u8 a = (color >> 24) & 0xFF;
		// calculate luminance
		const u8 gray = (u8)(r * 0.299f + g * 0.587f + b * 0.114f);
		// mix original with gray
		const u8 nr = (u8)(r * (1 - amount) + gray * amount);
		const u8 ng = (u8)(g * (1 - amount) + gray * amount);
		const u8 nb = (u8)(b * (1 - amount) + gray * amount);
		return RGBA(nr, ng, nb, a);
	};

	// Colorize pixels
	for(u32 y = 0; y < th; y++) {
		for(u32 x = 0; x < tw; x++) {
			const u32 pixel = oslGetImagePixel(this->sheet, tx + x, ty + y); // Get color index
			const u8 idx = Palette::pixel_to_index(pixel);
			// oslSetImagePixel(result, x, y, palette.colors[idx]);

			const u32 colorized = palette.colors[idx];
			oslSetImagePixel(result, x, y, desaturate(colorized, 0.4f)); // 0.4 = 40% desaturated
		}
	}

	oslUnlockImage(this->sheet);
	oslUnlockImage(result);

	this->cache[key] = result;
	return result;
}


void Renderer::begin_draw() noexcept {
	oslStartDrawing();
	oslLockImage(this->buffer);
}

void Renderer::clear(const u32 color) noexcept {
	oslClearImage(this->buffer, color);
}

void Renderer::draw(const Sprite& sprite, const u32 x, const u32 y) noexcept {
	const s32 screen_x = x - this->offset_x;
	const s32 screen_y = y - this->offset_y;

	const u32 tx = sprite.x * Renderer::TILE_SIZE;
	const u32 ty = sprite.y * Renderer::TILE_SIZE;
	const u32 tw = sprite.w * Renderer::TILE_SIZE;
	const u32 th = sprite.h * Renderer::TILE_SIZE;

	// Colorize sprite
	OSL_IMAGE* img = this->get_colorized(tx, ty, tw, th, sprite.palette);
	u32* src_pixels  = (u32*)img->data;
	u32* dst_pixels  = (u32*)this->buffer->data;

	// Copy pixels into buffer
	for(u32 py = 0; py < th; py++) {
		for(u32 px = 0; px < tw; px++) {
			// Mirror horizontally/vertically if needed
			const u32 src_px = (sprite.flip_x) ? (tw - 1 - px) : px;
			const u32 src_py = (sprite.flip_y) ? (th - 1 - py) : py;
			// Read pixel from colorized sprite
			const u32 pixel = src_pixels[src_px + src_py * img->realSizeX];
			if(pixel == 0) continue; // Remove black pixels
			// Calculate destination position on screen
			const s32 dx = screen_x + (s32)px;
			const s32 dy = screen_y + (s32)py;
			// Skip pixels outside the screen bounds
			if(dx < 0 || dx >= (s32)Dimensions::PSP_WIDTH2) continue;
			if(dy < 0 || dy >= (s32)Dimensions::PSP_HEIGHT2) continue;
			// Write pixel to buffer
			dst_pixels[dx + dy * this->buffer->realSizeX] = pixel;
		}
	}
}

void Renderer::flush() noexcept {
	Renderer::tick++;

	oslUnlockImage(this->buffer);
	// Make it zoom on the sreen
	this->buffer->stretchX = Dimensions::PSP_WIDTH; // scale x2
	this->buffer->stretchY = Dimensions::PSP_HEIGHT;
	oslDrawImageXY(this->buffer, 0, 0);

	oslEndDrawing();
	oslSwapBuffers();
}


void Renderer::set_offset(const s32 x, const s32 y) noexcept {
	this->offset_x = x;
	this->offset_y = y;
}
