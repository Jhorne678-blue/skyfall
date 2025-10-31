#include "systems/LootSystem.h"
#include <iostream>
#include <random>

LootSystem::LootSystem() {
    initializeLootPool();
}

void LootSystem::initializeLootPool() {
    // Add some default loot items
    lootPool.push_back(std::make_shared<Weapon>("Iron Sword", ItemRarity::COMMON, 50, 25, 2.0f, "Physical"));
    lootPool.push_back(std::make_shared<Weapon>("Fire Staff", ItemRarity::RARE, 200, 45, 15.0f, "Fire"));
    lootPool.push_back(std::make_shared<Weapon>("Legendary Blade", ItemRarity::LEGENDARY, 1000, 100, 3.0f, "Holy"));

    lootPool.push_back(std::make_shared<Consumable>("Health Potion", ItemRarity::COMMON, 20, 50, 0, 0));
    lootPool.push_back(std::make_shared<Consumable>("Mana Potion", ItemRarity::COMMON, 20, 0, 50, 0));
    lootPool.push_back(std::make_shared<Consumable>("Elixir of Strength", ItemRarity::RARE, 100, 0, 0, 30));

    lootPool.push_back(std::make_shared<Artifact>("Ring of Power", ItemRarity::EPIC, 500, "+25% damage", 75));
    lootPool.push_back(std::make_shared<Artifact>("Crown of the Ancients", ItemRarity::MYTHIC, 5000, "+50% all stats", 100));
}

ItemRarity LootSystem::rollRarity() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 100.0);

    float roll = dis(gen);

    // Rarity chances
    if (roll < 50.0f) return ItemRarity::COMMON;        // 50%
    if (roll < 75.0f) return ItemRarity::UNCOMMON;      // 25%
    if (roll < 90.0f) return ItemRarity::RARE;          // 15%
    if (roll < 97.0f) return ItemRarity::EPIC;          // 7%
    if (roll < 99.5f) return ItemRarity::LEGENDARY;     // 2.5%
    return ItemRarity::MYTHIC;                          // 0.5%
}

float LootSystem::getRarityChance(ItemRarity rarity) {
    switch(rarity) {
        case ItemRarity::COMMON: return 50.0f;
        case ItemRarity::UNCOMMON: return 25.0f;
        case ItemRarity::RARE: return 15.0f;
        case ItemRarity::EPIC: return 7.0f;
        case ItemRarity::LEGENDARY: return 2.5f;
        case ItemRarity::MYTHIC: return 0.5f;
        default: return 0.0f;
    }
}

std::shared_ptr<Item> LootSystem::generateRandomLoot(ItemRarity minRarity) {
    ItemRarity rarity = rollRarity();

    // Ensure minimum rarity
    while (static_cast<int>(rarity) < static_cast<int>(minRarity)) {
        rarity = rollRarity();
    }

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> typeDis(0, 2);

    int itemType = typeDis(gen);

    switch(itemType) {
        case 0: return generateWeapon(rarity);
        case 1: return generateConsumable(rarity);
        case 2: return generateArtifact(rarity);
        default: return generateWeapon(rarity);
    }
}

std::vector<std::shared_ptr<Item>> LootSystem::generateLootDrop(int count, ItemRarity minRarity) {
    std::vector<std::shared_ptr<Item>> loot;

    std::cout << "\n=== LOOT DROP ===\n";
    for (int i = 0; i < count; i++) {
        auto item = generateRandomLoot(minRarity);
        loot.push_back(item);
        std::cout << "- " << item->getName() << " [" << item->getRarityString()
                  << "] (Value: " << item->getValue() << " gold)\n";
    }
    std::cout << "=================\n\n";

    return loot;
}

std::shared_ptr<Item> LootSystem::generateWeapon(ItemRarity rarity) {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::vector<std::string> names = {"Sword", "Axe", "Bow", "Staff", "Dagger", "Hammer"};
    std::vector<std::string> prefixes = {"Iron", "Steel", "Mythril", "Dragon", "Celestial", "Void"};
    std::vector<std::string> damageTypes = {"Physical", "Fire", "Ice", "Lightning", "Holy", "Shadow"};

    std::uniform_int_distribution<> nameDis(0, names.size() - 1);
    std::uniform_int_distribution<> prefixDis(0, prefixes.size() - 1);
    std::uniform_int_distribution<> damageDis(0, damageTypes.size() - 1);

    std::string name = prefixes[prefixDis(gen)] + " " + names[nameDis(gen)];
    int baseValue = 50 * (static_cast<int>(rarity) + 1);
    int baseDamage = 20 + (static_cast<int>(rarity) * 15);

    std::uniform_int_distribution<> valueDis(baseValue - 20, baseValue + 50);
    std::uniform_int_distribution<> damageDis2(baseDamage - 5, baseDamage + 10);

    return std::make_shared<Weapon>(name, rarity, valueDis(gen),
                                   damageDis2(gen), 5.0f + static_cast<float>(rarity) * 2.0f,
                                   damageTypes[damageDis(gen)]);
}

std::shared_ptr<Item> LootSystem::generateConsumable(ItemRarity rarity) {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::vector<std::string> types = {"Potion", "Elixir", "Tonic", "Brew"};
    std::vector<std::string> effects = {"Health", "Mana", "Strength", "Speed", "Resistance"};

    std::uniform_int_distribution<> typeDis(0, types.size() - 1);
    std::uniform_int_distribution<> effectDis(0, effects.size() - 1);

    std::string name = effects[effectDis(gen)] + " " + types[typeDis(gen)];
    int baseValue = 20 * (static_cast<int>(rarity) + 1);
    int healthRestore = 25 + (static_cast<int>(rarity) * 25);
    int manaRestore = 25 + (static_cast<int>(rarity) * 25);

    return std::make_shared<Consumable>(name, rarity, baseValue,
                                       healthRestore, manaRestore, 0);
}

std::shared_ptr<Item> LootSystem::generateArtifact(ItemRarity rarity) {
    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::vector<std::string> artifacts = {"Ring", "Amulet", "Crown", "Orb", "Tome", "Relic"};
    std::vector<std::string> effects = {"+Damage", "+Health", "+Mana Regen", "+Critical", "+Speed"};

    std::uniform_int_distribution<> artifactDis(0, artifacts.size() - 1);
    std::uniform_int_distribution<> effectDis(0, effects.size() - 1);

    std::string name = "Ancient " + artifacts[artifactDis(gen)];
    int baseValue = 100 * (static_cast<int>(rarity) + 1);
    int powerLevel = 25 + (static_cast<int>(rarity) * 15);

    return std::make_shared<Artifact>(name, rarity, baseValue,
                                     effects[effectDis(gen)], powerLevel);
}
