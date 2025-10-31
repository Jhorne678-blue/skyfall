#include "classes/Mage.h"
#include "classes/Warrior.h"
#include "classes/Assassin.h"
#include "classes/Medic.h"
#include "classes/Ranger.h"
#include "classes/Paladin.h"
#include "entities/Enemy.h"
#include "systems/GameSession.h"
#include <iostream>
#include <memory>

void displayMenu() {
    std::cout << "\n========================================\n";
    std::cout << "  SKYFALL - Fantasy Extraction Shooter\n";
    std::cout << "========================================\n";
    std::cout << "Choose your class:\n";
    std::cout << "1. Mage      - Master of arcane magic\n";
    std::cout << "2. Warrior   - Tank with high armor\n";
    std::cout << "3. Assassin  - High damage stealth killer\n";
    std::cout << "4. Medic     - Team healer and support\n";
    std::cout << "5. Ranger    - Ranged physical damage dealer\n";
    std::cout << "6. Paladin   - Holy warrior hybrid\n";
    std::cout << "7. Demo Mode - Watch all classes in action\n";
    std::cout << "0. Exit\n";
    std::cout << "========================================\n";
    std::cout << "Select: ";
}

void demonstrateClass(Character* player) {
    std::cout << "\n";
    player->displayStats();

    std::cout << "=== ABILITY DEMONSTRATION ===\n";
    player->useAbility1();
    player->useAbility2();
    player->useUltimate();
    std::cout << "\n";
}

void runDemoMode() {
    std::cout << "\n*** DEMO MODE: All Classes ***\n";

    // Create all classes
    Mage mage("Archmage Zephyr", 10);
    Warrior warrior("Thorin the Brave", 10);
    Assassin assassin("Shadow", 10);
    Medic medic("Dr. Aleria", 10);
    Ranger ranger("Artemis", 10);
    Paladin paladin("Sir Galahad", 10);

    std::vector<Character*> allClasses = {&mage, &warrior, &assassin, &medic, &ranger, &paladin};

    for (Character* player : allClasses) {
        demonstrateClass(player);
    }
}

void runGameplayDemo() {
    std::cout << "\n\n";
    std::cout << "================================================\n";
    std::cout << "  GAMEPLAY DEMO: Epic Extraction Mission\n";
    std::cout << "================================================\n\n";

    // Create game session
    GameSession session("DEMO-001");

    // Create a party of players
    auto mage = std::make_unique<Mage>("Firewing", 8);
    auto warrior = std::make_unique<Warrior>("Ironhide", 8);
    auto medic = std::make_unique<Medic>("Lifebringer", 8);

    session.addPlayer(mage.get());
    session.addPlayer(warrior.get());
    session.addPlayer(medic.get());

    // Start session
    session.startSession();

    std::cout << "\n=== TEAM COMPOSITION ===\n";
    mage->displayStats();
    warrior->displayStats();
    medic->displayStats();

    // Simulate gameplay
    std::cout << "\n*** PHASE 1: Exploration ***\n";
    mage->moveTo(Vector3(100, 0, 100));
    std::cout << "Team moves to Dark Forest...\n\n";

    // Spawn enemies
    std::cout << "\n*** PHASE 2: Combat Encounter ***\n";
    session.spawnEnemyWave(3, 7);

    auto goblin = std::make_unique<Goblin>("Sneaky Goblin", 7);
    auto orc = std::make_unique<Orc>("Orc Brute", 7);

    std::cout << "\n--- Battle Begins! ---\n";
    mage->useAbility1();
    warrior->useAbility1();
    medic->useAbility1();

    std::cout << "\nEnemies counterattack!\n";
    goblin->takeDamage(50);
    orc->takeDamage(60);

    std::cout << "\nWarrior takes damage!\n";
    warrior->takeDamage(40);

    std::cout << "\nMedic heals the warrior!\n";
    medic->healAlly(warrior.get());

    std::cout << "\nMage finishes with ultimate!\n";
    mage->useUltimate();

    std::cout << "\n--- Victory! ---\n";

    // Loot phase
    std::cout << "\n*** PHASE 3: Looting ***\n";
    auto loot = session.getLootSystem()->generateLootDrop(5, ItemRarity::UNCOMMON);

    for (auto& item : loot) {
        if (mage->getInventory()->addItem(item)) {
            // Item added
        }
    }

    mage->getInventory()->displayInventory();

    // Move to extraction
    std::cout << "\n*** PHASE 4: Extraction ***\n";
    std::cout << "Team moves to extraction point...\n";
    mage->moveTo(Vector3(800, 0, 800));
    warrior->moveTo(Vector3(800, 0, 800));
    medic->moveTo(Vector3(800, 0, 800));

    session.getExtractionSystem()->startExtraction(mage.get(), "North Gate");

    // Simulate extraction time
    for (int i = 0; i < 5; i++) {
        session.updateSession(5.0f);
    }

    std::cout << "\n*** MISSION COMPLETE! ***\n";
    session.displaySessionInfo();

    std::cout << "\n=== FINAL STATS ===\n";
    mage->displayStats();
}

