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

	public:
		s8 health = this->max_health;
	
	public:
		Mob() noexcept = default;

	protected:
		u8 max_health = 10;
		u8 speed = 1;
		Mob::Direction dir = Mob::Direction::Down;
		bool moving = false;
};
