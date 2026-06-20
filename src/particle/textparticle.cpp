#include "particle/textparticle.hpp"
#include "gfx/font.hpp"
#include "world/worldgen.hpp"

TextParticle::TextParticle(const std::string& msg, const u32 x, const u32 y, const Palette& col) noexcept
	: msg(msg), col(col) {

	this->x = x;
	this->y = y;
	this->xx = (float)x;
	this->yy = (float)y;
	this->zz = 2.0f;
	this->xa = WorldGen::random->next_gaussian() * 0.3f;
	this->ya = WorldGen::random->next_gaussian() * 0.2f;
	this->za = WorldGen::random->next_float() * 0.7f + 2.0f;
}

TextParticle::TextParticle(const s32 num, const u32 x, const u32 y, const Palette& col) noexcept
	: TextParticle(std::to_string(num), x, y, col) {}

void TextParticle::update(World& world) noexcept {
	this->time++;
	if(this->time > 60) {
		this->removed = true;
		return;
	}

	this->xx += this->xa;
	this->yy += this->ya;
	this->zz += this->za;

	if(this->zz < 0) {
		this->zz = 0;
		this->za *= -0.5f;
		this->xa *= 0.6f;
		this->ya *= 0.6f;
	}
	this->za -= 0.15f;

	this->x = (u32)this->xx;
	this->y = (u32)this->yy;
}

void TextParticle::draw(Renderer& renderer) noexcept {
	static const Palette shadow_pal = Palette {
		RGBA(0, 0, 0, 0),
		RGBA(0, 0, 0, 255),
		RGBA(0, 0, 0, 255),
		RGBA(0, 0, 0, 255),
	};

	const s32 tx = (s32)this->x - (s32)this->msg.length() * 4;
	const s32 ty = (s32)this->y - (s32)this->zz;

	// shadow offset by 1px
	Font::draw(renderer, this->msg, tx + 1, ty + 1, shadow_pal);
	Font::draw(renderer, this->msg, tx, ty, this->col);
}
