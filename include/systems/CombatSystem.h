#pragma once
#include "core/Character.h"
#include <vector>

enum class DamageType {
    PHYSICAL,
    MAGICAL,
    FIRE,
    ICE,
    POISON,
    HOLY,
    SHADOW
};

class CombatSystem {
private:
    std::vector<Character*> activeCombatants;

public:
    CombatSystem();

    // Combat actions
    void performAttack(Character* attacker, Character* target, DamageType type = DamageType::PHYSICAL);
    void performAbilityAttack(Character* attacker, Character* target, int abilityDamage, DamageType type);
    void performAoEAttack(Character* attacker, const std::vector<Character*>& targets, int damage, DamageType type);

    // Combat state
    void enterCombat(Character* character);
    void exitCombat(Character* character);
    bool isInCombat(Character* character) const;

    // Status effects
    void applyDot(Character* target, int damagePerTick, int duration);
    void applyStun(Character* target, int duration);
    void applySlow(Character* target, float slowAmount, int duration);

    // Utility
    float calculateDamageReduction(int armor);
    int calculateCriticalHit(int baseDamage, float critChance, float critMultiplier);
    std::string getDamageTypeString(DamageType type);
};
