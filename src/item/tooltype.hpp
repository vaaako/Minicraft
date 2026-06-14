#pragma once

#include "psptypes.h"

// Defines the type of a tool
struct ToolType {
	static ToolType* shovel;
	static ToolType* hoe;
	static ToolType* sword;
	static ToolType* pickaxe;
	static ToolType* axe;

	const char* name;
	const u8 sx; // Sprite X

	ToolType(const char* name, const u8 sx) noexcept;
};
