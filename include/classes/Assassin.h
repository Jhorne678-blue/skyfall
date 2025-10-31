#pragma once
#include "core/Character.h"

class Assassin : public Character {
private:
    int energy;
    int maxEnergy;
    bool isStealthed;
    float criticalChance;
    float criticalDamage;

public:
    Assassin(const std::string& name, int level = 1);

    // Assassin abilities
    void useAbility1() override;  // Backstab - massive critical damage
    void useAbility2() override;  // Shadow Step - teleport behind enemy
    void useUltimate() override;  // Death Mark - guaranteed kill on low health

    std::string getClassName() const override { return "Assassin"; }

    // Special assassin methods
    void enterStealth();
    void exitStealth();
    void poisonBlade();
    bool isInStealth() const { return isStealthed; }
};
