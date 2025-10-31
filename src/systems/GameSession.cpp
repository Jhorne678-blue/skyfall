#include "systems/GameSession.h"
#include <iostream>
#include <random>
#include <algorithm>

GameSession::GameSession(const std::string& sessionId)
    : sessionId(sessionId), state(SessionState::LOBBY),
      sessionTime(0), maxSessionTime(1800) { // 30 minutes default

    // Initialize systems
    gameMap = std::make_unique<Map>("Shadowfall Valley", 2000);
    extractionSystem = std::make_unique<ExtractionSystem>();
    combatSystem = std::make_unique<CombatSystem>();
    lootSystem = std::make_unique<LootSystem>();

    // Setup map POIs
    gameMap->addPOI(PointOfInterest("Starting Town", Vector3(0, 0, 0), POIType::SAFE_ZONE));
    gameMap->addPOI(PointOfInterest("Dark Forest", Vector3(100, 0, 100), POIType::DUNGEON));
    gameMap->addPOI(PointOfInterest("Dragon's Lair", Vector3(500, 0, 500), POIType::BOSS_ARENA));
    gameMap->addPOI(PointOfInterest("Ancient Ruins", Vector3(300, 0, 200), POIType::LOOT_CACHE));
    gameMap->addPOI(PointOfInterest("PvP Arena", Vector3(700, 0, 300), POIType::PVP_ZONE));

    // Setup extraction points
    extractionSystem->addExtractionPoint(
        ExtractionPoint("North Gate", Vector3(800, 0, 800), 10.0f, 30));
    extractionSystem->addExtractionPoint(
        ExtractionPoint("South Harbor", Vector3(-800, 0, -800), 10.0f, 30));
    extractionSystem->addExtractionPoint(
        ExtractionPoint("East Tower", Vector3(900, 0, 0), 8.0f, 20));
}

void GameSession::startSession() {
    state = SessionState::IN_PROGRESS;
    sessionTime = 0;

    std::cout << "\n";
    std::cout << "========================================\n";
    std::cout << "   SKYFALL - EXTRACTION SHOOTER\n";
    std::cout << "========================================\n";
    std::cout << "Session ID: " << sessionId << "\n";
    std::cout << "Time Limit: " << maxSessionTime << " seconds\n";
    std::cout << "\nMISSION: Defeat enemies, collect loot,\n";
    std::cout << "         and extract before time runs out!\n";
    std::cout << "========================================\n\n";

    gameMap->displayMap();
    extractionSystem->displayExtractionPoints();
}

void GameSession::endSession() {
    if (state == SessionState::COMPLETED) {
        std::cout << "\n*** SESSION COMPLETED SUCCESSFULLY! ***\n";
    } else {
        std::cout << "\n*** SESSION FAILED ***\n";
    }

    std::cout << "Session Duration: " << sessionTime << " seconds\n";
    std::cout << "Players Extracted: " << extractionSystem->getPlayersExtracted() << "\n";

    state = SessionState::COMPLETED;
}

void GameSession::updateSession(float deltaTime) {
    if (state != SessionState::IN_PROGRESS && state != SessionState::EXTRACTING) {
        return;
    }

    sessionTime += static_cast<int>(deltaTime);

    // Check time limit
    if (sessionTime >= maxSessionTime) {
        std::cout << "\n!!! TIME'S UP! SESSION ENDING! !!!\n";
        state = SessionState::FAILED;
        endSession();
        return;
    }

    // Update extraction
    extractionSystem->updateExtraction(deltaTime);

    // Check if extraction completed
    if (extractionSystem->getStatus() == ExtractionStatus::COMPLETED) {
        state = SessionState::COMPLETED;
        endSession();
    }
}

void GameSession::addPlayer(Character* player) {
    if (player) {
        players.push_back(player);
        std::cout << player->getName() << " (" << player->getClassName()
                  << ") joined the session!\n";
    }
}

void GameSession::removePlayer(Character* player) {
    auto it = std::find(players.begin(), players.end(), player);
    if (it != players.end()) {
        players.erase(it);
        std::cout << player->getName() << " left the session\n";
    }
}

void GameSession::spawnEnemy(std::unique_ptr<Enemy> enemy) {
    if (enemy) {
        std::cout << "Enemy spawned: " << enemy->getName()
                  << " (Level " << enemy->getLevel() << ")\n";
        enemies.push_back(std::move(enemy));
    }
}

void GameSession::spawnEnemyWave(int count, int level) {
    std::cout << "\n*** ENEMY WAVE INCOMING! ***\n";
    std::cout << count << " enemies approaching!\n\n";

    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> typeDis(0, 2);

    for (int i = 0; i < count; i++) {
        int enemyType = typeDis(gen);

        switch(enemyType) {
            case 0:
                spawnEnemy(std::make_unique<Goblin>("Goblin " + std::to_string(i+1), level));
                break;
            case 1:
                spawnEnemy(std::make_unique<Orc>("Orc Warrior " + std::to_string(i+1), level));
                break;
            case 2:
                spawnEnemy(std::make_unique<DarkMage>("Dark Mage " + std::to_string(i+1), level));
                break;
        }
    }
}

void GameSession::processPlayerActions() {
    // This would handle player input in a real game
    // For now, it's a placeholder for game logic
}

void GameSession::processEnemyAI() {
    for (auto& enemy : enemies) {
        if (enemy->getIsAlive()) {
            // Simple AI: patrol or chase nearest player
            if (!players.empty() && players[0]->getIsAlive()) {
                enemy->chase(players[0]);
            } else {
                enemy->patrol();
            }
        }
    }
}

void GameSession::checkExtractionConditions() {
    for (Character* player : players) {
        if (player && player->getIsAlive()) {
            ExtractionPoint* nearest = extractionSystem->getNearestExtractionPoint(player);
            if (nearest && nearest->isPlayerInRange(player)) {
                std::cout << player->getName() << " is near extraction point: "
                          << nearest->getName() << "\n";
            }
        }
    }
}

void GameSession::displaySessionInfo() const {
    std::cout << "\n=== SESSION INFO ===\n";
    std::cout << "Session ID: " << sessionId << "\n";
    std::cout << "State: ";
    switch(state) {
        case SessionState::LOBBY: std::cout << "Lobby\n"; break;
        case SessionState::IN_PROGRESS: std::cout << "In Progress\n"; break;
        case SessionState::EXTRACTING: std::cout << "Extracting\n"; break;
        case SessionState::COMPLETED: std::cout << "Completed\n"; break;
        case SessionState::FAILED: std::cout << "Failed\n"; break;
    }
    std::cout << "Time: " << sessionTime << "/" << maxSessionTime << "s\n";
    std::cout << "Players: " << players.size() << "\n";
    std::cout << "Enemies: " << enemies.size() << "\n";
    std::cout << "====================\n\n";
}
