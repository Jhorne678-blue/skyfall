#pragma once
#include "core/Character.h"

class Medic : public Character {
private:
    int healingPower;
    float healingRange;

public:
    Medic(const std::string& name, int level = 1);

    // Medic abilities
    void useAbility1() override;  // Healing Wave - single target heal
    void useAbility2() override;  // Area Heal - heal all allies in radius
    void useUltimate() override;  // Resurrection - revive fallen ally

    std::string getClassName() const override { return "Medic"; }

    // Special medic methods
    void healAlly(Character* ally);
    void removeDebuffs(Character* ally);
    void deployHealthStation();
};
