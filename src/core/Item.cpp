#include "core/Item.h"
#include <iostream>

// Base Item
Item::Item(const std::string& name, ItemRarity rarity, ItemType type,
           int value, float weight)
    : name(name), rarity(rarity), type(type), value(value), weight(weight) {}

std::string Item::getRarityString() const {
    switch(rarity) {
        case ItemRarity::COMMON: return "Common";
        case ItemRarity::UNCOMMON: return "Uncommon";
        case ItemRarity::RARE: return "Rare";
        case ItemRarity::EPIC: return "Epic";
        case ItemRarity::LEGENDARY: return "Legendary";
        case ItemRarity::MYTHIC: return "Mythic";
        default: return "Unknown";
    }
}

// Weapon
Weapon::Weapon(const std::string& name, ItemRarity rarity, int value,
               int damage, float range, const std::string& damageType)
    : Item(name, rarity, ItemType::WEAPON, value, 2.0f),
      damage(damage), range(range), damageType(damageType) {}

void Weapon::use() {
    std::cout << "Equipped weapon: " << name << " (Damage: " << damage
              << " " << damageType << ", Range: " << range << "m)\n";
}

// Consumable
Consumable::Consumable(const std::string& name, ItemRarity rarity, int value,
                       int healthRestore, int manaRestore, int duration)
    : Item(name, rarity, ItemType::CONSUMABLE, value, 0.5f),
      healthRestore(healthRestore), manaRestore(manaRestore), duration(duration) {}

void Consumable::use() {
    std::cout << "Used " << name << ": ";
    if (healthRestore > 0) std::cout << "+" << healthRestore << " HP ";
    if (manaRestore > 0) std::cout << "+" << manaRestore << " Mana ";
    if (duration > 0) std::cout << "for " << duration << "s";
    std::cout << "\n";
}

// Artifact
Artifact::Artifact(const std::string& name, ItemRarity rarity, int value,
                   const std::string& effect, int powerLevel)
    : Item(name, rarity, ItemType::ARTIFACT, value, 1.0f),
      specialEffect(effect), powerLevel(powerLevel) {}

void Artifact::use() {
    std::cout << "Activated artifact: " << name << " - " << specialEffect
              << " (Power: " << powerLevel << ")\n";
}
