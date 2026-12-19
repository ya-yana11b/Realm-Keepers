#pragma once

// Кожен світ має власні 10 головоломок, але спільні правила Sokoban.
enum class World
{
    Garden = 0,
    Dungeon = 1
};

class LevelData
{
public:
    static const int ROWS = 7;
    static const int COLS = 8;
    static const int LEVEL_COUNT = 10; // Рівнів у КОЖНОМУ світі.
    static const int WORLD_COUNT = 2;

    // P - гравець; R/B/Y/V - рухомі об'єкти; r/b/y/v - відповідні цілі.
    // . - вільна клітинка; #/X/T/L/F/C - нерухомі перешкоди.
    static const char* getRow(World world, int level, int row);
    static int getBestMoves(World world, int level);
    static const char* getWorldName(World world);

};
