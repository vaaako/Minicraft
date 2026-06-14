#pragma once

#include "mob.hpp"

class Player : public Mob {
	public:
		Player() noexcept;

		void update(const World& world) noexcept override;
		void draw(Renderer& renderer) noexcept override;
};
