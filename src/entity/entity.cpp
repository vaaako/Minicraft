#include "entity.hpp"
#include "world/world.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/entity/Entity.cpp


bool Entity::move(const World& world, const s32 xa, const s32 ya) noexcept {
	if(xa == 0 && ya == 0) return true;

	bool stopped = true;
	if(xa != 0 && this->move2(world, xa, 0)) stopped = false;
	if(ya != 0 && this->move2(world, 0, ya)) stopped = false;
	if(!stopped) {
		// Check which tile is touching
		const s32 xt = this->x >> 4; // same as 'x / 16'
		const s32 yt = this->y >> 4;
		world.on_tile_stepped(xt, yt); // Notify stepped tile
	}
	return !stopped;
}

bool Entity::move2(const World& world, const s32 xa, const s32 ya) noexcept {
	if(xa != 0 && ya != 0) return false;

	// current tile bounds
	const s32 xto0 = (this->x - xr) >> 4;
	const s32 yto0 = (this->y - yr) >> 4;
	const s32 xto1 = (this->x + xr) >> 4;
	const s32 yto1 = (this->y + yr) >> 4;

	// new tile bounds after move
	const s32 xt0 = (this->x + xa - xr) >> 4;
	const s32 yt0 = (this->y + ya - yr) >> 4;
	const s32 xt1 = (this->x + xa + xr) >> 4;
	const s32 yt1 = (this->y + ya + yr) >> 4;

	// check tile collision
	for(s32 yt = yt0; yt <= yt1; yt++) {
		for(s32 xt = xt0; xt <= xt1; xt++) {
			// skip tiles already inside
			if(xt >= xto0 && xt <= xto1 && yt >= yto0 && yt <= yto1) continue;
			if(!world.may_pass(xt, yt, this->can_swim)) return false;
		}
	}

	this->x += xa;
	this->y += ya;
	return true;
}


u32 Entity::get_anim_frame(const u32 frame_count) const {
	return (this->anim_timer >> this->anim_speed) % frame_count;
}

bool Entity::should_flip() const noexcept {
	return (this->anim_timer >> this->anim_speed) & 1;
}
