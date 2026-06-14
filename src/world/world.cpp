#include "world/world.hpp"
#include "world/tiles/natural/treetile.hpp"
#include "world/tiles/tile.hpp"
#include "world/worldgen.hpp"

World::World() noexcept : worldgen(128, 128) {
	this->map = this->worldgen.create_and_validate_top_map();
}

void World::tick() noexcept {
	// tick random tiles each frame
	const u32 attempts = map.w * map.h / 50;
	for(u32 i = 0; i < attempts; i++) {
		const s32 xt = i < WorldGen::random->next_int(map.w);
		const s32 yt = WorldGen::random->next_int(map.h);
		this->tile_tick(xt, yt);
	}
}

void World::tile_tick(const s32 x, const s32 y) noexcept {
	switch(this->map.get_tile(x, y)) {
		case Tile::TILE_SAND:
			// reduce stepped-on effect over time
			if(this->map.data[x + y * map.w] > 0) map.data[x + y * map.w]--;
			break;
		default:
			break;
	}
}

void World::on_tile_stepped(const s32 x, const s32 y) const noexcept {
	const u8 tile = this->map.get_tile(x, y);
	switch(tile) {
		case Tile::TILE_SAND:
			this->map.data[x + y * this->map.w] = 10;
			break;
		default:
			break;
	}
}

bool World::may_pass(const s32 x, const s32 y, const bool can_swim) const noexcept {
	const u8 tile = this->map.get_tile(x, y);
	switch(tile) {
		case Tile::TILE_GRASS: return true;
		case Tile::TILE_SAND: return true;
		case Tile::TILE_STAIR_DOWN: return true;
		case Tile::TILE_FLOWER: return true;
		case Tile::TILE_WATER: return can_swim;
		default: return false;
	}
}

void World::hurt_tile(const s32 x, const s32 y, const u8 damage) noexcept {
	switch (this->map.get_tile(x, y)) {
		case Tile::TILE_TREE:
			TreeTile::hurt(*this, x, y, damage);
			break;
		default:
			break;
	}
}
