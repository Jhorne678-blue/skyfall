#include "classes/Assassin.h"
#include <iostream>

Assassin::Assassin(const std::string& name, int level)
    : Character(name, level), energy(100), maxEnergy(100),
      isStealthed(false), criticalChance(0.3f), criticalDamage(2.5f) {
    // Assassin stats - high damage, low health
    maxHealth = 90 + (level * 12);
    currentHealth = maxHealth;
    maxMana = 80;
    currentMana = maxMana;
    armor = 15 + (level * 2);
    damage = 35 + (level * 5);
    movementSpeed = 7.0f;  // Fastest movement
}

void Assassin::useAbility1() {
    // Backstab - massive critical damage
    if (energy < 40) {
        std::cout << name << " needs more energy!\n";
        return;
    }
    energy -= 40;

    int backstabDamage = static_cast<int>(damage * criticalDamage);
    if (isStealthed) {
        backstabDamage = static_cast<int>(backstabDamage * 1.5f);
        std::cout << name << " BACKSTABS from stealth! ";
        exitStealth();
    } else {
        std::cout << name << " performs a BACKSTAB! ";
    }

    std::cout << "Dealing " << backstabDamage << " critical damage!\n";
    std::cout << "  [Ability 1: Backstab - High burst damage, bonus from stealth]\n";
}

void Assassin::useAbility2() {
    // Shadow Step - teleport behind enemy
    if (energy < 30) {
        std::cout << name << " needs more energy!\n";
        return;
    }
    energy -= 30;

    std::cout << name << " uses SHADOW STEP! Teleporting behind target!\n";
    std::cout << "  [Ability 2: Shadow Step - Instant positioning, resets cooldowns]\n";
}

void Assassin::useUltimate() {
    // Death Mark - guaranteed kill on low health
    if (energy < 50) {
        std::cout << name << " needs more energy!\n";
        return;
    }
    energy -= 50;

    std::cout << "\n*** " << name << " applies DEATH MARK! ***\n";
    std::cout << "Target marked for death! If health drops below 30%, instant kill!\n";
    std::cout << "The shadows claim another victim...\n\n";
}

void Assassin::enterStealth() {
    if (energy < 20) {
        std::cout << name << " needs more energy!\n";
        return;
    }
    energy -= 20;

    isStealthed = true;
    std::cout << name << " vanishes into the shadows...\n";
    std::cout << "  [STEALTH MODE: +50% damage, invisible to enemies]\n";
}

void Assassin::exitStealth() {
    if (isStealthed) {
        isStealthed = false;
        std::cout << "  [Stealth broken]\n";
    }
}

void Assassin::poisonBlade() {
    if (energy < 25) {
        std::cout << name << " needs more energy!\n";
        return;
    }
    energy -= 25;

    std::cout << name << " coats blade with deadly poison!\n";
    std::cout << "  [Next attacks deal damage over time]\n";
}
