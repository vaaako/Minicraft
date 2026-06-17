#include "game.hpp"
#include "dimensions.hpp"

#include "item/toolitem.hpp"
#include "menu/inventorymenu.hpp"
#include "world/tiles/dirttile.hpp"
#include "world/tiles/natural/flowertile.hpp"
#include "world/tiles/natural/stairstile.hpp"
#include "world/tiles/natural/cactustile.hpp"
#include "world/tiles/natural/grasstile.hpp"
#include "world/tiles/natural/rocktile.hpp"
#include "world/tiles/natural/sandtile.hpp"
#include "world/tiles/natural/treetile.hpp"
#include "world/tiles/natural/watertile.hpp"
#include "world/tiles/tile.hpp"
#include "world/worldgen.hpp"

Game::Game() noexcept : renderer("assets/sprites/spritesheet.png") {
	this->player.inventory.add(new ToolItem(ToolType::axe, 0));
	this->player.inventory.add(new ToolItem(ToolType::pickaxe, 0));
	this->player.inventory.add(new ToolItem(ToolType::sword, 0));
}

Game::~Game() noexcept {
	delete WorldGen::random;
}


void Game::set_menu(Menu* menu) noexcept {
	delete this->menu; // delete previous menu
	this->menu = menu;
}

void Game::update() noexcept {
	if(this->menu != nullptr) {
		const Menu::Result res = this->menu->tick(); // Menu closes here
		if(res == Menu::Result::Close) this->set_menu(nullptr);
		return; // Pause game while menu is open
	}

	if(osl_pad.pressed.square) {
		this->set_menu(new InventoryMenu(this->player));
	}

	this->player.update(this->world);
}

void Game::draw() noexcept {
	this->renderer.clear();
	this->renderer.begin_draw();

	this->draw_objs();
	this->draw_ui();

	this->renderer.flush();
}

void Game::draw_objs() noexcept {
	// Descolate this->world to keep player at the center
	const s32 cam_x = this->player.x - Dimensions::PSP_WIDTH4;
	const s32 cam_y = this->player.y - Dimensions::PSP_HEIGHT4;

	// Tells first visible tiles.
	// Camera position is in pixels (e.g., 784)
	// Dividng by 16 converts pixels to tile index (e.g., 784 / 16 = 49)
	// This tells which tile to start rendering from,
	// so don't render tiles that are off-screen o the left/top
	//
	// Without it, the loop would start on (0, 0),
	// which may be outside the screen
	const s32 start_x = cam_x >> 4; // same as 'x / 16'
	const s32 start_y = cam_y >> 4;

	this->renderer.set_offset(cam_x, cam_y);
	// '/ 16': Calc how many sprites inside the screen
	// +1 to make partial tiles also visible
	// (+2 because 136 / 16 = 8.5)
	for(s32 y = 0; y < (Dimensions::PSP_HEIGHT2 / 16) + 2; y++) {
		for(s32 x = 0; x < (Dimensions::PSP_WIDTH2  / 16) + 1; x++) {
			const s32 tile_x = start_x + x;
			const s32 tile_y = start_y + y;

			// NOTE: switch-case because is faster than vtable lookup
			switch (this->world.map.get_tile(tile_x, tile_y)) {
				case Tile::TILE_GRASS:
					GrassTile::render(this->renderer, this->world, tile_x, tile_y);
					break;
				case Tile::TILE_WATER:
					WaterTile::render(this->renderer, this->world, tile_x, tile_y);
					break;
				case Tile::TILE_ROCK:
					RockTile::render(this->renderer, this->world, tile_x, tile_y);
					break;
				case Tile::TILE_SAND:
					SandTile::render(this->renderer, this->world, tile_x, tile_y);
					break;
				case Tile::TILE_TREE:
					TreeTile::render(this->renderer, this->world, tile_x, tile_y);
					break;
				case Tile::TILE_CACTUS:
					CactusTile::render(this->renderer, this->world, tile_x, tile_y);
					break;
				case Tile::TILE_FLOWER:
					FlowerTile::render(this->renderer, this->world, tile_x, tile_y);
					break;
				case Tile::TILE_STAIR_DOWN:
					StairsTile::render(this->renderer, this->world, tile_x, tile_y);
					break;

				case Tile::TILE_DIRT:
					DirtTile::render(this->renderer, this->world, tile_x, tile_y);
					break;
			}
		}
	}
	this->renderer.set_offset(0, 0);

	this->player.draw(this->renderer);
}


void Game::draw_ui() noexcept {
	if(this->menu != nullptr) this->menu->render(this->renderer);
}
