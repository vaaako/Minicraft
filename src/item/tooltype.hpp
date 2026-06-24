#pragma once

#include "psptypes.h"

// Defines the type of a tool
struct ToolType {
	enum Flags : u8 {
		TOOL_NONE    = 1 << 0,
		TOOL_SHOVEL  = 1 << 1,
		TOOL_HOE     = 1 << 2,
		TOOL_SWORD   = 1 << 3,
		TOOL_PICKAXE = 1 << 4,
		TOOL_AXE     = 1 << 5,
	};

	static ToolType* shovel;
	static ToolType* hoe;
	static ToolType* sword;
	static ToolType* pickaxe;
	static ToolType* axe;

	const char* name;
	const u8 sx; // Sprite X

	ToolType(const char* name, const u8 sx) noexcept;
};
