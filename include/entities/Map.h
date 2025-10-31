#pragma once
#include "core/Vector3.h"
#include <string>
#include <vector>

enum class POIType {
    TOWN,
    DUNGEON,
    BOSS_ARENA,
    LOOT_CACHE,
    SAFE_ZONE,
    PVP_ZONE
};

class PointOfInterest {
private:
    std::string name;
    Vector3 location;
    POIType type;
    float radius;
    bool isDiscovered;

public:
    PointOfInterest(const std::string& name, const Vector3& location,
                    POIType type, float radius = 10.0f);

    std::string getName() const { return name; }
    Vector3 getLocation() const { return location; }
    POIType getType() const { return type; }
    bool getIsDiscovered() const { return isDiscovered; }
    void discover();
    std::string getTypeString() const;
};

class Map {
private:
    std::string mapName;
    int mapSize; // in units
    std::vector<PointOfInterest> pointsOfInterest;

public:
    Map(const std::string& name, int size = 1000);

    void addPOI(const PointOfInterest& poi);
    PointOfInterest* getNearestPOI(const Vector3& position);
    void displayMap() const;
    void displayDiscoveredPOIs() const;

    std::string getMapName() const { return mapName; }
    int getMapSize() const { return mapSize; }
};
