#include "classes/Paladin.h"
#include <iostream>

Paladin::Paladin(const std::string& name, int level)
    : Character(name, level), holyPower(0), maxHolyPower(100),
      divineShieldActive(false) {
    // Paladin stats - tanky hybrid with healing
    maxHealth = 140 + (level * 18);
    currentHealth = maxHealth;
    maxMana = 100 + (level * 12);
    currentMana = maxMana;
    armor = 35 + (level * 4);
    damage = 22 + (level * 3);
    movementSpeed = 4.8f;
}

void Paladin::useAbility1() {
    // Holy Strike - damage + heal
    int manaCost = 35;
    if (!useMana(manaCost)) return;

    int strikeDamage = damage + 20;
    int healAmount = strikeDamage / 2;

    std::cout << name << " strikes with HOLY STRIKE! Dealing " << strikeDamage
              << " holy damage and healing for " << healAmount << " HP!\n";
    std::cout << "  [Ability 1: Holy Strike - Damage and self-heal]\n";

    heal(healAmount);
    holyPower += 10;
    if (holyPower > maxHolyPower) holyPower = maxHolyPower;
}

void Paladin::useAbility2() {
    // Divine Shield - invulnerability
    int manaCost = 50;
    if (!useMana(manaCost)) return;

    divineShieldActive = true;
    std::cout << name << " activates DIVINE SHIELD!\n";
    std::cout << "  [Ability 2: Immune to all damage for 8 seconds]\n";
}

void Paladin::useUltimate() {
    // Hammer of Justice - massive AoE
    int manaCost = 80;
    if (!useMana(manaCost)) return;

    if (holyPower < 50) {
        std::cout << name << " needs more holy power!\n";
        return;
    }
    holyPower -= 50;

    int hammerDamage = damage * 5;
    std::cout << "\n*** " << name << " calls down the HAMMER OF JUSTICE! ***\n";
    std::cout << "A massive holy hammer crashes down dealing " << hammerDamage
              << " damage and stunning all enemies!\n";
    std::cout << "Justice is served!\n\n";
}

void Paladin::blessAlly(Character* ally) {
    if (!ally) return;

    int manaCost = 30;
    if (!useMana(manaCost)) return;

    std::cout << name << " blesses " << ally->getName() << "!\n";
    std::cout << "  [Blessing: +20% damage and +10 armor for 60 seconds]\n";
}

void Paladin::consecration() {
    int manaCost = 40;
    if (!useMana(manaCost)) return;

    std::cout << name << " consecrates the ground!\n";
    std::cout << "  [Holy ground: Enemies take damage over time, allies heal]\n";
}

void Paladin::layOnHands(Character* ally) {
    if (!ally) return;

    int manaCost = 100;
    if (!useMana(manaCost)) return;

    std::cout << name << " uses LAY ON HANDS on " << ally->getName() << "!\n";
    std::cout << "  [Full heal + immunity to damage for 6 seconds]\n";
    // This would fully heal the ally in actual implementation
}
