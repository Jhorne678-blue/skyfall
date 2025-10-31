#pragma once
#include "core/Character.h"
#include <memory>

enum class EnemyType {
    GOBLIN,
    ORC,
    TROLL,
    DARK_MAGE,
    SKELETON,
    DRAGON,
    BOSS
};

class Enemy : public Character {
protected:
    EnemyType type;
    int aggroRange;
    int lootValue;
    bool isBoss;

public:
    Enemy(const std::string& name, EnemyType type, int level = 1);

    void useAbility1() override;
    void useAbility2() override;
    void useUltimate() override;
    std::string getClassName() const override;

    // AI behavior
    void chase(Character* target);
    void patrol();
    void dropLoot();

    EnemyType getType() const { return type; }
    int getAggroRange() const { return aggroRange; }
    int getLootValue() const { return lootValue; }
    bool getIsBoss() const { return isBoss; }
};

// Specific enemy types
class Goblin : public Enemy {
public:
    Goblin(const std::string& name, int level = 1);
    void useAbility1() override;
};

class Orc : public Enemy {
public:
    Orc(const std::string& name, int level = 1);
    void useAbility1() override;
};

class DarkMage : public Enemy {
public:
    DarkMage(const std::string& name, int level = 1);
    void useAbility1() override;
    void useAbility2() override;
};

class DragonBoss : public Enemy {
public:
    DragonBoss(const std::string& name, int level = 1);
    void useAbility1() override;
    void useAbility2() override;
    void useUltimate() override;
};
