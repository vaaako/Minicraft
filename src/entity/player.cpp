#include "player.hpp"
#include <oslib/oslib.h>

Player::Player() noexcept {
	// Start in the center of the screen
	this->x = 240;
	this->y = 136;

	this->sprite.x = 0;
	this->sprite.y = 14; // Player tile Y location
	this->sprite.w = 2; // Two tiles
	this->sprite.h = 2;
	this->sprite.scale = 1; // x2
	this->sprite.palette = {
		RGBA(0, 0, 0, 0), // idx 0: -1
		RGBA( 51,   0,   0, 255), // idx 1: 100 = outline
		RGBA(102, 102,   0, 255), // idx 2: 220 = cloth
		RGBA(255, 153, 102, 255), // idx 3: 532 = skin
	};
}

void Player::update() noexcept {
	this->moving = false;

	// Left-right first so if up/down and left/right are held together
	// the up/down sprite will be rendered

	if(osl_pad.held.left) {
		this->x -= this->speed;
		this->dir = Mob::Direction::Left;
		this->moving = true;

	} else if(osl_pad.held.right) {
		this->x += this->speed;
		this->dir = Mob::Direction::Right;
		this->moving = true;
	}

	if(osl_pad.held.up) {
		this->y -= this->speed;
		this->dir = Mob::Direction::Up;
		this->moving = true;

	} else if(osl_pad.held.down) {
		this->y += this->speed;
		this->dir = Mob::Direction::Down;
		this->moving = true;
	}

	if(this->moving) this->anim_timer = (this->anim_timer + 1) & 255; // wraps 0-255
}

void Player::draw(Renderer& renderer) noexcept {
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
	renderer.draw(this->sprite, this->x, this->y);
}
