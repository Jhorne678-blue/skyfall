#include "systems/CombatSystem.h"
#include <iostream>
#include <algorithm>
#include <random>

CombatSystem::CombatSystem() {}

void CombatSystem::performAttack(Character* attacker, Character* target, DamageType type) {
    if (!attacker || !target || !attacker->getIsAlive() || !target->getIsAlive()) {
        return;
    }

    int damage = attacker->getArmor();
    std::cout << attacker->getName() << " attacks " << target->getName()
              << " with " << getDamageTypeString(type) << " damage!\n";

    target->takeDamage(damage);
    enterCombat(attacker);
    enterCombat(target);
}

void CombatSystem::performAbilityAttack(Character* attacker, Character* target,
                                       int abilityDamage, DamageType type) {
    if (!attacker || !target || !attacker->getIsAlive() || !target->getIsAlive()) {
        return;
    }

    std::cout << attacker->getName() << " uses ability on " << target->getName()
              << "! " << abilityDamage << " " << getDamageTypeString(type) << " damage!\n";

    target->takeDamage(abilityDamage);
    enterCombat(attacker);
    enterCombat(target);
}

void CombatSystem::performAoEAttack(Character* attacker,
                                   const std::vector<Character*>& targets,
                                   int damage, DamageType type) {
    if (!attacker || !attacker->getIsAlive()) return;

    std::cout << attacker->getName() << " unleashes AoE attack! "
              << getDamageTypeString(type) << " damage to " << targets.size()
              << " targets!\n";

    for (Character* target : targets) {
        if (target && target->getIsAlive()) {
            target->takeDamage(damage);
            enterCombat(target);
        }
    }

    enterCombat(attacker);
}

void CombatSystem::enterCombat(Character* character) {
    if (!character) return;

    auto it = std::find(activeCombatants.begin(), activeCombatants.end(), character);
    if (it == activeCombatants.end()) {
        activeCombatants.push_back(character);
        character->setState(CharacterState::COMBAT);
    }
}

void CombatSystem::exitCombat(Character* character) {
    if (!character) return;

    auto it = std::find(activeCombatants.begin(), activeCombatants.end(), character);
    if (it != activeCombatants.end()) {
        activeCombatants.erase(it);
        character->setState(CharacterState::IDLE);
        std::cout << character->getName() << " exits combat\n";
    }
}

bool CombatSystem::isInCombat(Character* character) const {
    if (!character) return false;
    return std::find(activeCombatants.begin(), activeCombatants.end(), character)
           != activeCombatants.end();
}

void CombatSystem::applyDot(Character* target, int damagePerTick, int duration) {
    if (!target) return;
    std::cout << target->getName() << " is afflicted with damage over time! "
              << damagePerTick << " damage per second for " << duration << "s\n";
}

void CombatSystem::applyStun(Character* target, int duration) {
    if (!target) return;
    std::cout << target->getName() << " is STUNNED for " << duration << " seconds!\n";
}

void CombatSystem::applySlow(Character* target, float slowAmount, int duration) {
    if (!target) return;
    std::cout << target->getName() << " is SLOWED by " << (slowAmount * 100)
              << "% for " << duration << " seconds!\n";
}

float CombatSystem::calculateDamageReduction(int armor) {
    return armor / (armor + 100.0f);
}

int CombatSystem::calculateCriticalHit(int baseDamage, float critChance, float critMultiplier) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    if (dis(gen) < critChance) {
        int critDamage = static_cast<int>(baseDamage * critMultiplier);
        std::cout << "  >>> CRITICAL HIT! <<<\n";
        return critDamage;
    }

    return baseDamage;
}

std::string CombatSystem::getDamageTypeString(DamageType type) {
    switch(type) {
        case DamageType::PHYSICAL: return "Physical";
        case DamageType::MAGICAL: return "Magical";
        case DamageType::FIRE: return "Fire";
        case DamageType::ICE: return "Ice";
        case DamageType::POISON: return "Poison";
        case DamageType::HOLY: return "Holy";
        case DamageType::SHADOW: return "Shadow";
        default: return "Unknown";
    }
}
