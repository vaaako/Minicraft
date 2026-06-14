#pragma once

#include "math/random.hpp"
#include "psptypes.h"
#include "world/mapdata.hpp"

// Generates terrain noise and world map using the diamond-square algorithm
class WorldGen {
	public:
		// Share same random object
		static Random* random;

		WorldGen(const u32 w, const u32 h) noexcept;
		~WorldGen() noexcept = default;

		// Create and map and rejects it if the minimum criteria isn't achived:
		// - 100 rock tiles
		// - 100 sand tiles
		// - 100 tree tiles
		// - 2 stairs
		MapData create_and_validate_top_map() noexcept;
		MapData create_top_map() const noexcept;

	private:
		u32 w, h;
};
