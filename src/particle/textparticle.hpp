#pragma once

#include "entity/entity.hpp"
#include "gfx/pallete.hpp"
#include <string>

class TextParticle : public Entity {
	public:
		TextParticle(const std::string& msg, const u32 x, const u32 y, const Palette& col) noexcept;
		TextParticle(const s32 num, const u32 x, const u32 y, const Palette& col) noexcept;
		~TextParticle() noexcept override = default;

		void update(World& world) noexcept override;
		void draw(Renderer& renderer) noexcept override;

	private:
		std::string msg;
		Palette col;
		u32 time = 0;

		float xx, yy, zz;
		float xa, ya, za;
};
