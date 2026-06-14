#include "dimensions.hpp"
#include "entity/player.hpp"
#include "gfx/renderer.hpp"
#include "world/mapdata.hpp"
#include "world/noisegen.hpp"
#include "world/tiles/natural/flowertile.hpp"
#include "world/tiles/natural/stairstile.hpp"
#include "world/tiles/tile.hpp"
#include "world/tiles/natural/cactustile.hpp"
#include "world/tiles/natural/grasstile.hpp"
#include "world/tiles/natural/rocktile.hpp"
#include "world/tiles/natural/sandtile.hpp"
#include "world/tiles/natural/treetile.hpp"
#include "world/tiles/natural/watertile.hpp"
#include "world/world.hpp"
#include <pspkernel.h>
#include <pspdebug.h>
#include <oslib/oslib.h>

// Callbacks for PSP. Without it, the home buttons doesn't work
PSP_MODULE_INFO("Beetleventure PSP", 0, 1, 0); // Name, Attributes, Major Version, Minor version
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

int main() {
	oslInit(0);
	// "32-bit color mode, providing high precision and smooth gradients"
	oslInitGfx(OSL_PF_8888, 1);
	oslInitAudio();
	// Display an error message and quit if a file was not found
	oslSetQuitOnLoadFailure(1);
	// Disable bilinear filter
	oslSetBilinearFilter(0);

	// Initialize after osl
	NoiseGen::random = new Random();

	Player player = Player();
	Renderer renderer = Renderer("assets/sprites/spritesheet.png");

	World world = World();

	while(!osl_quit) {
		oslReadKeys();
	
		renderer.clear();
		renderer.begin_draw();

		// Descolate world to keep player at the center
		const s32 cam_x = player.x - Dimensions::PSP_WIDTH4;
		const s32 cam_y = player.y - Dimensions::PSP_HEIGHT4;

		// Tells first visible tiles.
		// Camera position is in pixels (e.g., 784)
		// Dividng by 16 converts pixels to tile index (e.g., 784 / 16 = 49)
		// This tells which tile to start rendering from,
		// so don't render tiles that are off-screen o the left/top
		//
		// Without it, the loop would start on (0, 0),
		// which may be outside the screen
		const s32 start_x = cam_x >> 4; // same as 'x / 16'
		const s32 start_y = cam_y >> 4;

		renderer.set_offset(cam_x, cam_y);
		// '/ 16': Calc how many sprites inside the screen
		// +1 to make partial tiles also visible
		// (+2 because 136 / 16 = 8.5)
		for(s32 y = 0; y < (Dimensions::PSP_HEIGHT2 / 16) + 2; y++) {
			for(s32 x = 0; x < (Dimensions::PSP_WIDTH2  / 16) + 1; x++) {
				const s32 tile_x = start_x + x;
				const s32 tile_y = start_y + y;

				// NOTE: switch-case because is faster than vtable lookup
				switch (world.map.get_tile(tile_x, tile_y)) {
					case Tile::TILE_GRASS:
						GrassTile::render(renderer, world, tile_x, tile_y);
						break;
					case Tile::TILE_WATER:
						WaterTile::render(renderer, world, tile_x, tile_y);
						break;
					case Tile::TILE_ROCK:
						RockTile::render(renderer, world, tile_x, tile_y);
						break;
					case Tile::TILE_SAND:
						SandTile::render(renderer, world, tile_x, tile_y);
						break;
					case Tile::TILE_TREE:
						TreeTile::render(renderer, world, tile_x, tile_y);
						break;
					case Tile::TILE_CACTUS:
						CactusTile::render(renderer, world, tile_x, tile_y);
						break;
					case Tile::TILE_FLOWER:
						FlowerTile::render(renderer, world, tile_x, tile_y);
						break;
					case Tile::TILE_STAIR_DOWN:
						StairsTile::render(renderer, world, tile_x, tile_y);
						break;
				}
			}
		}
		renderer.set_offset(0, 0);
		player.update(world);
		player.draw(renderer);
	

		renderer.flush();

		oslEndFrame();
		oslSyncFrame(); // Wait vsync. Keeps 60fps
	}

	oslEndGfx();
	oslQuit();

	delete NoiseGen::random;
}
