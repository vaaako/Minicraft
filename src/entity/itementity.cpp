#include "entity/itementity.hpp"
#include "world/world.hpp"
#include "world/worldgen.hpp"

ItemEntity::ItemEntity(Item* item, const s32 x, const s32 y) noexcept
	: item(item) {

	this->x = x;
	this->y = y;

	this->xx = (float)x;
	this->yy = (float)y;
	this->zz = 2.0f;

	// Random initial velocity, gaussian-like spread
	this->xa = WorldGen::random->next_gaussian() * 0.3f;
	this->ya = WorldGen::random->next_gaussian() * 0.2f;
	this->za = WorldGen::random->next_float() * 0.7f + 1.0f;

	this->life_time = 60 * 10 + WorldGen::random->next_int(60);
}

ItemEntity::~ItemEntity() noexcept {
	delete item;
}

void ItemEntity::update(World& world) noexcept {
	this->time++;
	if(this->time >= this->life_time) {
		this->removed = true;
		return;
	}

	this->xx += this->xa;
	this->yy += this->ya;
	this->zz += this->za;

	// bounce off the ground
	if(this->zz < 0) {
		this->zz = 0;
		this->za *= -0.5f;
		this->xa *= 0.6f;
		this->ya *= 0.6f;
	}
	this->za -= 0.15f; // gravity


	// move integer position, keep fractional remainder for smooth motion
	const s32 ox = this->x;
	const s32 oy = this->y;
	const s32 nx = (s32)this->xx;
	const s32 ny = (s32)this->yy;
	const s32 expected_x = nx - this->x;
	const s32 expected_y = ny - this->y;

	this->move(world, expected_x, expected_y);

	const s32 got_x = this->x - ox;
	const s32 got_y = this->y - oy;
	this->xx += got_x - expected_x;
	this->yy += got_y - expected_y;

	// Pickup check: if player is touching this item and enough time passed
	if(time > 30) {
		// Distance check against player
		const s32 dx = (s32)world.player.x - (s32)x;
		const s32 dy = (s32)world.player.y - (s32)y;
		if(dx * dx + dy * dy < (xr + world.player.xr) * (xr + world.player.xr)) {
			world.player.inventory.add(item);
			item = nullptr; // prevent double-delete
			removed = true;
		}
	}
}

void ItemEntity::draw(Renderer& renderer) noexcept {
	if(this->item == nullptr) return;

	// Blink before disappearing
	if(this->time >= this->life_time - 6 * 20) {
		if(this->time / 6 % 2 == 0) return;
	}

	renderer.draw(this->item->get_icon_sprite(), x - 4, y - 4 - (s32)this->zz);
}
