#pragma once
#include <string>

enum class ItemRarity {
    COMMON,
    UNCOMMON,
    RARE,
    EPIC,
    LEGENDARY,
    MYTHIC
};

enum class ItemType {
    WEAPON,
    ARMOR,
    CONSUMABLE,
    RESOURCE,
    QUEST_ITEM,
    ARTIFACT
};

class Item {
protected:
    std::string name;
    std::string description;
    ItemRarity rarity;
    ItemType type;
    int value;
    float weight;

public:
    Item(const std::string& name, ItemRarity rarity, ItemType type,
         int value, float weight = 1.0f);
    virtual ~Item() = default;

    // Getters
    std::string getName() const { return name; }
    std::string getDescription() const { return description; }
    ItemRarity getRarity() const { return rarity; }
    ItemType getType() const { return type; }
    int getValue() const { return value; }
    float getWeight() const { return weight; }

    // Setters
    void setDescription(const std::string& desc) { description = desc; }

    virtual void use() = 0;
    std::string getRarityString() const;
};

// Specific item types
class Weapon : public Item {
private:
    int damage;
    float range;
    std::string damageType; // Physical, Magical, Fire, Ice, etc.

public:
    Weapon(const std::string& name, ItemRarity rarity, int value,
           int damage, float range, const std::string& damageType);

    void use() override;
    int getDamage() const { return damage; }
    float getRange() const { return range; }
    std::string getDamageType() const { return damageType; }
};

class Consumable : public Item {
private:
    int healthRestore;
    int manaRestore;
    int duration; // in seconds

public:
    Consumable(const std::string& name, ItemRarity rarity, int value,
               int healthRestore, int manaRestore, int duration = 0);

    void use() override;
    int getHealthRestore() const { return healthRestore; }
    int getManaRestore() const { return manaRestore; }
};

class Artifact : public Item {
private:
    std::string specialEffect;
    int powerLevel;

public:
    Artifact(const std::string& name, ItemRarity rarity, int value,
             const std::string& effect, int powerLevel);

    void use() override;
    std::string getSpecialEffect() const { return specialEffect; }
    int getPowerLevel() const { return powerLevel; }
};
