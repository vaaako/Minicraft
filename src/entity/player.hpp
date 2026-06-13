#pragma once

#include "mob.hpp"

class Player : public Mob {
	public:
		Player() noexcept;

		void update() noexcept override;
		void draw(Renderer& renderer) noexcept override;
};
