#include "LevelData.h"

// Визначення констант для сумісності з C++11 (зокрема MSVC).
const int LevelData::ROWS;
const int LevelData::COLS;
const int LevelData::LEVEL_COUNT;
const int LevelData::WORLD_COUNT;

// Однакові позначення клітинок для обох світів.
// Графічне оформлення визначається World у GameScene.
// 10 окремих рівнів на світ (не однакові карти з іншим фоном).
static const char* const gardenLevels[LevelData::LEVEL_COUNT][LevelData::ROWS] =
{
    {  // Рівень 1
        "########",
        "#......#",
        "#...P..#",
        "#...R..#",
        "#......#",
        "#r...T.#",
        "########"
    },
    {  // Рівень 2
        "########",
        "#L.....#",
        "#r.....#",
        "#......#",
        "#P...R.#",
        "#......#",
        "########"
    },
    {  // Рівень 3
        "########",
        "#......#",
        "#..R...#",
        "#.F....#",
        "#.....r#",
        "#.....P#",
        "########"
    },
    {  // Рівень 4
        "########",
        "#......#",
        "#..C.r.#",
        "#....R.#",
        "#.XBb.P#",
        "#......#",
        "########"
    },
    {  // Рівень 5
        "########",
        "#...P.X#",
        "#......#",
        "#TB....#",
        "#.R..b.#",
        "#.r....#",
        "########"
    },
    {  // Рівень 6
        "########",
        "#.b....#",
        "#.RT...#",
        "#..BP..#",
        "#...Lr.#",
        "#......#",
        "########"
    },
    {  // Рівень 7
        "########",
        "#.L....#",
        "#y.YF..#",
        "#.B..R.#",
        "#..b...#",
        "#.CrP..#",
        "########"
    },
    {  // Рівень 8
        "########",
        "#yb....#",
        "#..F.B.#",
        "#P..Cr.#",
        "#.Y..R.#",
        "#.....X#",
        "########"
    },
    {  // Рівень 9
        "########",
        "#...C..#",
        "#Pr.yB.#",
        "#.X....#",
        "#..Y.R.#",
        "#..Tb..#",
        "########"
    },
    {  // Рівень 10
        "########",
        "#XP...T#",
        "#bv....#",
        "#..L.V.#",
        "#ByYR..#",
        "#..F.r.#",
        "########"
    }
};

static const char* const dungeonLevels[LevelData::LEVEL_COUNT][LevelData::ROWS] =
{
    {  // Рівень 1
        "########",
        "#.C.C..#",
        "#...C..#",
        "#.TB.yR#",
        "#.PbY..#",
        "#.....r#",
        "########"
    },
    {  // Рівень 2
        "########",
        "#Cb..B.#",
        "#.R....#",
        "#.X.T..#",
        "#.....P#",
        "#.....r#",
        "########"
    },
    {  // Рівень 3
        "########",
        "#FFL...#",
        "#F...YB#",
        "#PXRrXb#",
        "#......#",
        "#....yC#",
        "########"
    },
    {  // Рівень 4
        "########",
        "#..P.T.#",
        "#.Yy...#",
        "#T..X..#",
        "#.R...r#",
        "#b.B...#",
        "########"
    },
    {  // Рівень 5
        "########",
        "#..X.X.#",
        "#......#",
        "#.XP...#",
        "#.TFRTr#",
        "#..Bb..#",
        "########"
    },
    {  // Рівень 6
        "########",
        "#......#",
        "#yR.rb.#",
        "#.TVBL.#",
        "#.v..Y.#",
        "#P..F.C#",
        "########"
    },
    {  // Рівень 7
        "########",
        "#......#",
        "#.B.rV.#",
        "#.R.LFv#",
        "#.C....#",
        "#XbPyY.#",
        "########"
    },
    {  // Рівень 8
        "########",
        "#FP..b.#",
        "#rCY.B.#",
        "#v.R.X.#",
        "#.VT..L#",
        "#y.....#",
        "########"
    },
    {  // Рівень 9
        "########",
        "#.C....#",
        "#bXT.B.#",
        "#....Pv#",
        "#yYRLV.#",
        "#r....F#",
        "########"
    },
    {  // Рівень 10
        "########",
        "#...PC.#",
        "#.Y.TXy#",
        "#r.....#",
        "#.RLBVv#",
        "#F....b#",
        "########"
    }
};

// Кількість ходів для оцінювання зірками.
// Для початкових 15 карт збережено попередні еталони;
// п'ять нових карт Dungeon 1-5 перевірено пошуком розв'язку.
static const int gardenBest[LevelData::LEVEL_COUNT] =
{ 9, 13, 16, 21, 27, 31, 35, 38, 43, 44 };
static const int dungeonBest[LevelData::LEVEL_COUNT] =
{ 21, 22, 30, 32, 34, 46, 55, 56, 55, 57 };

const char* LevelData::getRow(World world, int level, int row)
{
    if (level < 1 || level > LEVEL_COUNT || row < 0 || row >= ROWS)
        return "########";
    return world == World::Dungeon
        ? dungeonLevels[level - 1][row]
        : gardenLevels[level - 1][row];
}

int LevelData::getBestMoves(World world, int level)
{
    if (level < 1 || level > LEVEL_COUNT)
        return 0;
    return world == World::Dungeon
        ? dungeonBest[level - 1]
        : gardenBest[level - 1];
}

const char* LevelData::getWorldName(World world)
{
    return world == World::Dungeon ? "Crystal Dungeon" : "Enchanted Garden";
}

