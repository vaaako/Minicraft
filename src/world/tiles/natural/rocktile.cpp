#include "world/tiles/natural/rocktile.hpp"
#include "entity/itementity.hpp"
#include "item/resourceitem.hpp"
#include "world/tiles/tile.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/level/tile/RockTile.cpp

// NOTE: (X: 5, 6, 7) are internal rock tiles, that's the reason of flipping

void RockTile::render(Renderer& renderer, const World& world, const s32 x, const s32 y) noexcept {
	const Palette col_pal = Palette {
		RGBA(203, 203, 203, 255), // idx 0: 444
		RGBA(203, 203, 203, 255), // idx 1: 444
		RGBA(153, 153, 153, 255), // idx 2: 333
		RGBA(153, 153, 153, 255)  // idx 3: 333
	};

	const Palette trans_pal = Palette {
		RGBA( 50,  50,  50, 255), // idx 0: 111
		RGBA(203, 203, 203, 255), // idx 1: 444
		RGBA(255, 255, 255, 255), // idx 2: 555
		world.DIRT_COLOR
	};

	// check cardinal neighbors
	const bool u = world.map.get_tile(x, y - 1) != Tile::TILE_ROCK; // up
	const bool d = world.map.get_tile(x, y + 1) != Tile::TILE_ROCK; // down
	const bool l = world.map.get_tile(x - 1, y) != Tile::TILE_ROCK; // left
	const bool r = world.map.get_tile(x + 1, y) != Tile::TILE_ROCK; // right

	// check diagonal neighbors
	const bool ul = world.map.get_tile(x - 1, y - 1) != Tile::TILE_ROCK; // up-left
	const bool dl = world.map.get_tile(x - 1, y + 1) != Tile::TILE_ROCK; // down-left
	const bool ur = world.map.get_tile(x + 1, y - 1) != Tile::TILE_ROCK; // up-right
	const bool dr = world.map.get_tile(x + 1, y + 1) != Tile::TILE_ROCK; // down-right

	Sprite s;
	s.x = 0;
	s.y = 0;
	s.w = 1;
	s.h = 1;

	// top-left
	if(!u && !l) {
		if(!ul) {
			s.x = 0;
			s.y = 0;
			s.palette = col_pal;
			s.flip_x = false;
			s.flip_y = false;
		} else {
			s.x = 7;
			s.y = 0;
			s.palette = trans_pal;
			s.flip_x = true;
			s.flip_y = true;
		}
	} else {
		s.x = (l) ? 6 : 5;
		s.y = (u) ? 2 : 1;
		s.palette = trans_pal;
		s.flip_x = true;
		s.flip_y = true;
	}
	renderer.draw(s, x * 16, y * 16);

	// top-right
	if(!u && !r) {
		if(!ur) {
			s.x = 1;
			s.y = 0;
			s.palette = col_pal;
			s.flip_x = false;
			s.flip_y = false;
		} else {
			s.x = 8;
			s.y = 0;
			s.palette = trans_pal;
			s.flip_x = true;
			s.flip_y = true;
		}
	} else {
		s.x = (r) ? 4 : 5;
		s.y = (u) ? 2 : 1;
		s.palette = trans_pal;
		s.flip_x = true;
		s.flip_y = true;
	}
	renderer.draw(s, x * 16 + 8, y * 16);

	// bottom-left
	if(!d && !l) {
		if(!dl) {
			s.x = 2;
			s.y = 0;
			s.palette = col_pal;
			s.flip_x = false;
			s.flip_y = false;
		} else {
			s.x = 7;
			s.y = 1;
			s.palette = trans_pal;
			s.flip_x = true;
			s.flip_y = true;
		}
	} else {
		s.x = (l) ? 6 : 5;
		s.y = !d;
		s.palette = trans_pal;
		s.flip_x = true;
		s.flip_y = true;
	}
	renderer.draw(s, x * 16, y * 16 + 8);

	// bottom-right
	if(!d && !r) {
		if(!dr) {
			s.x = 3;
			s.y = 0;
			s.palette = col_pal;
			s.flip_x = false;
			s.flip_y = false;
		} else {
			s.x = 8;
			s.y = 1;
			s.palette = trans_pal;
			s.flip_x = true;
			s.flip_y = true;
		}
	} else {
		s.x = (r) ? 4 : 5;
		s.y = !d;
		s.palette = trans_pal;
		s.flip_x = true;
		s.flip_y = true;
	}
	renderer.draw(s, x * 16 + 8, y * 16 + 8);
}


void RockTile::hurt(World& world, const s32 x, const s32 y, const u8 dmg) {
	u8& data  = world.map.data[x + y * world.map.w];
	u8& tile  = world.map.tiles[x + y * world.map.w];

	// Accumulate damage in data array
	const u8 damage = data + dmg;

	// Destroy rock, replace with dirt
	if(damage < 50) {
		data = (u8)damage;
		return;
	}

	// Destroy rock, replace with dirt
	tile = Tile::TILE_DIRT;
	data = 0; // reset

	// drop stone
	const u32 stone_count = WorldGen::random->next_int(4) + 1;
	for(u32 i = 0; i < stone_count; i++) {
		world.add(new ItemEntity(
			new ResourceItem(Resource::stone),
			x * 16 + WorldGen::random->next_int(10) + 3,
			y * 16 + WorldGen::random->next_int(10) + 3
		));
	}

	// chance to drop coal
	const u32 coal_count = WorldGen::random->next_int(2);
	for(u32 i = 0; i < coal_count; i++) {
		world.add(new ItemEntity(
			new ResourceItem(Resource::coal),
			x * 16 + WorldGen::random->next_int(10) + 3,
			y * 16 + WorldGen::random->next_int(10) + 3
		));
	}
}
