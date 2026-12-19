#include "GameLogic.h"
#include <queue>
#include <utility>

// Ходити можна по траві та цілях. Перешкоди непрохідні.
static bool isWalkable(char cell)
{
    return cell == '.' || cell == 'r' || cell == 'b' ||
           cell == 'y' || cell == 'v';
}

char GameLogic::matchingTarget(char object)
{
    if (object == 'R') return 'r';
    if (object == 'B') return 'b';
    if (object == 'Y') return 'y';
    if (object == 'V') return 'v';
    return '.';
}

bool GameLogic::move(
    const char field[LevelData::ROWS][LevelData::COLS],
    char objects[LevelData::ROWS][LevelData::COLS],
    int& playerRow, int& playerCol,
    int rowChange, int colChange,
    bool& pushed)
{
    pushed = false;

    int row = playerRow + rowChange;
    int col = playerCol + colChange;

    // Не можна виходити за поле або заходити на перешкоди.
    if (row < 0 || row >= LevelData::ROWS ||
        col < 0 || col >= LevelData::COLS ||
        !isWalkable(field[row][col]))
        return false;

    // Якщо попереду об’єктіва, перевіряємо місце за нею.
    if (objects[row][col] != '.')
    {
        int nextRow = row + rowChange;
        int nextCol = col + colChange;

        if (nextRow < 0 || nextRow >= LevelData::ROWS ||
            nextCol < 0 || nextCol >= LevelData::COLS ||
            !isWalkable(field[nextRow][nextCol]) ||
            objects[nextRow][nextCol] != '.')
            return false;

        // Переносимо об’єктіву, зберігаючи її колір.
        objects[nextRow][nextCol] = objects[row][col];
        objects[row][col] = '.';
        pushed = true;
    }

    playerRow = row;
    playerCol = col;
    return true;
}

bool GameLogic::isWin(
    const char field[LevelData::ROWS][LevelData::COLS],
    const char objects[LevelData::ROWS][LevelData::COLS])
{
    bool found = false;

    for (int row = 0; row < LevelData::ROWS; row++)
    {
        for (int col = 0; col < LevelData::COLS; col++)
        {
            char cell = field[row][col];

            if (cell == 'r' || cell == 'b' ||
                cell == 'y' || cell == 'v')
            {
                found = true;

                // Колір об’єктіви повинен збігатися з кольором цілі.
                if (matchingTarget(objects[row][col]) != cell)
                    return false;
            }
        }
    }

    return found;
}

// Об'єкт перебував на попередній клітинці,
// а персонаж мав стояти ще на одну клітинку позаду нього.
static bool canReachTarget(
    const char field[LevelData::ROWS][LevelData::COLS],
    int objectRow, int objectCol, char target)
{
    bool visited[LevelData::ROWS][LevelData::COLS] = {};
    std::queue<std::pair<int, int>> cells;

    // Починаємо пошук з усіх цілей потрібного кольору.
    for (int row = 0; row < LevelData::ROWS; row++)
    {
        for (int col = 0; col < LevelData::COLS; col++)
        {
            if (field[row][col] == target)
            {
                visited[row][col] = true;
                cells.push({ row, col });
            }
        }
    }

    const int dr[4] = { -1, 1, 0, 0 };
    const int dc[4] = { 0, 0, -1, 1 };

    while (!cells.empty())
    {
        int row = cells.front().first;
        int col = cells.front().second;
        cells.pop();

        for (int i = 0; i < 4; i++)
        {
            // Насінина стояла на попередній клітинці,
            // а персонаж мав стояти ще на одну клітинку позаду неї.
            int prevRow = row - dr[i];
            int prevCol = col - dc[i];
            int playerRow = prevRow - dr[i];
            int playerCol = prevCol - dc[i];

            if (prevRow < 0 || prevRow >= LevelData::ROWS ||
                prevCol < 0 || prevCol >= LevelData::COLS ||
                playerRow < 0 || playerRow >= LevelData::ROWS ||
                playerCol < 0 || playerCol >= LevelData::COLS)
                continue;

            if (!isWalkable(field[prevRow][prevCol]) ||
                !isWalkable(field[playerRow][playerCol]) ||
                visited[prevRow][prevCol])
                continue;

            visited[prevRow][prevCol] = true;
            cells.push({ prevRow, prevCol });
        }
    }

    return visited[objectRow][objectCol];
}

bool GameLogic::isDeadlock(
    const char field[LevelData::ROWS][LevelData::COLS],
    const char objects[LevelData::ROWS][LevelData::COLS])
{
    for (int row = 0; row < LevelData::ROWS; row++)
    {
        for (int col = 0; col < LevelData::COLS; col++)
        {
            char object = objects[row][col];

            if (object != '.' && !canReachTarget(
                field, row, col, matchingTarget(object)))
                return true;
        }
    }

    return false;
}
