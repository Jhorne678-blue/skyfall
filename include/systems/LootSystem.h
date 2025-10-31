#pragma once
#include "core/Item.h"
#include "core/Inventory.h"
#include <memory>
#include <vector>

class LootSystem {
private:
    std::vector<std::shared_ptr<Item>> lootPool;

public:
    LootSystem();

    // Loot generation
    std::shared_ptr<Item> generateRandomLoot(ItemRarity minRarity = ItemRarity::COMMON);
    std::vector<std::shared_ptr<Item>> generateLootDrop(int count, ItemRarity minRarity = ItemRarity::COMMON);

    // Loot tables
    void initializeLootPool();
    std::shared_ptr<Item> generateWeapon(ItemRarity rarity);
    std::shared_ptr<Item> generateConsumable(ItemRarity rarity);
    std::shared_ptr<Item> generateArtifact(ItemRarity rarity);

    // Rarity system
    ItemRarity rollRarity();
    float getRarityChance(ItemRarity rarity);
};
