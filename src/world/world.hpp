#pragma once

#include <oslib/oslib.h>
#include "entity/player.hpp"
#include "gfx/renderer.hpp"
#include "world/mapdata.hpp"
#include "world/worldgen.hpp"
#include <vector>


class ToolItem;
class Entity;

class World {
	public:
		// 'int' to avoid explict convertion when using on palette
		static constexpr s32 GRASS_COLOR = RGBA( 86, 178,  86, 255); // 141
		static constexpr s32 DIRT_COLOR  = RGBA(138, 108, 108, 255); // 322
		static constexpr s32 SAND_COLOR  = RGBA(243, 243,  90, 255); // 550
	
		std::vector<Entity*> entities;
		MapData map;
		Player player;

	public:
		World() noexcept;
		~World() noexcept = default;

		// Adds entity to the world
		void add(Entity* entity) noexcept;
		// Updates all entities, removes dead ones
		void tick() noexcept;
		// Renders all entities
		void render_sprites(Renderer& renderer) noexcept;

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
