#pragma once
#include "core/Character.h"

class Warrior : public Character {
private:
    int rage;
    int maxRage;
    bool isDefending;

public:
    Warrior(const std::string& name, int level = 1);

    // Warrior abilities
    void useAbility1() override;  // Charge - dash to enemy and stun
    void useAbility2() override;  // Shield Bash - interrupt and damage
    void useUltimate() override;  // Berserker Rage - massive damage boost

    std::string getClassName() const override { return "Warrior"; }

    // Special warrior methods
    void defend();
    void whirlwind();
    void generateRage(int amount);

    int getRage() const { return rage; }
};
