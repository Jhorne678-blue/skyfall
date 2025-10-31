#include "classes/Medic.h"
#include <iostream>

Medic::Medic(const std::string& name, int level)
    : Character(name, level), healingPower(60), healingRange(15.0f) {
    // Medic stats - balanced, focused on support
    maxHealth = 100 + (level * 15);
    currentHealth = maxHealth;
    maxMana = 120 + (level * 15);
    currentMana = maxMana;
    armor = 20 + (level * 3);
    damage = 12 + (level * 2);
    movementSpeed = 5.5f;
}

void Medic::useAbility1() {
    // Healing Wave - single target heal
    int manaCost = 30;
    if (!useMana(manaCost)) return;

    int healAmount = healingPower + (level * 10);
    std::cout << name << " casts HEALING WAVE! Restoring " << healAmount << " HP!\n";
    std::cout << "  [Ability 1: Healing Wave - Fast single target heal]\n";
    heal(healAmount / 4);  // Self heal for demonstration
}

void Medic::useAbility2() {
    // Area Heal - heal all allies in radius
    int manaCost = 60;
    if (!useMana(manaCost)) return;

    int areaHeal = healingPower + (level * 8);
    std::cout << name << " casts AREA HEAL! Healing all allies within "
              << healingRange << "m for " << areaHeal << " HP!\n";
    std::cout << "  [Ability 2: Area Heal - Heal all nearby teammates]\n";
}

void Medic::useUltimate() {
    // Resurrection - revive fallen ally
    int manaCost = 100;
    if (!useMana(manaCost)) return;

    std::cout << "\n*** " << name << " channels RESURRECTION! ***\n";
    std::cout << "A fallen ally returns to life with 50% health!\n";
    std::cout << "Hope is restored to the team!\n\n";
}

void Medic::healAlly(Character* ally) {
    if (!ally) return;

    int manaCost = 25;
    if (!useMana(manaCost)) return;

    int healAmount = healingPower;
    std::cout << name << " heals " << ally->getName() << " for "
              << healAmount << " HP!\n";
    ally->heal(healAmount);
}

void Medic::removeDebuffs(Character* ally) {
    if (!ally) return;

    int manaCost = 40;
    if (!useMana(manaCost)) return;

    std::cout << name << " removes all debuffs from " << ally->getName() << "!\n";
    std::cout << "  [Cleansed: poison, bleed, slow, and curse effects removed]\n";
}

void Medic::deployHealthStation() {
    int manaCost = 50;
    if (!useMana(manaCost)) return;

    std::cout << name << " deploys a HEALTH STATION!\n";
    std::cout << "  [Allies within 10m regenerate 5 HP per second for 30 seconds]\n";
}
