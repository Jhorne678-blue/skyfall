#pragma once
#include "core/Character.h"

class Ranger : public Character {
private:
    int focus;
    int maxFocus;
    float attackRange;
    int arrowCount;

public:
    Ranger(const std::string& name, int level = 1);

    // Ranger abilities
    void useAbility1() override;  // Multi-Shot - hit multiple targets
    void useAbility2() override;  // Explosive Trap - AoE damage trap
    void useUltimate() override;  // Rain of Arrows - massive area bombardment

    std::string getClassName() const override { return "Ranger"; }

    // Special ranger methods
    void markTarget();
    void rapidFire();
    void evasiveRoll();
};
