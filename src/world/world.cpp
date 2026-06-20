#include "world/world.hpp"
#include "item/tooltype.hpp"
#include "item/toolitem.hpp"
#include "particle/smashparticle.hpp"
#include "particle/textparticle.hpp"
#include "world/tiles/natural/rocktile.hpp"
#include "world/tiles/natural/treetile.hpp"
#include "world/tiles/tile.hpp"
#include "world/worldgen.hpp"

World::World() noexcept : worldgen(128, 128) {
	this->map = this->worldgen.create_and_validate_top_map();

	this->player.inventory.add(new ToolItem(ToolType::axe, 0));
	this->player.inventory.add(new ToolItem(ToolType::pickaxe, 0));
	this->player.inventory.add(new ToolItem(ToolType::sword, 0));
}


void World::add(Entity* entity) noexcept {
	this->entities.push_back(entity);
}

void World::tick() noexcept {
	// Update player
	this->player.update(*this);

	// tick random tiles each frame
	const u32 attempts = map.w * map.h / 50;
	for(u32 i = 0; i < attempts; i++) {
		const s32 xt = WorldGen::random->next_int(map.w);
		const s32 yt = WorldGen::random->next_int(map.h);
		this->tile_tick(xt, yt);
	}

	for(auto it = this->entities.begin(); it != this->entities.end();) {
		Entity* e = *it;
		e->update(*this);
		if(e->removed) {
			delete e;
			it = this->entities.erase(it);
		} else {
			++it;
		}
	}
}

void World::render_sprites(Renderer& renderer) noexcept {
	// Render entities
	for(Entity* e : this->entities) {
		e->draw(renderer);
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
		case Tile::TILE_TREE: return false;
		case Tile::TILE_ROCK: return false;
		case Tile::TILE_CACTUS: return false;
		case Tile::TILE_WATER: return can_swim;
		default: return true;
	}
}

void World::hurt_tile(const s32 x, const s32 y, const ToolItem* tool, const u8 damage) noexcept {
	u8 dmg = damage;
	bool hit = false;
	switch (this->map.get_tile(x, y)) {
		case Tile::TILE_TREE: {
			// Bonus damage with axe
			if(tool != nullptr && tool->type == ToolType::axe) {
				dmg += (tool->level + 1) * 2 + WorldGen::random->next_int(4);
			}
			TreeTile::hurt(*this, x, y, dmg);
			hit = true;
			break;
		}
		case Tile::TILE_ROCK: {
			// Only damage if with pickaxe
			if(tool != nullptr && tool->type == ToolType::pickaxe) {
				RockTile::hurt(*this, x, y,
					WorldGen::random->next_int(10) + tool->level * 5 + 10
				);
				hit = true;
			}
			break;
		}
		default:
			break;
	}

	if(hit) {
		// visual feedback for any successful hit
		static const Palette dmg_text_pal = Palette {
			RGBA(  0,   0,   0,   0), // idx 0: -1
			RGBA(183,  30,  30, 255), // idx 1: 500
			RGBA(183,  30,  30, 255), // idx 2: 500
			RGBA(183,  30,  30, 255), // idx 3: 500
		};
		this->add(new SmashParticle(x * 16 + 8, y * 16 + 8));
		this->add(new TextParticle(dmg, x * 16 + 8, y * 16 + 8, dmg_text_pal));
	}
}
