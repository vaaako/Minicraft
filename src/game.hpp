#pragma once

#include "entity/player.hpp"
#include "gfx/renderer.hpp"
#include "world/world.hpp"
class Game {
	public:
		Game() noexcept;
		~Game() noexcept;

		void update() noexcept;
		void draw() noexcept;

	private:
		Renderer renderer;
		Player player;
		World world;

	private:

		void draw_objs() noexcept;
		void draw_ui() noexcept;
};
