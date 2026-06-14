#pragma once

#include "psptypes.h"


// Holds the raw tile and auxiliary data arrays for a generated level
// tiles: stores the tile type for each position
// data: stores extra per-tile info (e.g. flower color).
// Both arrays are 'w * h' in size
struct MapData {
	~MapData() noexcept;

	// Tiles location
	u8* tiles;
	// World data (e.g., damage, sand tick, flower color etc)
	u8* data;
	u32 w, h;

	u8 get_tile(const s32 x, const s32 y) const  noexcept;
};
