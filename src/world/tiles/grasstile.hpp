#pragma once

#include "gfx/sprite.hpp"
#include "gfx/spritesheet.hpp"
#include "world/mapdata.hpp"

struct GrassTile {
	static void render(const Sprite& sprite, const MapData& map, const s32 x, const s32 y);
};
