#pragma once

#include "entity.hpp"

// Walkable entity
class Mob : public Entity {
	public:
		enum class Direction : u8 {
			Up,
			Right,
			Down,
			Left
		};

		Mob() noexcept = default;

		u32 speed = 1;
	protected:
		u32 max_health;
		s32 health;
		Mob::Direction dir = Mob::Direction::Down;
		bool moving = false;
};
