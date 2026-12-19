#pragma once

#include "LevelData.h"

// Правила руху об’єктів і перевірка перемоги.
class GameLogic
{
public:
    static bool move(
        const char field[LevelData::ROWS][LevelData::COLS],
        char objects[LevelData::ROWS][LevelData::COLS],
        int& playerRow, int& playerCol,
        int rowChange, int colChange,
        bool& pushed);

    static bool isWin(
        const char field[LevelData::ROWS][LevelData::COLS],
        const char objects[LevelData::ROWS][LevelData::COLS]);

    // Виявляємо гарантоване блокування об’єктіви стінами та перешкодами.
    // Взаємне блокування кількох об’єктів не завжди визначається.
    static bool isDeadlock(
        const char field[LevelData::ROWS][LevelData::COLS],
        const char objects[LevelData::ROWS][LevelData::COLS]);

    // Яка цілейа підходить цій об’єктіві.
    static char matchingTarget(char object);
};
