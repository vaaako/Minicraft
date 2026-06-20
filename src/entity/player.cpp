#include "player.hpp"
#include "item/toolitem.hpp"
#include "menu/inventorymenu.hpp"
#include "world/world.hpp"
#include "world/worldgen.hpp"
#include <oslib/oslib.h>

Player::Player() noexcept {
	// World position
	this->x = 64 * 16;
	this->y = 64 * 16;

	this->sprite.x = 0;
	this->sprite.y = 14; // Player tile Y location
	this->sprite.w = 2; // Two tiles
	this->sprite.h = 2;
	this->sprite.scale = 1; // x2
	this->sprite.palette = {
		RGBA(  0,   0,   0,   0), // idx 0: -1
		RGBA( 36,   6,   6, 255), // idx 1: 100 = outline
		RGBA( 97,  97,  36, 255), // idx 2: 220 = cloth
		RGBA(223, 162, 132, 255), // idx 3: 532 = skin
	};
}

void Player::update(World& world) noexcept {
	// Left-right first so if up/down and left/right are held together
	// the up/down sprite will be rendered

	this->moving = false; // Stop animation
	s32 xa = 0;
	s32 ya = 0;

	if(osl_pad.held.left) {
		xa -= this->speed;
		this->dir = Mob::Direction::Left;
	} else if(osl_pad.held.right) {
		xa = this->speed;
		this->dir = Mob::Direction::Right;
	}

	if(osl_pad.held.up) {
		ya = -this->speed;
		this->dir = Mob::Direction::Up;
	} else if(osl_pad.held.down) {
		ya = this->speed;
		this->dir = Mob::Direction::Down;
	}

	// Can only attack when 'attack_time' is 0
	if(this->attack_time > 0) this->attack_time--;
	if(osl_pad.pressed.cross) {
		this->attack(world);
	}

	// Check stamina
	if(this->stamina < this->max_stamina) {
		if(this->stamina <= 0 && this->stamina_recharge_delay == 0 && this->stamina_recharge == 0) {
			this->stamina_recharge_delay = 40; // penalty for getting to zero stamina
		}

		if(this->stamina_recharge_delay > 0) {
			this->stamina_recharge_delay--;
		}

		if(this->stamina_recharge_delay == 0) {
			this->stamina_recharge++;
			while(this->stamina_recharge > 10) {
				this->stamina_recharge -= 10;
				if(this->stamina < this->max_stamina) this->stamina++;
			}
		}
	}

	// Animation
	if(xa != 0 || ya != 0) this->moving = this->move(world, xa, ya);
	if(this->moving) this->anim_timer = (this->anim_timer + 1) & 255; // wraps 0-255
}

