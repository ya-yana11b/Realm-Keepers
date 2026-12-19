#include "GameProgress.h"
#include "cocos2d.h"
#include <algorithm>
#include <string>

USING_NS_CC;

namespace
{
    // Усі ключі версії з двома світами починаються з rk_ .
    std::string worldKey(World world, const std::string& name)
    {
        return std::string(world == World::Dungeon ? "rk_dungeon_" : "rk_garden_") + name;
    }

    int validLevel(int level)
    {
        return std::max(1, std::min(level, LevelData::LEVEL_COUNT));
    }
}

bool GameProgress::isWorldUnlocked(World world)
{
    if (world == World::Garden)
        return true;
    return getStars(World::Garden, 4) > 0;
}

World GameProgress::getCurrentWorld()
{
    bool dungeon = UserDefault::getInstance()
        ->getIntegerForKey("rk_current_world", 0) == 1;
    return dungeon && isWorldUnlocked(World::Dungeon)
        ? World::Dungeon : World::Garden;
}

void GameProgress::setCurrentWorld(World world)
{
    if (!isWorldUnlocked(world))
        return;
    auto save = UserDefault::getInstance();
    save->setIntegerForKey("rk_current_world",
        world == World::Dungeon ? 1 : 0);
    save->flush();
}

int GameProgress::getCurrentLevel(World world)
{
    std::string key = worldKey(world, "current");
    return validLevel(UserDefault::getInstance()
        ->getIntegerForKey(key.c_str(), 1));
}

void GameProgress::setCurrentLevel(World world, int level)
{
    if (level < 1 || level > LevelData::LEVEL_COUNT ||
        !isWorldUnlocked(world) || level > getUnlockedLevel(world))
        return;

    auto save = UserDefault::getInstance();
    std::string key = worldKey(world, "current");
    save->setIntegerForKey(key.c_str(), level);
    save->setIntegerForKey("rk_current_world",
        world == World::Dungeon ? 1 : 0);
    save->flush();
}

int GameProgress::getUnlockedLevel(World world)
{
    std::string key = worldKey(world, "unlocked");
    return validLevel(UserDefault::getInstance()
        ->getIntegerForKey(key.c_str(), 1));
}

int GameProgress::getStars(World world, int level)
{
    if (level < 1 || level > LevelData::LEVEL_COUNT)
        return 0;
    std::string key = worldKey(world, "stars_" + std::to_string(level));
    return std::max(0, std::min(3, UserDefault::getInstance()
        ->getIntegerForKey(key.c_str(), 0)));
}

void GameProgress::completeLevel(World world, int level, int stars)
{
    if (level < 1 || level > LevelData::LEVEL_COUNT ||
        stars < 1 || stars > 3 || !isWorldUnlocked(world) ||
        level > getUnlockedLevel(world))
        return;

    auto save = UserDefault::getInstance();
    std::string starsKey = worldKey(world, "stars_" + std::to_string(level));
    if (stars > getStars(world, level))
        save->setIntegerForKey(starsKey.c_str(), stars);

    if (level == getUnlockedLevel(world) && level < LevelData::LEVEL_COUNT)
    {
        std::string unlockedKey = worldKey(world, "unlocked");
        save->setIntegerForKey(unlockedKey.c_str(), level + 1);
    }

    save->flush();
}

// Обидва світи можна пройти в будь-якому порядку.
// Нуль зірок означає, що рівень ще не завершений.
bool GameProgress::isGameCompleted()
{
    for (World world : { World::Garden, World::Dungeon })
        for (int level = 1; level <= LevelData::LEVEL_COUNT; ++level)
            if (getStars(world, level) == 0)
                return false;
    return true;
}

int GameProgress::completedLevels(World world)
{
    int count = 0;
    for (int level = 1; level <= LevelData::LEVEL_COUNT; ++level)
        if (getStars(world, level) > 0) ++count;
    return count;
}

int GameProgress::totalStars(World world)
{
    int count = 0;
    for (int level = 1; level <= LevelData::LEVEL_COUNT; ++level)
        count += getStars(world, level);
    return count;
}

int GameProgress::bestResult(World world, int level)
{
    return UserDefault::getInstance()->getIntegerForKey(
        worldKey(world, "best_" + std::to_string(level)).c_str(), 0);
}

void GameProgress::recordResult(World world, int level, int moves)
{
    int best = bestResult(world, level);
    if (moves > 0 && (best == 0 || moves < best))
    {
        auto save = UserDefault::getInstance();
        save->setIntegerForKey(worldKey(world, "best_" + std::to_string(level)).c_str(), moves);
        save->flush();
    }
}

void GameProgress::reset()
{
    auto save = UserDefault::getInstance();

    for (World world : { World::Garden, World::Dungeon })
    {
        save->deleteValueForKey(worldKey(world, "attempt").c_str());
        save->setIntegerForKey(worldKey(world, "current").c_str(), 1);
        save->setIntegerForKey(worldKey(world, "unlocked").c_str(), 1);
        for (int level = 1; level <= LevelData::LEVEL_COUNT; ++level)
        {
            std::string key = worldKey(world, "stars_" + std::to_string(level));
            save->deleteValueForKey(key.c_str());
            save->deleteValueForKey(worldKey(world, "best_" + std::to_string(level)).c_str());
        }
    }

    save->setIntegerForKey("rk_current_world", 0);
    save->flush();
}

bool GameProgress::hasCharacter()
{
    return !UserDefault::getInstance()
        ->getStringForKey("selectedCharacter", "").empty();
}

std::string GameProgress::getCharacter()
{
    std::string character = UserDefault::getInstance()
        ->getStringForKey("selectedCharacter", "Lumi");
    return character == "Lio" ? "Lio" : "Lumi";
}

void GameProgress::setCharacter(const std::string& character)
{
    if (character != "Lumi" && character != "Lio")
        return;
    auto save = UserDefault::getInstance();
    save->setStringForKey("selectedCharacter", character);
    save->flush();
}
