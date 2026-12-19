#pragma once

#include "cocos2d.h"
#include "../Game/LevelData.h"
#include <string>

// Кнопки гри, лічильник ходів і вікно перемоги.
class GameUI : public cocos2d::Node
{
public:
    CREATE_FUNC(GameUI);
    bool init() override;

    void createHUD(const cocos2d::Vec2& position, int level, int totalLevels,
                   const cocos2d::ccMenuCallback& onUndo,
                   const cocos2d::ccMenuCallback& onRestart,
                   const cocos2d::ccMenuCallback& onPause,
                   const cocos2d::ccMenuCallback& onMenu,
                   const cocos2d::ccMenuCallback& onLevels);

    void setMoveCount(int moves);
    void showPause(const cocos2d::ccMenuCallback& onResume,
                   const cocos2d::ccMenuCallback& onRestart,
                   const cocos2d::ccMenuCallback& onMenu);
    void hidePause();
    // Попередження, якщо насінина потрапила у безвихідне місце.
    void showDeadlock(const cocos2d::ccMenuCallback& onUndo,
                      const cocos2d::ccMenuCallback& onRestart);
    void hideDeadlock();

    void showVictory(int moves, int bestResult, int stars, bool hasNextLevel,
                     const cocos2d::ccMenuCallback& onRestart,
                     const cocos2d::ccMenuCallback& onNextLevel,
                     const cocos2d::ccMenuCallback& onMenu,
                     const cocos2d::ccMenuCallback& onLevels,
                     const std::string& character,
                     bool newWorldUnlocked,
                     const cocos2d::ccMenuCallback& onOpenPortal,
                     const cocos2d::ccMenuCallback& onWorldEnding);

    // Заставка, що з'являється один раз після першого проходження Garden 4.
    void showPortalUnlock(const cocos2d::ccMenuCallback& onExploreDungeon,
                          const cocos2d::ccMenuCallback& onContinueGarden);

    // Сюжетне завершення після десятого рівня відповідного світу.
    void showWorldEnding(World world,
                         const cocos2d::ccMenuCallback& onChooseRealm,
                         const cocos2d::ccMenuCallback& onMainMenu,
                         const cocos2d::ccMenuCallback& onFinalEnding = nullptr);

    // Спільний фінальний екран для рівня 10 і повторного перегляду з меню.
    // Повертає шар, щоб його можна було закрити з головного меню.
    static cocos2d::Node* showFinalEnding(
        cocos2d::Node* parent,
        const cocos2d::ccMenuCallback& onChooseRealm,
        const cocos2d::ccMenuCallback& onMainMenu);

private:
    cocos2d::Label* movesLabel = nullptr;
    cocos2d::Menu* hudMenu = nullptr;
    cocos2d::Node* pauseLayer = nullptr;
    cocos2d::Node* deadlockLayer = nullptr;
    cocos2d::Node* victoryLayer = nullptr;
    cocos2d::Node* portalLayer = nullptr;
    cocos2d::Node* endingLayer = nullptr;

    // Створюємо затемнення та універсальну панель для діалогів.
    cocos2d::Node* createWindow(cocos2d::Node*& layer,
                                float panelScale, unsigned char opacity);
    void closeWindow(cocos2d::Node*& layer);
};