void Player::draw(Renderer& renderer) noexcept {
	// Draw ui
	Sprite s;
	s.x = 0;
	s.y = 12; // heart sprite
	s.w = 1;
	s.h = 1;

	const s32 bottom = Renderer::HEIGHT - 16;

	for(u32 i = 0; i < 10; i++) {
		// hearts
		s.x = 0; s.y = 12;
		s.palette = (i < this->health) ? this->heart_full : this->heart_empty;
		renderer.draw(s, i * 8, bottom);

		// stamina
		s.x = 1; s.y = 12;
		if(this->stamina_recharge_delay > 0) {
			// pulsing when recharging
			s.palette = (this->stamina_recharge_delay / 4 % 2 == 0)
				? this->stamina_recharge_pal : this->stamina_empty;
		} else {
			s.palette = (i < this->stamina) ? this->stamina_full : this->stamina_empty;
		}
		renderer.draw(s, i * 8, bottom + 8);
	}

	if(this->active_item != nullptr) {
		this->active_item->render_inventory(renderer, 10 * 8, Renderer::HEIGHT  - 16);
	}


	// Sprite column in the sheet depends on direction and animation frame
	
	// 0 = down, 1 = up, 2 = side1, 3 = side2
	u8 sx = 0; // Player sprite starts on 15
	this->sprite.flip_x = false;
	switch(this->dir) {
		case Mob::Direction::Down:
			sx = 0;
			this->sprite.flip_x = this->should_flip();
			break;
		case Mob::Direction::Up:
			sx = 1;
			this->sprite.flip_x = this->should_flip();
			break;
		case Mob::Direction::Left:
			sx = 2 + this->get_anim_frame(2); // alternates between 2 and 3
			this->sprite.flip_x = true;
			break;
		case Mob::Direction::Right:
			sx = 2 + this->get_anim_frame(2); // alternates between 2 and 3
			this->sprite.flip_x = false;
			break;
	}

	this->sprite.x = sx * this->sprite.w; // Advance by width

	// Player always drawn at the center of the screen
	const s32 screen_x = Renderer::WIDTH2 - 8; // 'WIDTH - 8': minus player size
	const s32 screen_y = Renderer::HEIGHT2 - 8;
	renderer.draw(this->sprite, screen_x, screen_y);

	// If attacking
	if(this->attack_time <= 0) return;

	Sprite slash;
	slash.w = 1;
	slash.h = 1;
	slash.scale = 1;
	slash.y = 13;
	slash.palette = {
		RGBA(  0,   0,   0,   0), // idx 0: -1 transparent
		RGBA(255, 255, 255, 255), // idx 1: 555
		RGBA(255, 255, 255, 255), // idx 2: 555
		RGBA(255, 255, 255, 255)  // idx 3: 555
	};

	const s32 xo = screen_x;
	const s32 yo = screen_y;

	// icon position, set per-direction below
	s32 icon_x = xo;
	s32 icon_y = yo;

	switch(this->dir) {
		case Mob::Direction::Up:
			slash.x = 6;
			slash.flip_x = false; slash.flip_y = false;
			renderer.draw(slash, xo + 0, yo - 4);
			slash.flip_x = true;
			renderer.draw(slash, xo + 8, yo - 4);
			icon_x = xo + 4; icon_y = yo - 4;
			break;

		case Mob::Direction::Down:
			slash.x = 6;
			slash.flip_x = false; slash.flip_y = true;
			renderer.draw(slash, xo + 0, yo + 8 + 4);
			slash.flip_x = true;
			renderer.draw(slash, xo + 8, yo + 8 + 4);
			icon_x = xo + 4; icon_y = yo + 8 + 4;
			break;

		case Mob::Direction::Left:
			slash.x = 7;
			slash.flip_x = true; slash.flip_y = false;
			renderer.draw(slash, xo - 4, yo);
			slash.flip_y = true;
			renderer.draw(slash, xo - 4, yo + 8);
			icon_x = xo - 4; icon_y = yo + 4;
			break;

		case Mob::Direction::Right:
			slash.x = 7;
			slash.flip_x = false; slash.flip_y = false;
			renderer.draw(slash, xo + 8 + 4, yo);
			slash.flip_y = true;
			renderer.draw(slash, xo + 8 + 4, yo + 8);
			icon_x = xo + 8 + 4; icon_y = yo + 4;
			break;
	}

	if(this->active_item != nullptr) renderer.draw(this->active_item->get_icon_sprite(), icon_x, icon_y);
}


bool Player::pay_stamina(const u8 cost) noexcept {
	if(cost > this->stamina) return false;
	this->stamina -= cost;
	this->stamina_recharge = 0; // cooldown
	return true;
}

void Player::attack(World& world) noexcept {
	if(this->attack_time > 0) return;
	this->attack_time = 4; // Reset cooldown

	// Calculate stamina cost based on tool level
	ToolItem* tool = dynamic_cast<ToolItem*>(this->active_item);
	const u8 stamina_cost = (tool != nullptr)  ? 4 - tool->level : 1;
	if(!this->pay_stamina(stamina_cost)) return;

	// Calculate target tile based on direction
	const s32 yo = -2;
	s32 xt = x >> 4;
	s32 yt = (y + yo) >> 4;

	switch (this->dir) {
		case Mob::Direction::Up:
			yt = (y - this->attack_rad + yo) >> 4;
			break;
		case Mob::Direction::Down:
			yt = (y + this->attack_rad + yo) >> 4;
			break;
		case Mob::Direction::Left:
			xt = (x - this->attack_rad) >> 4;
			break;
		case Mob::Direction::Right:
			xt = (x + this->attack_rad) >> 4;
			break;
	}

	// Hurt tile with random damage
	world.hurt_tile(xt, yt,
		tool,
		WorldGen::random->next_int(3) + 1
	);
}
