#pragma once

#include "item/item.hpp"
#include <deque>

// Holds a list of items the player is carrying
class Inventory {
	public:
		std::deque<Item*> items;

		Inventory() noexcept = default;
		~Inventory() noexcept;

		// adds item to the end of the inentory
		void add(Item* item) noexcept;
		// adds item at a specific position
		void add(Item* item, const u32 index) noexcept;
		// removes and returns item at index
		Item* remove(const u32 index) noexcept;
	private:
};
