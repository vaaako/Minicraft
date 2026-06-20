#pragma once

#include "item/item.hpp"
#include "item/inventory.hpp"
#include "mob.hpp"

class Player : public Mob {
	public:
		Item* active_item = nullptr;
		Inventory inventory;

	public:
		Player() noexcept;

		void update(World& world) noexcept override;
		void draw(Renderer& renderer) noexcept override;

	private:
		void attack(World& world) noexcept;
		// Returns true and subtracts cost if player has enough stamina.
		// Returns false if not enough stamina
		bool pay_stamina(const u8 cost) noexcept;

	private:
		// Attack cooldown.
		// Can only attack when zero
		// Increases with tools
		u8 attack_time = 0;
		// Attack radius (in pixels)
		static constexpr u8 attack_rad = 12;

		// Each 10, increments stamina by 1
		u8 stamina_recharge = 0;
		// How much frames to start recharge stamina
		u8 stamina_recharge_delay = 0;

		u8 max_stamina = 10;
		u8 stamina = this->max_stamina;

		const Palette heart_full = Palette {
			RGBA(  0,   0,   0,   0), // idx 0: -1
			RGBA( 73,  12,  12, 255), // idx 1: 200
			RGBA(183,  30,  30, 255), // idx 2: 500
			RGBA(226, 165, 165, 255), // idx 3: 533
		};

		const Palette heart_empty = Palette {
			RGBA(  0,   0,   0,   0), // idx 0: -1
			RGBA( 36,   6,   6, 255), // idx 1: 100
			RGBA(  0,   0,   0, 255), // idx 2: 0
			RGBA(  0,   0,   0, 255), // idx 3: 0
		};

		const Palette stamina_full = Palette {
			RGBA(  0,   0,   0,   0), // idx 0: -1
			RGBA( 97,  97,  36, 255), // idx 1: 220
			RGBA(243, 243,  90, 255), // idx 2: 550
			RGBA(250, 250, 189, 255), // idx 3: 553
		};

		const Palette stamina_empty = Palette {
			RGBA(  0,   0,  0,   0), // idx 0: -1
			RGBA( 48,  48,  18, 255), // idx 1: 110
			RGBA(  0,   0,  0, 255), // idx 2: 0
			RGBA(  0,   0,  0, 255), // idx 3: 0
		};

		const Palette stamina_recharge_pal = Palette {
			RGBA(  0,   0,  0,   0), // idx 0: -1
			RGBA(255, 255, 255, 255), // idx 1: 555
			RGBA(  0,   0,  0, 255), // idx 2: 0
			RGBA(  0,   0,  0, 255), // idx 3: 0
		};
};
