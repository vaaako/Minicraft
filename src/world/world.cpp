#include "world/world.hpp"

World::World() noexcept : worldgen(128, 128) {
	this->map = this->worldgen.create_and_validate_top_map();
}

