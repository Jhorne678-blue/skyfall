#pragma once
#include "core/Item.h"
#include <vector>
#include <memory>

class Inventory {
private:
    std::vector<std::shared_ptr<Item>> items;
    float maxWeight;
    float currentWeight;
    int maxSlots;

public:
    Inventory(int maxSlots = 30, float maxWeight = 100.0f);

    bool addItem(std::shared_ptr<Item> item);
    bool removeItem(const std::string& itemName);
    std::shared_ptr<Item> getItem(const std::string& itemName);

    void displayInventory() const;
    int getItemCount() const { return items.size(); }
    float getCurrentWeight() const { return currentWeight; }
    float getMaxWeight() const { return maxWeight; }
    int getMaxSlots() const { return maxSlots; }

    std::vector<std::shared_ptr<Item>>& getItems() { return items; }
    const std::vector<std::shared_ptr<Item>>& getItems() const { return items; }
};
