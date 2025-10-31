# SKYFALL - Fantasy Extraction Shooter

A C++ fantasy extraction shooter combining elements from Skyrim, World of Warcraft, Arc Raiders, and Helldivers. Battle through dangerous territories, collect legendary loot, and extract before time runs out!

## 🎮 Game Overview

Skyfall is a fantasy-themed extraction shooter where players choose from unique classes, fight mythical enemies, collect powerful loot, and must successfully extract to keep their rewards. Die before extracting, and you lose everything!

## 🌟 Key Features

### 🗡️ Six Unique Classes

1. **Mage** - Master of Arcane Magic
   - Fireball: High damage single-target spell
   - Frost Nova: AoE crowd control
   - Meteor Storm: Devastating ultimate
   - Special: Teleport, Mana Shield

2. **Warrior** - Frontline Tank
   - Charge: Gap closer with stun
   - Shield Bash: Interrupt and damage
   - Berserker Rage: Massive damage boost
   - Resource: Rage system

3. **Assassin** - Stealth Damage Dealer
   - Backstab: Critical damage from stealth
   - Shadow Step: Instant repositioning
   - Death Mark: Execute low-health targets
   - Special: Stealth mechanics, poison

4. **Medic** - Team Healer
   - Healing Wave: Fast single-target heal
   - Area Heal: Team-wide healing
   - Resurrection: Revive fallen allies
   - Special: Health stations, debuff removal

5. **Ranger** - Ranged Physical DPS
   - Multi-Shot: Hit multiple targets
   - Explosive Trap: AoE damage trap
   - Rain of Arrows: Area bombardment
   - Special: Hunter's mark, rapid fire

6. **Paladin** - Holy Warrior
   - Holy Strike: Damage + self-heal
   - Divine Shield: Invulnerability
   - Hammer of Justice: Massive AoE stun
   - Special: Team buffs, lay on hands

### 🏹 Combat System

- **Damage Types**: Physical, Magical, Fire, Ice, Poison, Holy, Shadow
- **Status Effects**: Stun, Slow, Damage over Time
- **Critical Hits**: Chance-based critical damage
- **Armor System**: Damage reduction based on armor value

### 👹 Enemy Types

- **Goblins**: Fast, low health
- **Orcs**: High damage melee fighters
- **Trolls**: Tanky bruisers
- **Dark Mages**: Ranged magic casters
- **Skeletons**: Undead warriors
- **Dragons**: Massive boss encounters

### 💎 Loot System

- **Rarity Tiers**:
  - Common (50%)
  - Uncommon (25%)
  - Rare (15%)
  - Epic (7%)
  - Legendary (2.5%)
  - Mythic (0.5%)

- **Item Types**:
  - Weapons (varied damage types)
  - Consumables (potions, elixirs)
  - Artifacts (special effects)

### 🚁 Extraction System

- Multiple extraction points across the map
- 20-30 second extraction timers
- Must survive in extraction zone
- Lose all loot if you die before extracting

### 🗺️ Map System

- **Points of Interest**:
  - Towns (safe zones)
  - Dungeons (enemy-filled areas)
  - Boss Arenas (epic encounters)
  - Loot Caches (high-value rewards)
  - PvP Zones (player combat)

### 📦 Inventory System

- Weight-based system
- Slot limitations
- Item management
- Strategic choices about what to keep

## 🏗️ Project Structure

```
skyfall/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── core/
│   │   ├── Vector3.h
│   │   ├── Character.h
│   │   ├── Item.h
│   │   └── Inventory.h
│   ├── classes/
│   │   ├── Mage.h
│   │   ├── Warrior.h
│   │   ├── Assassin.h
│   │   ├── Medic.h
│   │   ├── Ranger.h
│   │   └── Paladin.h
│   ├── systems/
│   │   ├── CombatSystem.h
│   │   ├── ExtractionSystem.h
│   │   ├── LootSystem.h
│   │   └── GameSession.h
│   └── entities/
│       ├── Enemy.h
│       └── Map.h
└── src/
    ├── main.cpp
    ├── core/
    ├── classes/
    ├── systems/
    └── entities/
```

## 🔧 Building the Game

### Requirements

- C++17 or higher
- CMake 3.15+
- GCC, Clang, or MSVC compiler

### Build Instructions

```bash
# Create build directory
mkdir build
cd build

# Generate build files
cmake ..

# Compile
cmake --build .

# Run the game
./skyfall
```

### Quick Build

```bash
# One-liner for Unix/Linux/Mac
mkdir -p build && cd build && cmake .. && cmake --build . && ./skyfall
```

## 🎯 Gameplay Loop

1. **Select Class**: Choose your character class
2. **Deploy**: Enter the game world
3. **Explore**: Discover points of interest
4. **Combat**: Fight enemies and bosses
5. **Loot**: Collect valuable items
6. **Extract**: Reach extraction point and survive the timer
7. **Keep Rewards**: Successfully extracted loot is yours!

## 🎮 Demo Modes

The game includes several demo modes:

- **Individual Class Demo**: Test each class's abilities
- **Full Gameplay Demo**: Experience a complete extraction mission
- **Boss Fight Demo**: Epic 6-player raid against a dragon

## 🔮 Game Mechanics Inspired By

- **Skyrim**: Fantasy setting, exploration, character progression
- **World of Warcraft**: Class design, ability systems, raid mechanics
- **Arc Raiders**: Extraction shooter gameplay loop
- **Helldivers**: Co-op focus, team-based combat, mission structure

## 🎨 Features Highlight

### Resource Systems
- **Mana**: Mages, Medics, Paladins
- **Rage**: Warriors
- **Energy**: Assassins
- **Focus**: Rangers

### Combat Mechanics
- Ability cooldowns
- Ultimate abilities
- Resource management
- Positioning and range
- Crowd control
- Team synergies

### Progression Systems
- Level-based scaling
- Gear improvements
- Risk vs. reward decisions
- Session-based gameplay

## 🚀 Future Expansion Ideas

- Multiplayer networking
- More character classes
- Additional enemy types
- Larger maps
- Crafting system
- PvP combat
- Seasonal events
- Achievement system
- Skill trees
- Guild/clan system

## 📝 Code Architecture

The codebase follows object-oriented principles:

- **Inheritance**: Base Character class extended by all player classes and enemies
- **Polymorphism**: Virtual functions for abilities
- **Encapsulation**: Private members with public interfaces
- **Composition**: Systems use other systems (GameSession manages all subsystems)
- **RAII**: Smart pointers for memory management

## 🎓 Educational Value

This project demonstrates:

- Modern C++ practices (C++17)
- Game architecture design
- Object-oriented programming
- Memory management with smart pointers
- System design and integration
- CMake build system

## 🤝 Contributing

This is an educational project demonstrating game development concepts in C++. Feel free to:

- Add new character classes
- Create new enemy types
- Design new maps
- Implement additional systems
- Improve game balance
- Add visual/audio (when integrating with game engines)

## 📄 License

This is a demonstration project for educational purposes.

## 🎮 Play Now!

```bash
cd build
./skyfall
```

Choose option 7 for the full demo experience showcasing all features!

---

**Skyfall** - Where fantasy meets extraction shooter gameplay!
