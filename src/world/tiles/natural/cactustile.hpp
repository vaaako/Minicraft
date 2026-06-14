#pragma once

#include "gfx/renderer.hpp"
#include "world/world.hpp"

struct CactusTile {
	static void render(Renderer& renderer, const World& world, const s32 x, const s32 y) noexcept;
};
