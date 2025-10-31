#include "systems/ExtractionSystem.h"
#include <iostream>
#include <limits>

// ExtractionPoint implementation
ExtractionPoint::ExtractionPoint(const std::string& name, const Vector3& location,
                                 float radius, int extractionTime, int playersRequired)
    : name(name), location(location), radius(radius),
      isActive(true), extractionTime(extractionTime),
      playersRequired(playersRequired) {}

bool ExtractionPoint::isPlayerInRange(const Character* player) const {
    if (!player) return false;
    float distance = location.distance(player->getPosition());
    return distance <= radius;
}

void ExtractionPoint::activate() {
    isActive = true;
    std::cout << "Extraction point '" << name << "' is now ACTIVE!\n";
}

void ExtractionPoint::deactivate() {
    isActive = false;
    std::cout << "Extraction point '" << name << "' is now CLOSED!\n";
}

// ExtractionSystem implementation
ExtractionSystem::ExtractionSystem()
    : status(ExtractionStatus::INACTIVE), currentExtractionTime(0),
      playersExtracted(0) {}

void ExtractionSystem::addExtractionPoint(const ExtractionPoint& point) {
    extractionPoints.push_back(point);
    std::cout << "Added extraction point: " << point.getName() << "\n";
}

void ExtractionSystem::startExtraction(Character* player, const std::string& pointName) {
    if (!player || !player->getIsAlive()) {
        std::cout << "Cannot extract: player is invalid or dead\n";
        return;
    }

    for (auto& point : extractionPoints) {
        if (point.getName() == pointName && point.getIsActive()) {
            if (point.isPlayerInRange(player)) {
                status = ExtractionStatus::EXTRACTING;
                currentExtractionTime = point.getExtractionTime();
                player->setState(CharacterState::EXTRACTING);

                std::cout << "\n=== EXTRACTION STARTED ===\n";
                std::cout << player->getName() << " is extracting at "
                          << pointName << "!\n";
                std::cout << "Time required: " << currentExtractionTime << " seconds\n";
                std::cout << "Stay in the extraction zone!\n";
                std::cout << "========================\n\n";
                return;
            } else {
                std::cout << "You must be within the extraction zone!\n";
                return;
            }
        }
    }

    std::cout << "Extraction point not found or inactive!\n";
}

void ExtractionSystem::updateExtraction(float deltaTime) {
    if (status != ExtractionStatus::EXTRACTING) return;

    currentExtractionTime -= static_cast<int>(deltaTime);

    if (currentExtractionTime <= 0) {
        completeExtraction();
    } else {
        std::cout << "Extracting... " << currentExtractionTime << "s remaining\n";
    }
}

void ExtractionSystem::completeExtraction() {
    status = ExtractionStatus::COMPLETED;
    playersExtracted++;

    std::cout << "\n*** EXTRACTION SUCCESSFUL! ***\n";
    std::cout << "You've escaped with your loot!\n";
    std::cout << "Players extracted: " << playersExtracted << "\n";
    std::cout << "******************************\n\n";
}

void ExtractionSystem::cancelExtraction() {
    if (status == ExtractionStatus::EXTRACTING) {
        status = ExtractionStatus::FAILED;
        std::cout << "\n!!! EXTRACTION CANCELLED !!!\n";
        std::cout << "You left the extraction zone or took damage!\n\n";
    }
}

ExtractionPoint* ExtractionSystem::getNearestExtractionPoint(const Character* player) {
    if (!player) return nullptr;

    ExtractionPoint* nearest = nullptr;
    float minDistance = std::numeric_limits<float>::max();

    for (auto& point : extractionPoints) {
        if (point.getIsActive()) {
            float distance = point.getLocation().distance(player->getPosition());
            if (distance < minDistance) {
                minDistance = distance;
                nearest = &point;
            }
        }
    }

    return nearest;
}

void ExtractionSystem::displayExtractionPoints() const {
    std::cout << "\n=== EXTRACTION POINTS ===\n";
    for (const auto& point : extractionPoints) {
        std::cout << "- " << point.getName()
                  << " [" << (point.getIsActive() ? "ACTIVE" : "CLOSED") << "]"
                  << " (" << point.getLocation().x << ", "
                  << point.getLocation().y << ", "
                  << point.getLocation().z << ")\n";
        std::cout << "  Extraction time: " << point.getExtractionTime() << "s\n";
    }
    std::cout << "========================\n\n";
}
