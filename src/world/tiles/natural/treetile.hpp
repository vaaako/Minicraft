#pragma once

#include "gfx/renderer.hpp"
#include "world/world.hpp"

struct TreeTile {
	static void render(Renderer& renderer, const World& world, const s32 x, const s32 y) noexcept;
	static void hurt(const World& world, const s32 x, const s32 y, const u8 dmg);
};
