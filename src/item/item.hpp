#pragma once

#include "entity/mob.hpp"
#include "gfx/renderer.hpp"
#include "psptypes.h"

#include <string>

class Player;

// Base class for all items in the game
struct Item {
	virtual ~Item() noexcept = default;

	// Returns the sprite used to represent this item when dropped in the world
	virtual Sprite get_icon_sprite() const noexcept = 0;
	// returns the sprite X position in the spritesheet
	virtual u8 get_sprite() const noexcept { return 0; }
	// returns the item name shown in inventory
	virtual std::string get_name() const noexcept { return ""; }
	// renders the item icon in the inventory list
	virtual void render_inventory(Renderer& renderer, const u32 x, const u32 y) const noexcept {}
	// returns bonus attack damage for this item
	virtual u8 get_attack_damage_bonus() const noexcept { return 0; }
	// returns true if item can be used to attack
	virtual bool can_attack() const noexcept { return false; }
	// returns true if item has been consumed/broken
	virtual bool is_depleted() const noexcept { return false; }
	// called when item interacts with a tile
	virtual bool interact_on(World& world, const u32 x, u32 y, Player& player, Mob::Direction attack_dir) noexcept { return false; }
};
