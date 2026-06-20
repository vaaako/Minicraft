#pragma once

#include "entity/entity.hpp"
#include "item/item.hpp"

class ItemEntity : public Entity {
	public:
		Item* item;

		ItemEntity(Item* item, const s32 x, const s32 y) noexcept;
		~ItemEntity() noexcept;

		void update(World& world) noexcept override;
		void draw(Renderer& renderer) noexcept override;

	private:
		// floating point position for smooth physics
		float xx, yy, zz;
		float xa, ya, za;

		// Collision radius
		u32 xr = 3, yr = 3;

		u32 time = 0;
		u32 life_time;
};
