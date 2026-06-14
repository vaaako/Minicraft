#pragma once

#include "entity/player.hpp"
#include "gfx/renderer.hpp"
#include "menu/menu.hpp"
#include "world/world.hpp"

class Game {
	public:
		Game() noexcept;
		~Game() noexcept;

		// sets the active menu, nullptr to close
		void set_menu(Menu* menu) noexcept;

		void update() noexcept;
		void draw() noexcept;

	private:
		Renderer renderer;
		Player player;
		World world;
		Menu* menu = nullptr;

	private:
		void draw_objs() noexcept;
		void draw_ui() noexcept;
};
