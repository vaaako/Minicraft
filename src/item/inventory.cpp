#include "item/inventory.hpp"

Inventory::~Inventory() noexcept {
	for(Item* item : this->items) delete item;
}

void Inventory::add(Item* item) noexcept {
	this->add(item, this->items.size());
}

void Inventory::add(Item* item, const u32 index) noexcept {
	// Try to stack with existing resource item
	ResourceItem* to_take = dynamic_cast<ResourceItem*>(item); // Item got 
	if(to_take != nullptr) {
		// If item on inventory
		ResourceItem* has = this->find_resource(to_take->resource);
		if(has != nullptr) {
			has->count += to_take->count;
			delete item; // merged, discard the new one
			return;
		}
	}

	if(index == 0) {
		this->items.push_front(item);
	} else {
		this->items.insert(this->items.begin() + index, item);
	}

}

Item* Inventory::remove(const u32 index) noexcept {
	Item* item = this->items[index];
	this->items.erase(this->items.begin() + index);
	return item;
}

ResourceItem* Inventory::find_resource(Resource* resource) noexcept {
	for(Item* item : items) {
		ResourceItem* has = dynamic_cast<ResourceItem*>(item);
		if(has != nullptr && has->resource == resource) return has;
	}
	return nullptr;
}
