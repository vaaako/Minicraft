#include "item/resourceitem.hpp"
#include "gfx/font.hpp"

ResourceItem::ResourceItem(Resource* resource, const u32 count) noexcept
	: resource(resource), count(count) {}


Sprite ResourceItem::get_icon_sprite() const noexcept {
	Sprite s;
	s.x = this->resource->sx;
	s.y = this->resource->sy;
	s.palette = resource->pal;
	return s;
}

std::string ResourceItem::get_name() const noexcept {
	return this->resource->name;
}

bool ResourceItem::is_depleted() const noexcept {
	return this->count <= 0;
}

void ResourceItem::render_inventory(Renderer& renderer, const u32 x, const u32 y) const noexcept {
	// draw resource sprite
	renderer.draw(this->get_icon_sprite(), x, y);

	// draw count
	static const Palette count_pal = Palette {
		RGBA(  0,   0,   0,   0), // idx 0: -1 transparent
		RGBA(204, 204, 204, 255), // idx 1: 444
		RGBA(204, 204, 204, 255), // idx 2: 444
		RGBA(204, 204, 204, 255)  // idx 3: 444
	};

	const u32 cc = (count > 999) ? 999 : count;
	Font::draw(renderer, std::to_string(cc), x + 8, y, count_pal);
	Font::draw(renderer, resource->name,     x + 32, y);
}
