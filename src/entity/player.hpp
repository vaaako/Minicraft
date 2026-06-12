#pragma once

#include "mob.hpp"

class Player : public Mob {
	public:
		Player() noexcept;

		void update() noexcept override;
		void draw() noexcept override;

	private:
		u32 walk_dist = 0;
};
