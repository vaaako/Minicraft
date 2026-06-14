#include "item/inventory.hpp"

Inventory::~Inventory() noexcept {
	for(Item* item : this->items) delete item;
}

void Inventory::add(Item* item) noexcept {
	this->items.push_back(item);
}

void Inventory::add(Item* item, const u32 index) noexcept {
	this->items.insert(this->items.begin() + index, item);
}

Item* Inventory::remove(const u32 index) noexcept {
	Item* item = this->items[index];
	this->items.erase(this->items.begin() + index);
	return item;
}
