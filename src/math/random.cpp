#include "math/random.hpp"
#include "oslmath.h"
#include <cmath>
#include <psprtc.h>
#include <time.h>

#include <oslib/oslib.h>

Random::Random() noexcept : seed(time(0)) {
	oslSrand(this->seed);
}

s32 Random::next_int(const u32 max) noexcept {
	return (s32)oslRandf(0, max);
}

float Random::next_float() noexcept {
	return oslRandf(0, 0.99999999999f);
}

float Random::next_gaussian() noexcept {
	// slow
	float x = 0;
	for(u8 i = 0; i < 25; i++) {
		x += this->next_float();
	}

	x -= 25 / 2.0f;
	x /= std::sqrt(25 / 12.0f);
	return x;
}
