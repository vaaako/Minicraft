#pragma once

#include "math/random.hpp"
#include "psptypes.h"

// Generates terrain noise using the diamond-square algorithm
class NoiseGen {
	public:
		// Share same random object
		static Random* random;

		// Raw noise values, one float per tile position
		float* values;

		NoiseGen(const u32 w, const u32 h, const u32 feature_size) noexcept;
		~NoiseGen() noexcept;

	private:
		u32 w, h;
		u32 width_minus_one, height_minus_one;

		// Read a value from the noise array, wrapping at edges
		float sample(const u32 x, const u32 y) const noexcept;

		// Writes a value into the noise array, wrapping at edges
		void set_sample(const u32 x, const u32 y, const float value) noexcept;
};
