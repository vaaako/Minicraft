#pragma once

#include "psptypes.h"

struct Random {
	Random() noexcept;

	const u64 seed;
	// Returns [0, max]
	s32 next_int(const u32 max) noexcept;
	// Returns [0, 1]
	float next_float() noexcept;
	// Sums 25 [0, 1] numbers but tends to be 12.5. Then normalize it to [0, 1].
	// Most of the values tends to be around 0
	float next_gaussian() noexcept;
};
