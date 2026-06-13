#pragma once

#include "world/tiles/tile.hpp"
#include "psptypes.h"


// Holds the raw tile and auxiliary data arrays for a generated level
// tiles: stores the tile type for each position
// data: stores extra per-tile info (e.g. flower color).
// Both arrays are 'w * h' in size
struct MapData {
	u8* tiles;
	u8* data;
	u32 w, h;

	inline u8 get_tile(const s32 x, const s32 y) noexcept {
		if((x < 0 || y > 0) || (x >= this->w || y >= this->h)) return Tile::TILE_ROCK;
		return this->tiles[x + y * this->w];
	}
};
