#include "menu/inventorymenu.hpp"
#include "entity/player.hpp"
#include "gfx/font.hpp"

InventoryMenu::InventoryMenu(Player& player) noexcept : player(player) {
	// if player has an active item, put it back in inventory first
	if(player.active_item != nullptr) {
		player.inventory.add(player.active_item, 0);
		player.active_item = nullptr;
	}
}


Menu::Result InventoryMenu::tick() noexcept {
	// close menu
	if(osl_pad.pressed.square || osl_pad.pressed.circle) return Menu::Result::Close;

	const u32 len = this->player.inventory.items.size();
	if(osl_pad.pressed.up) this->selected--;
	if(osl_pad.pressed.down) this->selected++;

	// Wrap selection
	if(len == 0) this->selected = 0;
	if(this->selected < 0) this->selected += len;
	if(this->selected >= len) this->selected -= len;

	// Select item as active
	if(osl_pad.pressed.cross && len > 0) {
		this->player.active_item = this->player.inventory.remove(this->selected);
		return Menu::Result::Close;
	}

	return Menu::Result::Continue;
}

void InventoryMenu::render(Renderer& renderer) noexcept {
	Font::render_frame(renderer, "inventory", 1, 1, 12, 9);
	if(this->player.inventory.items.empty()) return; // Nothing to render
	this->render_item_list(renderer, selected, 1, 1, 12, 9);
}

void InventoryMenu::render_item_list(Renderer& renderer, const s32 selected, const u32 x0, const u32 y0, const u32 x1, const u32 y1) {
	static const Palette cursor_pal = Palette {
		RGBA( 11,  11, 164, 255), // idx 0: 5
		RGBA(255, 255, 255, 255), // idx 1: 555
		RGBA(255, 255, 255, 255), // idx 2: 555
		RGBA(255, 255, 255, 255), // idx 3: 555
	};

	const s32 w = x1 - x0;
	const s32 h = y1 - y0 - 1; // visible rows inside the frame (subtract top and bottom border)
	const s32 len = this->player.inventory.items.size();

	// limit visible items to the frame height
	s32 i1 = len;
	if(i1 > h) i1 = h;

	s32 io = selected - h / 2; // keeps selected item centered vertically
	// clamp to avoid scrolling past the end
	const s32 height_diff = len - h;
	if(io > height_diff) io = height_diff;
	if(io < 0) io = 0;

	// render each visible item
	for(s32 i = 0; i < i1; i++) {
		this->player.inventory.items[i + io]->render_inventory(
			renderer,
			(x0 + 1) * 8, // Inside left border
			(i + 1 + y0) * 8 // offset by row index
		);
	}

	// draw selection cursor next to selected item
	const s32 yy = selected + 1 - io + y0;
	Font::draw(renderer, ">", (x0 + 0) * 8, yy * 8, cursor_pal);
	Font::draw(renderer, "<", (x0 + w) * 8, yy * 8, cursor_pal);
}
