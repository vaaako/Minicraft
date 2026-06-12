#include "sprite.hpp"

SpriteSheet* Sprite::sheet = nullptr;

void Sprite::draw(const u32 x, const u32 y) const noexcept {
	this->sheet->draw(
		x, y,
		this->x, this->y,
		this->w, this->h,
		this->scale,
		this->palette,
		this->flip_x,
		this->flip_y
	);
}
