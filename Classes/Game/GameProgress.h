#pragma once
#include "LevelData.h"
#include <string>

// Окремий прогрес для Garden і Dungeon, спільний вибір героя.
class GameProgress
{
public:
    static World getCurrentWorld();
    static void setCurrentWorld(World world);
    static bool isWorldUnlocked(World world);

    static int getCurrentLevel(World world);
    static void setCurrentLevel(World world, int level);
    static int getUnlockedLevel(World world);
    static int getStars(World world, int level);
    static void completeLevel(World world, int level, int stars);

    // Фінал доступний лише після проходження всіх 20 головоломок.
    static bool isGameCompleted();

    static int completedLevels(World world);
    static int totalStars(World world);
    static int bestResult(World world, int level);
    static void recordResult(World world, int level, int moves);

    // Нова гра: скидає обидва світи, але не налаштування та вибраного героя.
    static void reset();

    static bool hasCharacter();
    static std::string getCharacter();
    static void setCharacter(const std::string& character);

};
