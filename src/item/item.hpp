#pragma once

#include "entity/player.hpp"
#include "gfx/renderer.hpp"
#include "psptypes.h"
#include "world/world.hpp"

// Base class for all items in the game
struct Item {
	virtual ~Item() = default;

	// returns the sprite X position in the spritesheet
	virtual s32 get_sprite() const noexcept { return 0; }
	// returns the item name shown in inventory
	virtual const char* get_name() const noexcept { return ""; }
	// renders the item icon in the inventory list
	virtual void render_inventory(Renderer& renderer, const u16 x, const u16 y) const noexcept {}
	// returns bonus attack damage for this item
	virtual s32 get_attack_damage_bonus() const noexcept { return 0; }
	// returns true if item can be used to attack
	virtual bool can_attack() const noexcept { return false; }
	// returns true if item has been consumed/broken
	virtual bool is_depleted() const noexcept { return false; }
	// called when item interacts with a tile
	virtual bool interact_on(World& world, const s32 x, s32 y, Player& player, s32 attack_dir) noexcept { return false; }
};
