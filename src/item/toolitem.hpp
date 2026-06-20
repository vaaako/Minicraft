#pragma once

#include "gfx/pallete.hpp"
#include "item/item.hpp"
#include "item/tooltype.hpp"

// Tool item with a type and level (wood, rock, iron ...).
// Level affects damage and what materials can be harvested
class ToolItem : public Item {
	public:
		static constexpr u8 MAX_LEVEL = 5;
		static const char* LEVEL_NAMES[MAX_LEVEL];
		static const Palette LEVEL_COLORS[MAX_LEVEL];

		ToolType* type;
		u8 level;

		ToolItem(ToolType* type, const u8 level) noexcept;
		~ToolItem() noexcept override = default;

		Sprite get_icon_sprite() const noexcept override;
		std::string get_name() const noexcept override;
		u8 get_attack_damage_bonus() const noexcept override;
		bool can_attack() const noexcept override;
		void render_inventory(Renderer& renderer, const u32 x, const u32 y) const noexcept override;
};
