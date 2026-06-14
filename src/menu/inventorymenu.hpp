#pragma once

#include "menu/menu.hpp"

class Player;

class InventoryMenu : public Menu {
	public:
		InventoryMenu(Player& player) noexcept;
		~InventoryMenu() noexcept override = default;

		Menu::Result tick() noexcept override;
		void render(Renderer& renderer) noexcept override;

	protected:
		// Renders a scrollable list of items
		void render_item_list(Renderer& renderer, const s32 selected, const u32 x0, const u32 y0, const u32 x1, const u32 y1);

	private:
		Player& player;
		s32 selected = 0;
};
