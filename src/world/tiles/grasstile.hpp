#pragma once

#include "gfx/renderer.hpp"
#include "world/mapdata.hpp"

struct GrassTile {
	static void render(Renderer& renderer, const MapData& map, const s32 x, const s32 y) noexcept;
};
