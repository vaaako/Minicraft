#pragma once

#include <oslib/oslib.h>
#include "world/mapdata.hpp"
#include "world/worldgen.hpp"

class ToolItem;

class World {
	public:
		// 'int' to avoid explict convertion when using on palette
		static constexpr s32 GRASS_COLOR = RGBA( 86, 178,  86, 255); // 141
		static constexpr s32 DIRT_COLOR  = RGBA(138, 108, 108, 255); // 322
		static constexpr s32 SAND_COLOR  = RGBA(243, 243,  90, 255); // 550
	
		MapData map;

	public:
		World() noexcept;
		~World() noexcept = default;

		void tick() noexcept;
		// Changes 'map.data' for stteped tiles
		void on_tile_stepped(const s32 x, const s32 y) const noexcept;
		// Returns true for passable tiles
		bool may_pass(const s32 x, const s32 y, const bool can_swim) const noexcept;
		// Damage a tile
		void hurt_tile(const s32 x, const s32 y, const ToolItem* tool, const u8 damage) noexcept;

	private:
		WorldGen worldgen;

		// Tick tiles update
		void tile_tick(const s32 x, const s32 y) noexcept;
};
