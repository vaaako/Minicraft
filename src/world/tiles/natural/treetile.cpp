#include "world/tiles/natural/treetile.hpp"
#include "entity/itementity.hpp"
#include "item/resourceitem.hpp"
#include "world/tiles/natural/grasstile.hpp"
#include "world/tiles/tile.hpp"

// https://github.com/konchunas/minicraft-psp/blob/master/level/tile/TreeTile.cpp

void TreeTile::render(Renderer& renderer, const World& world, const s32 x, const s32 y) noexcept {
	const Palette col_pal = Palette {
		RGBA( 11,  42,  11, 255), // idx 0: 10
		RGBA( 35, 127,  35, 255), // idx 1: 30
		RGBA( 98, 221,  98, 255), // idx 2: 151
		RGBA(  0,   0,   0,   0)  // idx 3: -1 (render grass below)
	};

	const Palette bark_col1 = Palette {
		RGBA( 11,  42,  11, 255), // idx 0: 10
		RGBA( 35, 127,  35, 255), // idx 1: 30
		RGBA(182, 151,  60, 255), // idx 2: 430
		RGBA(  0,   0,   0,   0)  // idx 3: -1 (render grass below)
	};

	const Palette bark_col2 = Palette {
		RGBA( 11,  42,  11, 255), // idx 0: 10
		RGBA( 35, 127,  35, 255), // idx 1: 30
		RGBA(133, 103,  42, 255), // idx 2: 320
		RGBA(  0,   0,   0,   0)  // idx 3: -1 (render grass below)
	};

	// check cardinal neighbors
	const bool u  = world.map.get_tile(x,     y - 1) == Tile::TILE_TREE; // up
	const bool d  = world.map.get_tile(x,     y + 1) == Tile::TILE_TREE; // down
	const bool l  = world.map.get_tile(x - 1, y    ) == Tile::TILE_TREE; // left
	const bool r  = world.map.get_tile(x + 1, y    ) == Tile::TILE_TREE; // right

	// check diagonal neighbors
	const bool ul = world.map.get_tile(x - 1, y - 1) == Tile::TILE_TREE; // up-left
	const bool ur = world.map.get_tile(x + 1, y - 1) == Tile::TILE_TREE; // up-right
	const bool dl = world.map.get_tile(x - 1, y + 1) == Tile::TILE_TREE; // down-left
	const bool dr = world.map.get_tile(x + 1, y + 1) == Tile::TILE_TREE; // down-right

	// render grass underneath first
	GrassTile::render(renderer, world, x, y);

	Sprite s;
	s.w = 1;
	s.h = 1;

	// top-left
	if(u && ul && l) {
		s.x = 10;
		s.y = 1;
		s.palette = col_pal;
	} else {
		s.x = 9;
		s.y = 0;
		s.palette = col_pal;
	}
	renderer.draw(s, x * 16, y * 16);

	// top-right
	if(u && ur && r) {
		s.x = 10;
		s.y = 2;
		s.palette = bark_col2;
	} else {
		s.x = 10;
		s.y = 0;
		s.palette = bark_col1;
	}
	renderer.draw(s, x * 16 + 8, y * 16);

	// bottom-left
	if(d && dl && l) {
		s.x = 10;
		s.y = 2;
		s.palette = bark_col2;
	} else {
		s.x = 9;
		s.y = 1;
		s.palette = bark_col1;
	}
	renderer.draw(s, x * 16, y * 16 + 8);

	// bottom-right
	if(d && dr && r) {
		s.x = 10;
		s.y = 1;
		s.palette = col_pal;
	} else {
		s.x = 10;
		s.y = 3;
		s.palette = bark_col2;
	}
	renderer.draw(s, x * 16 + 8, y * 16 + 8);
}


void TreeTile::hurt(World& world, const s32 x, const s32 y, const u8 dmg) {
	u8& data  = world.map.data[x + y * world.map.w];
	u8& tile  = world.map.tiles[x + y * world.map.w];

	// chance to drop apple even without destroying the tree
	if(WorldGen::random->next_int(10) == 0) {
		world.add(new ItemEntity(
			new ResourceItem(Resource::apple),
			x * 16 + WorldGen::random->next_int(10) + 3,
			y * 16 + WorldGen::random->next_int(10) + 3
		));
	}

	// Accumulate damage in data array
	const u8 damage = data + dmg;

	// Store accumulated damage
	if(damage < 20) {
		data = damage;
		return;
	}

	// Destroy tree, replace with grass
	tile = Tile::TILE_GRASS;
	data = 0; // reset

	// Droop wood
	const u32 wood_count = WorldGen::random->next_int(2) + 1;
	for(u32 i = 0; i < wood_count; i++) {
		world.add(new ItemEntity(
			new ResourceItem(Resource::wood),
			x * 16 + WorldGen::random->next_int(10) + 3,
			y * 16 + WorldGen::random->next_int(10) + 3
		));
	}

	// Chance to drop acorns
	const u32 acorn_count = WorldGen::random->next_int(WorldGen::random->next_int(4) + 1);
	for(u32 i = 0; i < acorn_count; i++) {
		world.add(new ItemEntity(
			new ResourceItem(Resource::acorn),
			x * 16 + WorldGen::random->next_int(10) + 3,
			y * 16 + WorldGen::random->next_int(10) + 3
		));
	}
}
