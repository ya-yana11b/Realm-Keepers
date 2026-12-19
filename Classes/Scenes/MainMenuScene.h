#pragma once

#include "cocos2d.h"
#include <string>

// Головне меню, налаштування та правила гри.
class MainMenuScene : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();
    bool init() override;
    CREATE_FUNC(MainMenuScene);

private:
    cocos2d::Menu* mainMenu = nullptr;
    cocos2d::Node* popup = nullptr;
    cocos2d::Node* finalOverlay = nullptr;
    cocos2d::Label* musicLabel = nullptr;
    cocos2d::Label* soundLabel = nullptr;
    bool startAfterCharacterChoice = false;
    bool resetProgressAfterCharacterChoice = false;

    void continueGame(cocos2d::Ref* sender);
    void newGame(cocos2d::Ref* sender);
    void confirmNewGame(cocos2d::Ref* sender);
    void openLevels(cocos2d::Ref* sender);
    void openFinalEnding(cocos2d::Ref* sender);
    void closeFinalEnding(cocos2d::Ref* sender);
    void openHowToPlay(cocos2d::Ref* sender);
    void openSettings(cocos2d::Ref* sender);
    void exitGame(cocos2d::Ref* sender);

    // Вікна поверх головного меню.
    cocos2d::Node* createPopup(float panelScale = 0.82f);
    void closePopup(cocos2d::Ref* sender);
    void addBackButton(cocos2d::Node* window);
    void showNewGamePopup();
    void showCharacterSelectPopup(bool startGame, bool resetProgress);
    void openCharacterSelect(cocos2d::Ref* sender);
    void chooseCharacter(const std::string& character);
    void showSettingsPopup();
    void showHowToPlayPopup();

    // Збереження налаштувань звуку.
    void toggleMusic(cocos2d::Ref* sender);
    void toggleSound(cocos2d::Ref* sender);
    void updateSettingsLabels();
};
