#include "item/toolitem.hpp"
#include "gfx/font.hpp"
#include "world/worldgen.hpp"

const char* ToolItem::LEVEL_NAMES[ToolItem::MAX_LEVEL] = {
	"Wood", "Rock", "Iron", "Gold", "Gem"
};

const Palette ToolItem::LEVEL_COLORS[ToolItem::MAX_LEVEL] = {
	// -1, 100, 321, 431
	{ RGBA(0, 0, 0, 0), RGBA(36, 6, 6, 255), RGBA(136, 105, 75, 255), RGBA(184, 154, 93, 255) },
	// -1, 100, 321, 111
	{ RGBA(0, 0, 0, 0), RGBA(36, 6, 6, 255), RGBA(136, 105, 75, 255), RGBA( 50,  50,  50, 255) },
	// -1, 100, 321, 555
	{ RGBA(0, 0, 0, 0), RGBA(36, 6, 6, 255), RGBA(136, 105, 75, 255), RGBA(255, 255, 255, 255) },
	// -1, 100, 321, 550
	{ RGBA(0, 0, 0, 0), RGBA(36, 6, 6, 255), RGBA(136, 105, 75, 255), RGBA(243, 243,  90, 255) },
	// -1, 100, 321, 055
	{ RGBA(0, 0, 0, 0), RGBA(36, 6, 6, 255), RGBA(136, 105, 75, 255), RGBA( 71, 224, 224, 255) }
};

ToolItem::ToolItem(ToolType* type, const u8 level) noexcept : type(type), level(level) {}

Sprite ToolItem::get_icon_sprite() const noexcept {
	Sprite s;
	s.x = this->type->sx;
	s.y = 5;
	s.palette = this->LEVEL_COLORS[this->level];
	return s;
}

std::string ToolItem::get_name() const noexcept {
	return std::string(this->LEVEL_NAMES[level]) + " " + this->type->name;
}

bool ToolItem::can_attack() const noexcept {
	return true;
}

u8 ToolItem::get_attack_damage_bonus() const noexcept {
	if(this->type == ToolType::axe)   return (this->level + 1) * 2 + WorldGen::random->next_int(4);
	if(this->type == ToolType::sword) return (this->level + 1) * 3 + WorldGen::random->next_int(2 + this->level * this->level * 2);
	return 1;
}

void ToolItem::render_inventory(Renderer& renderer, const u32 x, const u32 y) const noexcept {
	renderer.draw(this->get_icon_sprite(), x, y);
	Font::draw(renderer, this->get_name(), x + 8, y);
}
