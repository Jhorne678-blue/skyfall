#pragma once
#include "core/Character.h"

class Mage : public Character {
private:
    int spellPower;
    float castRange;

public:
    Mage(const std::string& name, int level = 1);

    // Mage abilities
    void useAbility1() override;  // Fireball - ranged burst damage
    void useAbility2() override;  // Frost Nova - AoE freeze
    void useUltimate() override;  // Meteor Storm - massive AoE damage

    std::string getClassName() const override { return "Mage"; }

    // Special mage methods
    void teleport(const Vector3& destination);
    void manaShield();
};
