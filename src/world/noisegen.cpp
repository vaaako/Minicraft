#include "world/noisegen.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/level/LevelGen.cpp

Random* NoiseGen::random = nullptr;

NoiseGen::NoiseGen(const u32 w, const u32 h, const u32 feature_size) noexcept
	: w(w), h(h), width_minus_one(w-1), height_minus_one(h-1) {

	// Allocate the noise array
	this->values = new float[w * h];

	// Seed the corners of the grid at every feature_size interval
	for(u32 y = 0; y < h; y += feature_size) {
		for(u32 x = 0; x < w; x += feature_size) {
			this->set_sample(x, y, NoiseGen::random->next_float() * 2 - 1);
		}
	}

	u32 step_size = feature_size;
	float scale = 1.0f / w;
	float scale_mod = 1;

	// Diamond square
	do {
		// Get the four points of the map and calculates the center
		// step_scale controls the randomness, decreasing each iteration.
		// Making it more detailed and less chaotic on smaller scales
	
		const u32 half_step = step_size / 2;
		float step_scale = step_size * scale;

		// Diamond step: fills the center point of each square
		// using the average of the 4 corners plus a random offset
		for(u32 y = 0; y < h; y += step_size) {
			for(u32 x = 0; x < w; x += step_size) {
				const float a = this->sample(x, y);
				const float b = this->sample(x + step_size, y);
				const float c = this->sample(x, y + step_size);
				const float d = this->sample(x + step_size, y + step_size);

				const float e = (a + b + c + d) / 4.0f + (NoiseGen::random->next_float() * 2 - 1) * step_scale;
				this->set_sample(x + half_step, y + half_step, e);
			}
		}

		// Square step: fills the edge midpoints of each square
		// using the average of 4 neighbors plus a random offset
		step_scale /= 2;
		for(u32 y = 0; y < h; y += step_size) {
			for(u32 x = 0; x < w; x += step_size) {
				const float a = this->sample(x, y);
				const float b = this->sample(x + step_size, y);
				const float c = this->sample(x, y + step_size);

				const float d = this->sample(x + half_step, y + half_step);
				const float e = this->sample(x + half_step, y - half_step);
				const float f = this->sample(x - half_step, y + half_step);

				const float h_val = (a + b + d + e) / 4.0f + (NoiseGen::random->next_float() * 2 - 1) * step_scale;
				const float g     = (a + c + d + f) / 4.0f + (NoiseGen::random->next_float() * 2 - 1) * step_scale;

				this->set_sample(x + half_step, y, h_val);
				this->set_sample(x, y + half_step, g);
			}
		}

		// Reduce step size and adjust scale for next iteration
		step_size /= 2;
		scale *= (scale_mod + 0.8);
		scale_mod *= 0.3;

	} while(step_size > 1);
}

NoiseGen::~NoiseGen() noexcept {
	delete[] this->values;
}

// AND operator works here, because the map has the size of a power of two (128 = 2^7).
// In this case, 'x & 127' is equivalent to 'x % 128', but faster
//
// This makes the access wrap on edges. 'sample(128, 0)' on a 128x128 map returns 'sample(0, 0)'

float NoiseGen::sample(const u32 x, const u32 y) const noexcept {
	return this->values[(x & this->width_minus_one) + (y & this->height_minus_one) * w];
}

void NoiseGen::set_sample(const u32 x, const u32 y, const float value) noexcept {
	this->values[(x & this->width_minus_one) + (y & this->height_minus_one) * w] = value;
}
