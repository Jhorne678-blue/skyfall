#include "classes/Ranger.h"
#include <iostream>

Ranger::Ranger(const std::string& name, int level)
    : Character(name, level), focus(100), maxFocus(100),
      attackRange(30.0f), arrowCount(30) {
    // Ranger stats - high damage from range
    maxHealth = 95 + (level * 13);
    currentHealth = maxHealth;
    maxMana = 80;
    currentMana = maxMana;
    armor = 18 + (level * 3);
    damage = 28 + (level * 4);
    movementSpeed = 6.0f;
}

void Ranger::useAbility1() {
    // Multi-Shot - hit multiple targets
    if (focus < 35) {
        std::cout << name << " needs more focus!\n";
        return;
    }
    focus -= 35;

    if (arrowCount < 3) {
        std::cout << name << " doesn't have enough arrows!\n";
        return;
    }
    arrowCount -= 3;

    int multiShotDamage = damage * 3;
    std::cout << name << " fires MULTI-SHOT! Three arrows strike for "
              << multiShotDamage << " total damage!\n";
    std::cout << "  [Ability 1: Multi-Shot - Hit up to 3 targets]\n";
}

void Ranger::useAbility2() {
    // Explosive Trap - AoE damage trap
    if (focus < 40) {
        std::cout << name << " needs more focus!\n";
        return;
    }
    focus -= 40;

    std::cout << name << " sets an EXPLOSIVE TRAP!\n";
    std::cout << "  [Ability 2: Trap - Explodes when enemy steps on it, 8m radius]\n";
}

void Ranger::useUltimate() {
    // Rain of Arrows - massive area bombardment
    if (focus < 60) {
        std::cout << name << " needs more focus!\n";
        return;
    }
    focus -= 60;

    if (arrowCount < 10) {
        std::cout << name << " doesn't have enough arrows!\n";
        return;
    }
    arrowCount -= 10;

    int rainDamage = damage * 8;
    std::cout << "\n*** " << name << " unleashes RAIN OF ARROWS! ***\n";
    std::cout << "The sky darkens as hundreds of arrows fall! "
              << rainDamage << " damage over large area!\n";
    std::cout << "Enemies caught in the barrage are decimated!\n\n";
}

void Ranger::markTarget() {
    if (focus < 20) {
        std::cout << name << " needs more focus!\n";
        return;
    }
    focus -= 20;

    std::cout << name << " marks a target! Next attack deals +100% damage!\n";
    std::cout << "  [Hunter's Mark: Target takes increased damage from all sources]\n";
}

void Ranger::rapidFire() {
    if (focus < 50) {
        std::cout << name << " needs more focus!\n";
        return;
    }
    focus -= 50;

    if (arrowCount < 5) {
        std::cout << name << " doesn't have enough arrows!\n";
        return;
    }
    arrowCount -= 5;

    std::cout << name << " enters RAPID FIRE mode! Attack speed increased by 200%!\n";
}

void Ranger::evasiveRoll() {
    if (focus < 15) {
        std::cout << name << " needs more focus!\n";
        return;
    }
    focus -= 15;

    std::cout << name << " performs an evasive roll! Dodging incoming attacks!\n";
}
