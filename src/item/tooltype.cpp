#include "item/tooltype.hpp"

ToolType* ToolType::shovel  = new ToolType("Shvl", 0);
ToolType* ToolType::hoe     = new ToolType("Hoe",  1);
ToolType* ToolType::sword   = new ToolType("Swrd", 2);
ToolType* ToolType::pickaxe = new ToolType("Pick", 3);
ToolType* ToolType::axe     = new ToolType("Axe",  4);

ToolType::ToolType(const char* name, const u8 sx) noexcept
	: name(name), sx(sx) {}
