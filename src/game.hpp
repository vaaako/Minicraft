#pragma once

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
		// Descolate world to keep player at the center
		s32 cam_x, cam_y;
		Renderer renderer;
		World world;
		Menu* menu = nullptr;

	private:
		void draw_tiles() noexcept;
		void draw_ui() noexcept;
};
