#include "entity/player.hpp"
#include "gfx/sprite.hpp"
#include "gfx/spritesheet.hpp"
#include <pspkernel.h>
#include <pspdebug.h>
#include <oslib/oslib.h>

// Callbacks for PSP. Without it, the home buttons doesn't work
PSP_MODULE_INFO("Beetleventure PSP", 0, 1, 0); // Name, Attributes, Major Version, Minor version
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

int main() {
	oslInit(0);
	oslInitGfx(OSL_PF_8888, 1); // "32-bit color mode, providing high precision and smooth gradients"
	oslInitAudio();
	oslSetQuitOnLoadFailure(1); // "display a message indicating the name of the missing file and then quit immediately"

	oslSetBilinearFilter(0); // Disable bilinear filter

	Sprite::sheet = new SpriteSheet("assets/sprites/spritesheet.png", 8);
	Player player = Player();

	while(!osl_quit) {
		oslReadKeys();
		oslStartDrawing();
		oslClearScreen(RGBA(0, 0, 0, 255));

		player.update();
		player.draw();

		oslEndDrawing();
		oslSwapBuffers();
		oslEndFrame();
		oslSyncFrame(); // Wait vsync. Keeps 60fps
	}

	delete Sprite::sheet;
	oslEndGfx();
	oslQuit();
}
