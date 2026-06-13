#include "gfx/pallete.hpp"

size_t Palette::hash(const u32 tx, const u32 ty, const u32 tw, const u32 th) const noexcept {
	size_t h = 0;
	for(int i = 0; i < 4; i++) {
		h ^= (size_t)this->colors[i] + 0x9e3779b9 + (h << 6) + (h >> 2);
	}
	h ^= (size_t)tx + 0x9e3779b9 + (h << 6) + (h >> 2);
	h ^= (size_t)ty + 0x9e3779b9 + (h << 6) + (h >> 2);
	h ^= (size_t)tw + 0x9e3779b9 + (h << 6) + (h >> 2);
	h ^= (size_t)th + 0x9e3779b9 + (h << 6) + (h >> 2);
	return h;
}
