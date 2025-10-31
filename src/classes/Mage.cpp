#include "classes/Mage.h"
#include <iostream>

Mage::Mage(const std::string& name, int level)
    : Character(name, level), spellPower(50), castRange(25.0f) {
    // Mage stats - high mana, low health
    maxHealth = 80 + (level * 10);
    currentHealth = maxHealth;
    maxMana = 150 + (level * 20);
    currentMana = maxMana;
    armor = 10;
    damage = 15 + (level * 3);
    movementSpeed = 5.0f;
}

void Mage::useAbility1() {
    // Fireball - ranged burst damage
    int manaCost = 30;
    if (!useMana(manaCost)) return;

    int fireballDamage = spellPower + (damage * 2);
    std::cout << name << " casts FIREBALL! Dealing " << fireballDamage
              << " fire damage!\n";
    std::cout << "  [Ability 1: Fireball - High damage single target spell]\n";
}

void Mage::useAbility2() {
    // Frost Nova - AoE freeze
    int manaCost = 40;
    if (!useMana(manaCost)) return;

    std::cout << name << " casts FROST NOVA! Enemies frozen in 10m radius!\n";
    std::cout << "  [Ability 2: Frost Nova - AoE crowd control, slows enemies]\n";
}

void Mage::useUltimate() {
    // Meteor Storm - massive AoE damage
    int manaCost = 100;
    if (!useMana(manaCost)) return;

    int meteorDamage = spellPower * 4 + damage * 3;
    std::cout << "\n*** " << name << " unleashes METEOR STORM! ***\n";
    std::cout << "Meteors rain from the sky dealing " << meteorDamage
              << " damage in a huge area!\n";
    std::cout << "The battlefield is engulfed in flames!\n\n";
}

void Mage::teleport(const Vector3& destination) {
    int manaCost = 20;
    if (!useMana(manaCost)) return;

    std::cout << name << " teleports to (" << destination.x << ", "
              << destination.y << ", " << destination.z << ")!\n";
    position = destination;
}

void Mage::manaShield() {
    int manaCost = 50;
    if (!useMana(manaCost)) return;

    std::cout << name << " activates MANA SHIELD! Absorbing incoming damage!\n";
    armor += 30;
}
