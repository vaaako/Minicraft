#pragma once

#include "gfx/renderer.hpp"

// Base class for all game menus
class Menu {
	public:
		enum class Result : u8 {
			Continue,
			Close
		};

		inline Menu() noexcept = default;
		virtual ~Menu() noexcept  = default;
		// Called every frame while menu is open
		virtual Menu::Result tick() noexcept = 0;
		// Renders the menu to the screen
		virtual void render(Renderer& renderer) noexcept = 0;
};
