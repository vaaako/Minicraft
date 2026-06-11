#include <pspkernel.h>
#include <pspdebug.h>
#include <oslib/oslib.h>

#define PSP_BUF_WIDTH  512 // Near power of two to 480
#define PSP_SRC_WIDTH  480
#define PSP_SRC_HEIGHT 272

// Callbacks for PSP. Without it, the home buttons doesn't work
PSP_MODULE_INFO("Minicraft PSP", 0, 1, 0); // Name, Attributes, Major Version, Minor version
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

int main() {
	pspDebugScreenInit();

	oslInit(0);
	oslInitGfx(OSL_PF_8888, 1); // "32-bit color mode, providing high precision and smooth gradients"

	while(!osl_quit) {
		oslStartDrawing();
		oslCls();

		pspDebugScreenSetXY(0, 0);
		pspDebugScreenPrintf("Hello PSP!\n");

		oslEndDrawing();
		oslEndFrame();
		oslSyncFrame();
	}

	oslEndGfx();
	oslQuit();
}
