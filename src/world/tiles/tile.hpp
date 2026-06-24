#pragma once

#include "item/tooltype.hpp"
#include "psptypes.h"
#include <unordered_map>

struct Tile {
	enum : u8 {
		WATER = 0,
		ROCK,
		GRASS,
		SAND,
		TREE,
		FLOWER,
		CACTUS,
		STAIR_DOWN,

		DIRT
	};

	struct Properties {
		u8 max_health;
		// Tile to become when destroyed
		u8 replace_tile;
		// 1 = any
		int required_tool_flags;
	};

	std::unordered_map<u8, Tile::Properties> PROPS = {
		{ TREE, Properties { 20, Tile::GRASS, ToolType::TOOL_NONE | ToolType::TOOL_AXE } },
		{ ROCK, Properties { 50, Tile::DIRT, ToolType::TOOL_AXE } }
	};
};

// if(PROPS[tile].required_tool_flags & player.tool)
