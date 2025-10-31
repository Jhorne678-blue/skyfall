#include "core/Character.h"
#include <iostream>
#include <algorithm>

Character::Character(const std::string& name, int level)
    : name(name), level(level), maxHealth(100), currentHealth(100),
      maxMana(100), currentMana(100), armor(0), damage(10),
      position(0, 0, 0), movementSpeed(5.0f),
      state(CharacterState::IDLE), isAlive(true) {
    inventory = std::make_unique<Inventory>();
}

void Character::takeDamage(int damage) {
    if (!isAlive) return;

    // Calculate damage reduction from armor
    float damageReduction = armor / (armor + 100.0f);
    int actualDamage = static_cast<int>(damage * (1.0f - damageReduction));

    currentHealth -= actualDamage;
    std::cout << name << " takes " << actualDamage << " damage! ("
              << currentHealth << "/" << maxHealth << " HP)\n";

    if (currentHealth <= 0) {
        currentHealth = 0;
        isAlive = false;
        state = CharacterState::DEAD;
        std::cout << name << " has been defeated!\n";
    }
}

void Character::heal(int amount) {
    if (!isAlive) return;

    currentHealth = std::min(currentHealth + amount, maxHealth);
    std::cout << name << " healed for " << amount << " HP! ("
              << currentHealth << "/" << maxHealth << ")\n";
}

void Character::attack(Character* target) {
    if (!isAlive || !target || !target->getIsAlive()) return;

    std::cout << name << " attacks " << target->getName() << " for "
              << damage << " damage!\n";
    target->takeDamage(damage);
}

void Character::moveTo(const Vector3& newPosition) {
    if (!isAlive) return;

    position = newPosition;
    state = CharacterState::MOVING;
}

float Character::getDistanceTo(const Character* other) const {
    if (!other) return 0.0f;
    return position.distance(other->getPosition());
}

void Character::restoreMana(int amount) {
    if (!isAlive) return;

    currentMana = std::min(currentMana + amount, maxMana);
    std::cout << name << " restored " << amount << " mana! ("
              << currentMana << "/" << maxMana << ")\n";
}

bool Character::useMana(int amount) {
    if (currentMana >= amount) {
        currentMana -= amount;
        return true;
    }
    std::cout << name << " doesn't have enough mana!\n";
    return false;
}

void Character::displayStats() const {
    std::cout << "\n=== " << name << " (" << getClassName() << ") ===\n";
    std::cout << "Level: " << level << "\n";
    std::cout << "Health: " << currentHealth << "/" << maxHealth << "\n";
    std::cout << "Mana: " << currentMana << "/" << maxMana << "\n";
    std::cout << "Armor: " << armor << "\n";
    std::cout << "Damage: " << damage << "\n";
    std::cout << "Position: (" << position.x << ", " << position.y
              << ", " << position.z << ")\n";
    std::cout << "Status: " << (isAlive ? "Alive" : "Dead") << "\n";
    std::cout << "========================\n\n";
}
