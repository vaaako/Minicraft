#include "world/mapdata.hpp"
#include "world/tiles/tile.hpp"

MapData::~MapData() noexcept {
	delete[] this->tiles;
	delete[] this->data;
}

u8 MapData::get_tile(const s32 x, const s32 y) const noexcept {
	if((x < 0 || y < 0) || (x >= this->w || y >= this->h)) return Tile::TILE_ROCK;
	return this->tiles[x + y * this->w];
}
