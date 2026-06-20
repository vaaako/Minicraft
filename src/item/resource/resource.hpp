#pragma once

#include "gfx/pallete.hpp"
#include "psptypes.h"

// Defines a collectible resource type with name, sprite and palette
struct Resource {
	const char* name;
	u32 sx;
	u32 sy;
	Palette pal;

	Resource(const char* name, const u32 sx, const u32 sy, const Palette& pal) noexcept;
	virtual ~Resource() noexcept = default;

	// overworld resources
	static Resource* wood;
	static Resource* stone;
	static Resource* coal;
	static Resource* acorn;
	static Resource* apple;

	// initializes all resource instances
	static void init() noexcept;
};
