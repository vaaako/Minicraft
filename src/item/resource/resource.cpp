#include "item/resource/resource.hpp"
#include <oslib/oslib.h>

// https://github.com/konchunas/minicraft-psp/blob/master/item/resource/Resource.cpp

Resource* Resource::wood  = nullptr;
Resource* Resource::apple = nullptr;
Resource* Resource::acorn = nullptr;
Resource* Resource::stone = nullptr;
Resource* Resource::coal  = nullptr;

Resource::Resource(const char* name, const u32 sx, const u32 sy, const Palette& pal) noexcept
	: name(name), sx(sx), sy(sy), pal(pal) {}

void Resource::init() noexcept {
	Resource::wood = new Resource("Wood", 1, 4, Palette {
		RGBA(  0,   0,   0,   0), // idx 0: -1
		RGBA( 73,  12,  12, 255), // idx 1: 200
		RGBA(221, 160,  99, 255), // idx 2: 531
		RGBA(182, 151,  60, 255), // idx 3: 430
	});

	Resource::apple = new Resource("Apple", 9, 4, Palette {
		RGBA(  0,   0,   0,   0), // idx 0: -1
		RGBA( 36,   6,   6, 255), // idx 1: 100
		RGBA(109,  18,  18, 255), // idx 2: 300
		RGBA(183,  30,  30, 255), // idx 3: 500
	});

	// TODO: move to "PlantableResource"
	Resource::acorn = new Resource("Acorn", 9, 4, Palette {
		RGBA(  0,   0,   0,   0), // idx 0: -1
		RGBA( 36,   6,   6, 255), // idx 1: 100
		RGBA(221, 160,  99, 255), // idx 2: 531
		RGBA(133, 103,  42, 255), // idx 3: 320
	});



	Resource::stone = new Resource("Stone", 2, 4, Palette {
		RGBA(  0,   0,   0,   0), // idx 0: -1
		RGBA( 50,  50,  50, 255), // idx 1: 111
		RGBA(153, 153, 153, 255), // idx 2: 333
		RGBA(255, 255, 255, 255), // idx 3: 555
	});

	Resource::coal = new Resource("Coal", 10, 4, Palette {
		RGBA(  0,   0,   0,   0), // idx 0: -1
		RGBA(  0,   0,   0, 255), // idx 1: 0
		RGBA( 50,  50,  50, 255), // idx 2: 111
		RGBA( 50,  50,  50, 255), // idx 3: 111
	});
}
