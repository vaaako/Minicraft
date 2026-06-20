#pragma once

#include "entity/entity.hpp"

class SmashParticle : public Entity {
	public:
		SmashParticle(const s32 x, const s32 y) noexcept;
		~SmashParticle() noexcept override = default;

		void update(World& world) noexcept override;
		void draw(Renderer& renderer) noexcept override;

	private:
		u32 time = 0;
};
