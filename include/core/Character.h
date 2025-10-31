#pragma once
#include "core/Vector3.h"
#include "core/Inventory.h"
#include <string>
#include <memory>

enum class CharacterState {
    IDLE,
    MOVING,
    COMBAT,
    EXTRACTING,
    DEAD
};

class Character {
protected:
    std::string name;
    int level;

    // Core stats
    int maxHealth;
    int currentHealth;
    int maxMana;
    int currentMana;
    int armor;
    int damage;

    // Movement
    Vector3 position;
    float movementSpeed;

    // State
    CharacterState state;
    bool isAlive;

    // Inventory
    std::unique_ptr<Inventory> inventory;

public:
    Character(const std::string& name, int level = 1);
    virtual ~Character() = default;

    // Pure virtual functions (must be implemented by derived classes)
    virtual void useAbility1() = 0;
    virtual void useAbility2() = 0;
    virtual void useUltimate() = 0;
    virtual std::string getClassName() const = 0;

    // Combat
    virtual void takeDamage(int damage);
    virtual void heal(int amount);
    virtual void attack(Character* target);

    // Movement
    void moveTo(const Vector3& newPosition);
    float getDistanceTo(const Character* other) const;

    // Mana management
    void restoreMana(int amount);
    bool useMana(int amount);

    // State management
    void setState(CharacterState newState) { state = newState; }
    CharacterState getState() const { return state; }

    // Getters
    std::string getName() const { return name; }
    int getLevel() const { return level; }
    int getCurrentHealth() const { return currentHealth; }
    int getMaxHealth() const { return maxHealth; }
    int getCurrentMana() const { return currentMana; }
    int getMaxMana() const { return maxMana; }
    int getArmor() const { return armor; }
    Vector3 getPosition() const { return position; }
    bool getIsAlive() const { return isAlive; }
    Inventory* getInventory() { return inventory.get(); }

    // Display
    virtual void displayStats() const;
};
