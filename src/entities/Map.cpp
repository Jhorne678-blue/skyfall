#include "entities/Map.h"
#include <iostream>
#include <limits>

// PointOfInterest implementation
PointOfInterest::PointOfInterest(const std::string& name, const Vector3& location,
                                 POIType type, float radius)
    : name(name), location(location), type(type), radius(radius),
      isDiscovered(false) {}

void PointOfInterest::discover() {
    if (!isDiscovered) {
        isDiscovered = true;
        std::cout << "\n*** NEW LOCATION DISCOVERED: " << name << " ***\n";
        std::cout << "Type: " << getTypeString() << "\n\n";
    }
}

std::string PointOfInterest::getTypeString() const {
    switch(type) {
        case POIType::TOWN: return "Town";
        case POIType::DUNGEON: return "Dungeon";
        case POIType::BOSS_ARENA: return "Boss Arena";
        case POIType::LOOT_CACHE: return "Loot Cache";
        case POIType::SAFE_ZONE: return "Safe Zone";
        case POIType::PVP_ZONE: return "PvP Zone";
        default: return "Unknown";
    }
}

// Map implementation
Map::Map(const std::string& name, int size)
    : mapName(name), mapSize(size) {}

void Map::addPOI(const PointOfInterest& poi) {
    pointsOfInterest.push_back(poi);
}

PointOfInterest* Map::getNearestPOI(const Vector3& position) {
    PointOfInterest* nearest = nullptr;
    float minDistance = std::numeric_limits<float>::max();

    for (auto& poi : pointsOfInterest) {
        float distance = poi.getLocation().distance(position);
        if (distance < minDistance) {
            minDistance = distance;
            nearest = &poi;
        }
    }

    return nearest;
}

void Map::displayMap() const {
    std::cout << "\n=== MAP: " << mapName << " ===\n";
    std::cout << "Map Size: " << mapSize << "x" << mapSize << " units\n";
    std::cout << "Points of Interest: " << pointsOfInterest.size() << "\n";
    std::cout << "=========================\n\n";
}

void Map::displayDiscoveredPOIs() const {
    std::cout << "\n=== DISCOVERED LOCATIONS ===\n";
    int discoveredCount = 0;

    for (const auto& poi : pointsOfInterest) {
        if (poi.getIsDiscovered()) {
            discoveredCount++;
            std::cout << "- " << poi.getName() << " [" << poi.getTypeString() << "]\n";
            std::cout << "  Location: (" << poi.getLocation().x << ", "
                      << poi.getLocation().y << ", " << poi.getLocation().z << ")\n";
        }
    }

    std::cout << "\nDiscovered: " << discoveredCount << "/"
              << pointsOfInterest.size() << "\n";
    std::cout << "============================\n\n";
}
