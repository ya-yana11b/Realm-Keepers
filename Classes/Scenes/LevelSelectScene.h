#pragma once

#include "cocos2d.h"
#include "../Game/LevelData.h"

// Спочатку вибір світу, потім 10 рівнів цього світу.
class LevelSelectScene : public cocos2d::Scene
{
public:
    // Відкрити вибір світів; fromGame визначає дію кнопки «Назад».
    static cocos2d::Scene* createScene(bool fromGame = false);
    // Відкрити рівні конкретного світу.
    static cocos2d::Scene* createScene(World world, bool fromGame = false);
    bool init() override;
    CREATE_FUNC(LevelSelectScene);

private:
    bool openedFromGame = false;
    bool showingLevels = false;
    World selectedWorld = World::Garden;

    bool initWithScreen(bool fromGame, bool levels, World world);
    void showWorldChoice(cocos2d::Node* content, cocos2d::Menu* menu);
    void showLevelChoice(cocos2d::Node* content, cocos2d::Menu* menu);
    void chooseWorld(World world);
    void openLevel(int level);
    void goBack(cocos2d::Ref* sender);
    void goHome(cocos2d::Ref* sender);
};
