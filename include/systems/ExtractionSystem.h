#pragma once
#include "core/Vector3.h"
#include "core/Character.h"
#include <string>
#include <vector>

enum class ExtractionStatus {
    INACTIVE,
    ACTIVE,
    EXTRACTING,
    COMPLETED,
    FAILED
};

class ExtractionPoint {
private:
    std::string name;
    Vector3 location;
    float radius;
    bool isActive;
    int extractionTime; // seconds
    int playersRequired;

public:
    ExtractionPoint(const std::string& name, const Vector3& location,
                    float radius = 5.0f, int extractionTime = 30,
                    int playersRequired = 1);

    bool isPlayerInRange(const Character* player) const;
    void activate();
    void deactivate();

    std::string getName() const { return name; }
    Vector3 getLocation() const { return location; }
    bool getIsActive() const { return isActive; }
    int getExtractionTime() const { return extractionTime; }
};

class ExtractionSystem {
private:
    std::vector<ExtractionPoint> extractionPoints;
    ExtractionStatus status;
    int currentExtractionTime;
    int playersExtracted;

public:
    ExtractionSystem();

    void addExtractionPoint(const ExtractionPoint& point);
    void startExtraction(Character* player, const std::string& pointName);
    void updateExtraction(float deltaTime);
    void completeExtraction();
    void cancelExtraction();

    ExtractionPoint* getNearestExtractionPoint(const Character* player);
    void displayExtractionPoints() const;

    ExtractionStatus getStatus() const { return status; }
    int getPlayersExtracted() const { return playersExtracted; }
};
