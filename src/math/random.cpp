#include "math/random.hpp"
#include "oslmath.h"
#include <psprtc.h>

Random::Random() noexcept {
	u64 tick;
	sceRtcGetCurrentTick(&tick); // CUrrent PSP clock as seed
	oslSrand((u32)tick);
}

s32 Random::next_int(const u32 max) noexcept {
	return (s32)oslRandf(0, max);
}

float Random::next_float() noexcept {
	return oslRandf(0, 0.99999999999f);
}
