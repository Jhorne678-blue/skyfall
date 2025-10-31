#pragma once
#include "core/Character.h"
#include "entities/Enemy.h"
#include "entities/Map.h"
#include "systems/ExtractionSystem.h"
#include "systems/CombatSystem.h"
#include "systems/LootSystem.h"
#include <vector>
#include <memory>

enum class SessionState {
    LOBBY,
    IN_PROGRESS,
    EXTRACTING,
    COMPLETED,
    FAILED
};

class GameSession {
private:
    std::string sessionId;
    SessionState state;
    int sessionTime;
    int maxSessionTime;

    std::vector<Character*> players;
    std::vector<std::unique_ptr<Enemy>> enemies;

    std::unique_ptr<Map> gameMap;
    std::unique_ptr<ExtractionSystem> extractionSystem;
    std::unique_ptr<CombatSystem> combatSystem;
    std::unique_ptr<LootSystem> lootSystem;

public:
    GameSession(const std::string& sessionId);

    // Session management
    void startSession();
    void endSession();
    void updateSession(float deltaTime);

    // Player management
    void addPlayer(Character* player);
    void removePlayer(Character* player);

    // Enemy spawning
    void spawnEnemy(std::unique_ptr<Enemy> enemy);
    void spawnEnemyWave(int count, int level);

    // Game loop
    void processPlayerActions();
    void processEnemyAI();
    void checkExtractionConditions();

    // Getters
    SessionState getState() const { return state; }
    Map* getMap() { return gameMap.get(); }
    ExtractionSystem* getExtractionSystem() { return extractionSystem.get(); }
    CombatSystem* getCombatSystem() { return combatSystem.get(); }
    LootSystem* getLootSystem() { return lootSystem.get(); }

    void displaySessionInfo() const;
};
