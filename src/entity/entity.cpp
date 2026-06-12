#include "entity.hpp"

u32 Entity::get_anim_frame(const u32 frame_count) const {
	return (this->anim_timer >> this->anim_speed) % frame_count;
}

bool Entity::should_flip() const noexcept {
	return (this->anim_timer >> this->anim_speed) & 1;
}
