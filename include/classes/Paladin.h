#pragma once
#include "core/Character.h"

class Paladin : public Character {
private:
    int holyPower;
    int maxHolyPower;
    bool divineShieldActive;

public:
    Paladin(const std::string& name, int level = 1);

    // Paladin abilities
    void useAbility1() override;  // Holy Strike - damage + heal
    void useAbility2() override;  // Divine Shield - invulnerability
    void useUltimate() override;  // Hammer of Justice - massive AoE

    std::string getClassName() const override { return "Paladin"; }

    // Special paladin methods
    void blessAlly(Character* ally);
    void consecration();
    void layOnHands(Character* ally);
};
