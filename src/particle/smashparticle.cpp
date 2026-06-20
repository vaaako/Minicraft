#include "particle/smashparticle.hpp"

SmashParticle::SmashParticle(const s32 x, const s32 y) noexcept {
	this->x = x;
	this->y = y;
}

void SmashParticle::update(World& world) noexcept {
	this->time++;
	if(this->time > 10) this->removed = true;
}

void SmashParticle::draw(Renderer& renderer) noexcept {
	static const Palette col = Palette {
		RGBA(  0,   0,   0,   0), // idx 0: -1 transparent
		RGBA(255, 255, 255, 255), // idx 1: 555
		RGBA(255, 255, 255, 255), // idx 2: 555
		RGBA(255, 255, 255, 255)  // idx 3: 555
	};

	Sprite s;
	s.x = 5; s.y = 12;
	s.w = 1; s.h = 1;
	s.scale = 1;
	s.palette = col;

	// 4 quadrants forming a star burst, mirrored differently each
	s.flip_x = true;  s.flip_y = true;
	renderer.draw(s, x - 8, y - 8);

	s.flip_x = false; s.flip_y = true;
	renderer.draw(s, x - 0, y - 8);

	s.flip_x = true;  s.flip_y = false;
	renderer.draw(s, x - 8, y - 0);

	s.flip_x = false; s.flip_y = false;
	renderer.draw(s, x - 0, y - 0);
}
