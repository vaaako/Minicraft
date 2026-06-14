#pragma once

#include <oslib/oslib.h>
#include "world/mapdata.hpp"
#include "world/worldgen.hpp"

class World {
	public:
		// 'int' to avoid explict convertion when using on palette
		static constexpr s32 GRASS_COLOR = RGBA(51, 204, 51, 255); // 141
		static constexpr s32 DIRT_COLOR  = RGBA(153, 102, 102, 255); // 322
		static constexpr s32 SAND_COLOR  = RGBA(255, 255, 0, 255); // 550
	
		MapData map;
	public:
		World() noexcept;
		~World() noexcept = default;

	private:
		WorldGen worldgen;
};
