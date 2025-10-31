#include "entities/Enemy.h"
#include <iostream>

// Base Enemy
Enemy::Enemy(const std::string& name, EnemyType type, int level)
    : Character(name, level), type(type), aggroRange(15), lootValue(10), isBoss(false) {
    maxHealth = 50 + (level * 8);
    currentHealth = maxHealth;
    armor = 5 + (level * 2);
    damage = 8 + (level * 2);
}

void Enemy::useAbility1() {
    std::cout << name << " uses a basic attack!\n";
}

void Enemy::useAbility2() {
    std::cout << name << " uses a special attack!\n";
}

void Enemy::useUltimate() {
    std::cout << name << " uses a powerful ultimate ability!\n";
}

std::string Enemy::getClassName() const {
    switch(type) {
        case EnemyType::GOBLIN: return "Goblin";
        case EnemyType::ORC: return "Orc";
        case EnemyType::TROLL: return "Troll";
        case EnemyType::DARK_MAGE: return "Dark Mage";
        case EnemyType::SKELETON: return "Skeleton";
        case EnemyType::DRAGON: return "Dragon";
        case EnemyType::BOSS: return "Boss";
        default: return "Enemy";
    }
}

void Enemy::chase(Character* target) {
    if (!target || !isAlive) return;

    float distance = getDistanceTo(target);
    if (distance <= aggroRange) {
        std::cout << name << " spots " << target->getName()
                  << " and gives chase!\n";
        state = CharacterState::COMBAT;
    }
}

void Enemy::patrol() {
    if (state == CharacterState::IDLE) {
        std::cout << name << " is patrolling the area...\n";
    }
}

void Enemy::dropLoot() {
    std::cout << name << " drops loot worth " << lootValue << " gold!\n";
}

// Goblin
Goblin::Goblin(const std::string& name, int level)
    : Enemy(name, EnemyType::GOBLIN, level) {
    maxHealth = 40 + (level * 6);
    currentHealth = maxHealth;
    damage = 10 + (level * 2);
    lootValue = 15;
}

void Goblin::useAbility1() {
    std::cout << name << " performs a quick dagger strike!\n";
}

// Orc
Orc::Orc(const std::string& name, int level)
    : Enemy(name, EnemyType::ORC, level) {
    maxHealth = 80 + (level * 12);
    currentHealth = maxHealth;
    armor = 15 + (level * 3);
    damage = 18 + (level * 3);
    lootValue = 30;
}

void Orc::useAbility1() {
    std::cout << name << " swings a massive axe! Extra damage!\n";
}

// Dark Mage
DarkMage::DarkMage(const std::string& name, int level)
    : Enemy(name, EnemyType::DARK_MAGE, level) {
    maxHealth = 60 + (level * 8);
    currentHealth = maxHealth;
    maxMana = 150;
    currentMana = maxMana;
    damage = 25 + (level * 4);
    lootValue = 50;
}

void DarkMage::useAbility1() {
    std::cout << name << " casts Dark Bolt! Shadow damage!\n";
}

void DarkMage::useAbility2() {
    std::cout << name << " summons a cursed shield!\n";
}

// Dragon Boss
DragonBoss::DragonBoss(const std::string& name, int level)
    : Enemy(name, EnemyType::DRAGON, level) {
    maxHealth = 500 + (level * 50);
    currentHealth = maxHealth;
    armor = 50 + (level * 5);
    damage = 40 + (level * 6);
    aggroRange = 30;
    lootValue = 1000;
    isBoss = true;
}

void DragonBoss::useAbility1() {
    std::cout << name << " breathes FIRE! Massive cone damage!\n";
}

void DragonBoss::useAbility2() {
    std::cout << name << " takes flight and swoops down! AoE damage!\n";
}

void DragonBoss::useUltimate() {
    std::cout << "\n*** " << name << " ROARS and summons METEOR STORM! ***\n";
    std::cout << "The entire battlefield is engulfed in flames!\n\n";
}