void runBossDemo() {
    std::cout << "\n\n";
    std::cout << "================================================\n";
    std::cout << "  BOSS FIGHT: Dragon's Lair\n";
    std::cout << "================================================\n\n";

    // Create full team
    auto mage = std::make_unique<Mage>("Archmage", 15);
    auto warrior = std::make_unique<Warrior>("Tank", 15);
    auto assassin = std::make_unique<Assassin>("Shadowblade", 15);
    auto medic = std::make_unique<Medic>("Healer", 15);
    auto ranger = std::make_unique<Ranger>("Hawkeye", 15);
    auto paladin = std::make_unique<Paladin>("Holy Knight", 15);

    std::cout << "6-player raid team assembled!\n\n";

    // Spawn dragon boss
    auto dragon = std::make_unique<DragonBoss>("Infernal Dragon Lord", 20);
    dragon->displayStats();

    std::cout << "\n*** BOSS FIGHT BEGINS! ***\n\n";

    // Round 1
    std::cout << "=== Round 1 ===\n";
    warrior->useAbility1();
    mage->useAbility1();
    ranger->useAbility1();
    assassin->enterStealth();
    assassin->useAbility1();

    dragon->useAbility1();
    std::cout << "Team takes massive damage!\n";

    // Healing phase
    std::cout << "\n=== Healing Phase ===\n";
    medic->useAbility2();
    paladin->useAbility1();

    // Ultimate phase
    std::cout << "\n=== ULTIMATE ABILITIES! ===\n";
    mage->useUltimate();
    warrior->useUltimate();
    ranger->useUltimate();
    paladin->useUltimate();

    std::cout << "\n=== DRAGON ULTIMATE! ===\n";
    dragon->useUltimate();

    // Final blow
    std::cout << "\n=== FINAL PHASE ===\n";
    assassin->useUltimate();
    std::cout << "The dragon falls!\n\n";

    // Epic loot
    GameSession session("BOSS-001");
    auto epicLoot = session.getLootSystem()->generateLootDrop(10, ItemRarity::EPIC);

    std::cout << "\n*** LEGENDARY LOOT OBTAINED! ***\n";
    std::cout << "The team has conquered the dragon!\n";
}

int main() {
    int choice;

    while (true) {
        displayMenu();
        std::cin >> choice;

        if (choice == 0) {
            std::cout << "\nThanks for playing Skyfall!\n";
            break;
        }

        std::unique_ptr<Character> player;

        switch (choice) {
            case 1:
                player = std::make_unique<Mage>("Player", 5);
                demonstrateClass(player.get());
                break;
            case 2:
                player = std::make_unique<Warrior>("Player", 5);
                demonstrateClass(player.get());
                break;
            case 3:
                player = std::make_unique<Assassin>("Player", 5);
                demonstrateClass(player.get());
                break;
            case 4:
                player = std::make_unique<Medic>("Player", 5);
                demonstrateClass(player.get());
                break;
            case 5:
                player = std::make_unique<Ranger>("Player", 5);
                demonstrateClass(player.get());
                break;
            case 6:
                player = std::make_unique<Paladin>("Player", 5);
                demonstrateClass(player.get());
                break;
            case 7:
                runDemoMode();
                runGameplayDemo();
                runBossDemo();
                break;
            default:
                std::cout << "Invalid choice!\n";
                continue;
        }

        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }

    return 0;
}
