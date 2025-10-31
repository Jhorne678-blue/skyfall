#include "core/Inventory.h"
#include <iostream>
#include <algorithm>

Inventory::Inventory(int maxSlots, float maxWeight)
    : maxWeight(maxWeight), currentWeight(0.0f), maxSlots(maxSlots) {}

bool Inventory::addItem(std::shared_ptr<Item> item) {
    if (items.size() >= static_cast<size_t>(maxSlots)) {
        std::cout << "Inventory full! Cannot add " << item->getName() << "\n";
        return false;
    }

    if (currentWeight + item->getWeight() > maxWeight) {
        std::cout << "Too heavy! Cannot add " << item->getName() << "\n";
        return false;
    }

    items.push_back(item);
    currentWeight += item->getWeight();
    std::cout << "Added " << item->getName() << " to inventory\n";
    return true;
}

bool Inventory::removeItem(const std::string& itemName) {
    auto it = std::find_if(items.begin(), items.end(),
        [&itemName](const std::shared_ptr<Item>& item) {
            return item->getName() == itemName;
        });

    if (it != items.end()) {
        currentWeight -= (*it)->getWeight();
        items.erase(it);
        std::cout << "Removed " << itemName << " from inventory\n";
        return true;
    }

    std::cout << "Item " << itemName << " not found in inventory\n";
    return false;
}

std::shared_ptr<Item> Inventory::getItem(const std::string& itemName) {
    auto it = std::find_if(items.begin(), items.end(),
        [&itemName](const std::shared_ptr<Item>& item) {
            return item->getName() == itemName;
        });

    if (it != items.end()) {
        return *it;
    }

    return nullptr;
}

void Inventory::displayInventory() const {
    std::cout << "\n=== INVENTORY ===\n";
    std::cout << "Slots: " << items.size() << "/" << maxSlots << "\n";
    std::cout << "Weight: " << currentWeight << "/" << maxWeight << " kg\n";
    std::cout << "-----------------\n";

    for (const auto& item : items) {
        std::cout << "- " << item->getName()
                  << " [" << item->getRarityString() << "] "
                  << "(" << item->getWeight() << " kg, "
                  << item->getValue() << " gold)\n";
    }
    std::cout << "=================\n\n";
}
