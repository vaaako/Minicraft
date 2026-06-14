#pragma once

#include "psptypes.h"

struct Random {
	Random() noexcept;

	const u64 seed;
	// Returns [0, max]
	s32 next_int(const u32 max) noexcept;
	// Returns [0, 1]
	float next_float() noexcept;
};
