#include "entity/player.hpp"
#include "gfx/renderer.hpp"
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

	Player player = Player();
	Renderer renderer = Renderer("assets/sprites/spritesheet.png");

	while(!osl_quit) {
		oslReadKeys();
	
		renderer.clear(RGBA(255, 0, 0, 255));
		renderer.begin_draw();

		player.update();
		player.draw(renderer);

		renderer.flush();

		oslEndFrame();
		oslSyncFrame(); // Wait vsync. Keeps 60fps
	}

	oslEndGfx();
	oslQuit();
}
