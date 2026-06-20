#pragma once

#include "gfx/renderer.hpp"
#include "gfx/sprite.hpp" // Just "sprite.hpp" doesn't work on lsp for some reason
#include "psptypes.h"

class World;

// Interactable
class Entity {
	public:
		// World position
		s32 x, y;
		// Collision radius
		u32 xr = 6, yr = 6;
		bool can_swim = true;
		// True if must remove from world
		bool removed = false;

	public:
		Entity() noexcept = default;
		virtual ~Entity() = default;

		virtual void update(World& world) noexcept = 0;
		virtual void draw(Renderer& renderer) noexcept = 0;

		bool move(const World& world, const s32 xa, const s32 ya) noexcept;
		// Check if trying to move to a tile
		bool move2(const World& world, const s32 xa, const s32 ya) noexcept;

		// Returns current animation frame based on timer and speed
		u32 get_anim_frame(const u32 frame_count) const;

		// Dislocate "anim_timer" to the right and returns the last bytes.
		// The higher the "anim_speed" value is, the last byte changes less often
		bool should_flip() const noexcept;

	protected:
		Sprite sprite;

		// Animation
		u32 anim_timer = 0; // Counts ticks before switching frame
		u32 anim_speed = 3; // bit shift: 4 = slow, 3 = medium, 2 = fast
};
