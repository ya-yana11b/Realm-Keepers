#pragma once

#include "cocos2d.h"
#include "../Game/LevelData.h"
#include <string>
#include <vector>

class GameUI;

// Відображення рівня, рух обраного персонажа та анімації.
class GameScene : public cocos2d::Scene
{
public:
    // level = 0: продовжити з останнього рівня.
    static cocos2d::Scene* createScene(int level = 0);
    static cocos2d::Scene* createScene(World world, int level);
    bool initWithLevel(World world, int level, bool resume);

private:
    static const int TILE_SIZE = 120;
    // PNG characters: 384x384, with a visible figure about 320px high.
    // 130px for the full image gives a visible character about 108px tall
    // on a 120px tile, for both Lumi and Lio without stretching.
    static const int PLAYER_SIZE = 130;
    // Одна тривалість кроку для персонажа, предмета та кадрів ходьби.
    static constexpr float MOVE_DURATION = 0.40f;
    static constexpr float PUSH_WINDUP = 0.16f;

    // Дані одного ходу для Undo.
    struct Move
    {
        int row;
        int col;
        int rowChange;
        int colChange;
        bool pushed;
        std::string previousFacing;
    };

    char field[LevelData::ROWS][LevelData::COLS] = {};
    char objects[LevelData::ROWS][LevelData::COLS] = {};
    cocos2d::Sprite* objectSprites[LevelData::ROWS][LevelData::COLS] = {};

    World world = World::Garden;
    int levelNumber = 1;
    int playerRow = 0;
    int playerCol = 0;
    bool isMoving = false;
    bool isPaused = false;
    bool levelComplete = false;
    bool isStuck = false;
    std::string facing = "down";
    std::string characterName = "Lumi";
    std::vector<Move> history;

    // Остання затиснута клавіша руху та пауза між кроками.
    cocos2d::EventKeyboard::KeyCode heldKey =
        cocos2d::EventKeyboard::KeyCode::KEY_NONE;
    float repeatTimer = 0.0f;
    static constexpr float REPEAT_DELAY = 0.15f;

    cocos2d::Vec2 fieldOrigin;
    cocos2d::Sprite* player = nullptr;
    GameUI* gameUI = nullptr;

    void loadLevel();
    void saveAttempt();
    void restoreAttempt();
    void drawLevel();
    void finishMove();

    // Окремі дії зі спрайтами: рух, розквітання та повернення при Undo.
    void moveObject(int rowChange, int colChange);
    void activateObject(int row, int col, char color);
    void animatePlayer(int oldRow, int oldCol, int rowChange, int colChange,
                       bool pushed, const std::string& direction);
    void undoObject(const Move& last);
    cocos2d::Animation* createMoveAnimation(
        const std::string& direction, bool pushed);

    cocos2d::Vec2 cellPosition(int row, int col) const;
    cocos2d::Sprite* addImage(const std::string& path, int row, int col, float size);
    void changeImage(cocos2d::Sprite* sprite, const std::string& path);
    std::string objectPath(char color, const std::string& filename) const;
    std::string characterPath(const std::string& folder,
                              const std::string& filename) const;

    void update(float dt) override;
    void moveByKey(cocos2d::EventKeyboard::KeyCode key);
    void movePlayer(int rowChange, int colChange, const std::string& direction);
    void undoMove(cocos2d::Ref* sender);
    void pauseGame(cocos2d::Ref* sender);
    void restartLevel(cocos2d::Ref* sender);
    void nextLevel(cocos2d::Ref* sender);
    void openPortal(cocos2d::Ref* sender);
    void exploreDungeon(cocos2d::Ref* sender);
    void openWorldEnding(cocos2d::Ref* sender);
    void openFinalEnding(cocos2d::Ref* sender);
    void openRealmSelection(cocos2d::Ref* sender);
    void openMenu(cocos2d::Ref* sender);
    void openLevels(cocos2d::Ref* sender);
    void onKeyPressed(cocos2d::EventKeyboard::KeyCode key, cocos2d::Event* event);
    void onKeyReleased(cocos2d::EventKeyboard::KeyCode key, cocos2d::Event* event);
};
