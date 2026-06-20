#pragma once

#include "item/item.hpp"
#include "item/resource/resource.hpp"

// An item that represents a stackable resource.
// Multiple pickups of the same resource stack in inventory
class ResourceItem : public Item {
	public:
		Resource* resource;
		u32 count;

		ResourceItem(Resource* resource, const u32 count = 1) noexcept;
		~ResourceItem() noexcept override = default;

		Sprite get_icon_sprite() const noexcept override;
		std::string get_name() const noexcept override;
		bool is_depleted() const noexcept override;
		void render_inventory(Renderer& renderer, const u32 x, const u32 y) const noexcept override;
};
