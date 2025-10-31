#include "classes/Warrior.h"
#include <iostream>

Warrior::Warrior(const std::string& name, int level)
    : Character(name, level), rage(0), maxRage(100), isDefending(false) {
    // Warrior stats - high health and armor
    maxHealth = 150 + (level * 20);
    currentHealth = maxHealth;
    maxMana = 50;  // Warriors use rage more than mana
    currentMana = maxMana;
    armor = 40 + (level * 5);
    damage = 25 + (level * 4);
    movementSpeed = 4.5f;
}

void Warrior::useAbility1() {
    // Charge - dash to enemy and stun
    if (rage < 10) {
        std::cout << name << " needs more rage!\n";
        return;
    }
    rage -= 10;

    std::cout << name << " CHARGES forward! Stunning enemies in path!\n";
    std::cout << "  [Ability 1: Charge - Gap closer, stuns target]\n";
    generateRage(15);
}

void Warrior::useAbility2() {
    // Shield Bash - interrupt and damage
    if (rage < 20) {
        std::cout << name << " needs more rage!\n";
        return;
    }
    rage -= 20;

    int bashDamage = damage + 30;
    std::cout << name << " uses SHIELD BASH! Dealing " << bashDamage
              << " damage and interrupting spells!\n";
    std::cout << "  [Ability 2: Shield Bash - Interrupts casting, high threat]\n";
    generateRage(10);
}

void Warrior::useUltimate() {
    // Berserker Rage - massive damage boost
    if (rage < 50) {
        std::cout << name << " needs more rage!\n";
        return;
    }
    rage -= 50;

    std::cout << "\n*** " << name << " enters BERSERKER RAGE! ***\n";
    std::cout << "Damage increased by 150%! Attack speed doubled!\n";
    std::cout << "Nothing can stop the fury of a berserker warrior!\n\n";

    damage = static_cast<int>(damage * 2.5f);
}

void Warrior::defend() {
    isDefending = true;
    int originalArmor = armor;
    armor += 50;

    std::cout << name << " raises shield! Armor increased from "
              << originalArmor << " to " << armor << "!\n";
}

void Warrior::whirlwind() {
    if (rage < 30) {
        std::cout << name << " needs more rage!\n";
        return;
    }
    rage -= 30;

    std::cout << name << " spins in a WHIRLWIND! Hitting all nearby enemies!\n";
    generateRage(5);
}

void Warrior::generateRage(int amount) {
    rage += amount;
    if (rage > maxRage) rage = maxRage;
    std::cout << "  [Rage: " << rage << "/" << maxRage << "]\n";
}
