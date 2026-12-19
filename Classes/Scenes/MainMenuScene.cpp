#include "MainMenuScene.h"
#include "GameScene.h"
#include "LevelSelectScene.h"
#include "../Game/GameProgress.h"
#include "../UI/UIStyle.h"
#include "../UI/GameUI.h"
#include "../Audio/SoundManager.h"
#include <string>

USING_NS_CC;


Scene* MainMenuScene::createScene()
{
    return MainMenuScene::create();
}

bool MainMenuScene::init()
{
    if (!Scene::init())
        return false;

    // Для головного меню використовується спокійна музика Garden.
    SoundManager::playMusic(World::Garden);

    auto size = Director::getInstance()->getVisibleSize();
    auto origin = Director::getInstance()->getVisibleOrigin();
    Vec2 center(origin.x + size.width / 2, origin.y + size.height / 2);

    // Фон головного меню.
    auto background = Sprite::create("UI/MainMenu/main_menu_background.png");
    background->setContentSize(size);
    background->setPosition(center);
    addChild(background, -1);

    // Логотип розташований над кнопками.
    auto logo = Sprite::create("UI/MainMenu/game_logo.png");
    logo->setScale(0.30f);
    logo->setPosition(center + Vec2(0, 345));
    addChild(logo);

    // Основні дії: одна головна кнопка, дві пари і вихід унизу.
    auto play = UIStyle::button("Continue",
        CC_CALLBACK_1(MainMenuScene::continueGame, this), 0.19f, 170);
    auto newGame = UIStyle::button("New Game",
        CC_CALLBACK_1(MainMenuScene::newGame, this), 0.19f, 170);
    auto levels = UIStyle::button("Level Select",
        CC_CALLBACK_1(MainMenuScene::openLevels, this), 0.19f, 170);
    auto help = UIStyle::button("How to Play",
        CC_CALLBACK_1(MainMenuScene::openHowToPlay, this), 0.19f, 170);
    auto settings = UIStyle::button("Settings",
        CC_CALLBACK_1(MainMenuScene::openSettings, this), 0.19f, 170);
    auto exit = UIStyle::button("Exit Game",
        CC_CALLBACK_1(MainMenuScene::exitGame, this), 0.15f, 170);

    play->setPosition(Vec2(0, 100));
    newGame->setPosition(Vec2(-250, -85));
    levels->setPosition(Vec2(250, -85));
    help->setPosition(Vec2(-250, -263));
    settings->setPosition(Vec2(250, -263));
    exit->setPosition(Vec2(0, -415));

    mainMenu = Menu::create(
        play, newGame, levels, help, settings, exit, nullptr
    );
    // Після 20 рівнів фінал можна переглянути ще раз без скидання прогресу.
    if (GameProgress::isGameCompleted())
    {
        auto ending = UIStyle::button("View Ending",
            CC_CALLBACK_1(MainMenuScene::openFinalEnding, this), 0.15f, 166);
        ending->setPosition(Vec2(-185, -415));
        exit->setPosition(Vec2(185, -415));
        mainMenu->addChild(ending);
    }
    mainMenu->setPosition(center);
    addChild(mainMenu);

    return true;
}

void MainMenuScene::continueGame(Ref* sender)
{
    // Після оновлення гри дозволяємо вибрати героя без втрати прогресу.
    if (!GameProgress::hasCharacter())
    {
        showCharacterSelectPopup(true, false);
        return;
    }

    Director::getInstance()->replaceScene(
        TransitionFade::create(0.45f, GameScene::createScene())
    );
}

void MainMenuScene::openLevels(Ref* sender)
{
    Director::getInstance()->replaceScene(
        TransitionFade::create(0.45f, LevelSelectScene::createScene())
    );
}

void MainMenuScene::openFinalEnding(Ref* sender)
{
    if (finalOverlay || !GameProgress::isGameCompleted())
        return;

    mainMenu->setEnabled(false);
    finalOverlay = GameUI::showFinalEnding(
        this,
        CC_CALLBACK_1(MainMenuScene::openLevels, this),
        CC_CALLBACK_1(MainMenuScene::closeFinalEnding, this)
    );
    if (!finalOverlay)
        mainMenu->setEnabled(true);
}

void MainMenuScene::closeFinalEnding(Ref* sender)
{
    if (finalOverlay)
    {
        finalOverlay->removeFromParent();
        finalOverlay = nullptr;
    }
    mainMenu->setEnabled(true);
}

void MainMenuScene::exitGame(Ref* sender)
{
    Director::getInstance()->end();
}

Node* MainMenuScene::createPopup(float panelScale)
{
    if (popup)
        return nullptr;

    mainMenu->setEnabled(false);

    auto size = Director::getInstance()->getVisibleSize();
    auto origin = Director::getInstance()->getVisibleOrigin();

    // Затемнюємо основне меню та відкриваємо дерев'яну панель.
    auto shade = LayerColor::create(
        Color4B(15, 25, 20, 165), size.width, size.height
    );
    shade->setPosition(origin);
    addChild(shade, 10);
    popup = shade;

    auto window = Node::create();
    window->setPosition(Vec2(size.width / 2, size.height / 2));
    shade->addChild(window);

    auto panel = Sprite::create("UI/Panels/panel_universal.png");
    panel->setScale(panelScale);
    window->addChild(panel);

    return window;
}

void MainMenuScene::closePopup(Ref* sender)
{
    if (!popup)
        return;

    // Прибираємо панель і знову дозволяємо натискати головне меню.
    popup->removeFromParent();
    popup = nullptr;
    musicLabel = nullptr;
    soundLabel = nullptr;
    mainMenu->setEnabled(true);
}

// Одна й та сама кнопка повернення для Settings та How to Play.
void MainMenuScene::addBackButton(Node* window)
{
    auto back = UIStyle::roundIcon("UI/Buttons/btn_back.png",
                              CC_CALLBACK_1(MainMenuScene::closePopup, this));
    // Larger Back button remains centered beneath the panel content.
    back->setPosition(Vec2(0, -310));

    auto menu = Menu::create(back, nullptr);
    menu->setPosition(Vec2::ZERO);
    window->addChild(menu);
}

void MainMenuScene::newGame(Ref* sender)
{
    showNewGamePopup();
}

void MainMenuScene::showNewGamePopup()
{
    auto window = createPopup(0.82f);
    if (!window)
        return;

    auto title = UIStyle::label("New Game", 46);
    title->setPosition(Vec2(0, 145));
    window->addChild(title);

    auto message = UIStyle::label(
        "Saved levels and stars will be deleted.\n"
        "Start again from Level 1?", 29, 650
    );
    message->setPosition(Vec2(0, 25));
    window->addChild(message);

    // Кнопки Start та Cancel у тому самому стилі, що й головне меню.
    auto yes = UIStyle::button("Start",
        CC_CALLBACK_1(MainMenuScene::confirmNewGame, this), 0.15f);
    auto no = UIStyle::button("Cancel",
        CC_CALLBACK_1(MainMenuScene::closePopup, this), 0.15f);
    yes->setPosition(Vec2(-170, -141));
    no->setPosition(Vec2(170, -141));

    auto menu = Menu::create(yes, no, nullptr);
    menu->setPosition(Vec2::ZERO);
    window->addChild(menu);
}

void MainMenuScene::confirmNewGame(Ref* sender)
{
    // Поки гравець не вибрав персонажа, прогрес не видаляємо.
    closePopup(nullptr);
    showCharacterSelectPopup(true, true);
}

void MainMenuScene::openCharacterSelect(Ref* sender)
{
    closePopup(nullptr);
    showCharacterSelectPopup(false, false);
}

void MainMenuScene::showCharacterSelectPopup(bool startGame, bool resetProgress)
{
    startAfterCharacterChoice = startGame;
    resetProgressAfterCharacterChoice = resetProgress;

    auto window = createPopup(0.96f);
    if (!window)
        return;

    auto title = UIStyle::label("CHOOSE YOUR GUARDIAN", 43);
    title->setPosition(Vec2(0, 166));
    window->addChild(title);

    auto note = UIStyle::label("Both heroes can play every level!", 26);
    note->setPosition(Vec2(0, 127));
    window->addChild(note);

    auto lumi = Sprite::create("Characters/Lumi/Idle/lumi_idle_down.png");
    auto lio = Sprite::create("Characters/Lio/Idle/lio_idle_down.png");

    if (lumi)
    {
        lumi->setScale(0.49f);
        lumi->setPosition(Vec2(-215, 5));
        window->addChild(lumi);
    }
    if (lio)
    {
        lio->setScale(0.49f);
        lio->setPosition(Vec2(215, 5));
        window->addChild(lio);
    }

    auto lumiName = UIStyle::label("LUMI", 36);
    lumiName->setPosition(Vec2(-215, -110));
    window->addChild(lumiName);

    auto lioName = UIStyle::label("LIO", 36);
    lioName->setPosition(Vec2(215, -110));
    window->addChild(lioName);

    auto chooseLumi = UIStyle::button("Select Lumi",
        [this](Ref*) { chooseCharacter("Lumi"); }, 0.16f, 170);
    auto chooseLio = UIStyle::button("Select Lio",
        [this](Ref*) { chooseCharacter("Lio"); }, 0.16f, 170);
    chooseLumi->setPosition(Vec2(-215, -190));
    chooseLio->setPosition(Vec2(215, -190));

    // Назад із налаштувань повертає в Settings; при New Game — в меню.
    auto back = UIStyle::roundIcon("UI/Buttons/btn_back.png",
        [this](Ref*)
        {
            bool returnToSettings = !startAfterCharacterChoice;
            closePopup(nullptr);
            if (returnToSettings)
                showSettingsPopup();
        });
    // Same size and position as Back in Settings and How to Play.
    back->setPosition(Vec2(0, -310));

    auto menu = Menu::create(chooseLumi, chooseLio, back, nullptr);
    menu->setPosition(Vec2::ZERO);
    window->addChild(menu);
}

void MainMenuScene::chooseCharacter(const std::string& character)
{
    GameProgress::setCharacter(character);

    if (resetProgressAfterCharacterChoice)
        GameProgress::reset();

    if (startAfterCharacterChoice)
    {
        // 1 — нова гра, 0 — продовжити наявну спробу.
        int level = resetProgressAfterCharacterChoice ? 1 : 0;
        Director::getInstance()->replaceScene(
            TransitionFade::create(0.45f, GameScene::createScene(level))
        );
    }
    else
    {
        closePopup(nullptr);
        showSettingsPopup();
    }
}

void MainMenuScene::openSettings(Ref* sender)
{
    showSettingsPopup();
}

void MainMenuScene::showSettingsPopup()
{
    // Порівняно зі старою версією вікно вище, а заголовок усередині пергаменту.
    auto window = createPopup(0.92f);
    if (!window)
        return;

    auto title = UIStyle::label("SETTINGS", 49);
    title->setPosition(Vec2(0, 164));
    window->addChild(title, 1);

    // Кнопки не перекривають одна одну. Значення зберігаються як раніше.
    auto music = UIStyle::button("",
        CC_CALLBACK_1(MainMenuScene::toggleMusic, this), 0.15f, 170, &musicLabel);
    auto sound = UIStyle::button("",
        CC_CALLBACK_1(MainMenuScene::toggleSound, this), 0.15f, 170, &soundLabel);
    updateSettingsLabels();
    auto hero = UIStyle::button("Hero: " + GameProgress::getCharacter(),
        CC_CALLBACK_1(MainMenuScene::openCharacterSelect, this), 0.15f, 170);

    music->setPosition(Vec2(0, 83));
    sound->setPosition(Vec2(0, -18));
    hero->setPosition(Vec2(0, -119));

    auto note = UIStyle::label("Settings are saved automatically", 23);
    note->setTextColor(Color4B(112, 71, 38, 255));
    note->setPosition(Vec2(0, -203));
    window->addChild(note, 1);

    auto menu = Menu::create(music, sound, hero, nullptr);
    menu->setPosition(Vec2::ZERO);
    window->addChild(menu, 2);
    addBackButton(window);
}

void MainMenuScene::updateSettingsLabels()
{
    if (musicLabel)
        musicLabel->setString(std::string("Music: ") +
            (SoundManager::musicEnabled() ? "On" : "Off"));

    if (soundLabel)
        soundLabel->setString(std::string("Sound: ") +
            (SoundManager::soundEnabled() ? "On" : "Off"));
}

void MainMenuScene::toggleMusic(Ref* sender)
{
    // Перемикач одразу змінює відтворення та збережене значення.
    SoundManager::setMusicEnabled(!SoundManager::musicEnabled());
    updateSettingsLabels();
}

void MainMenuScene::toggleSound(Ref* sender)
{
    bool enabled = !SoundManager::soundEnabled();
    SoundManager::setSoundEnabled(enabled);

    // При увімкненні відтворюємо тестовий клік.
    if (enabled)
        SoundManager::playClick();
    updateSettingsLabels();
}

void MainMenuScene::openHowToPlay(Ref* sender)
{
    showHowToPlayPopup();
}

void MainMenuScene::showHowToPlayPopup()
{
    // Велика рамка: усі написи всередині світлої області.
    auto window = createPopup(0.98f);
    if (!window)
        return;

    auto title = UIStyle::label("HOW TO PLAY", 48);
    title->setPosition(Vec2(0, 169));
    window->addChild(title, 1);

    auto intro = UIStyle::label("Restore magic across two enchanted realms!", 27, 790);
    intro->setPosition(Vec2(0, 105));
    window->addChild(intro, 1);

    auto heroes = UIStyle::label("Play as Lumi or Lio in either world.", 26, 790);
    heroes->setPosition(Vec2(0, 66));
    window->addChild(heroes, 1);

    auto mission = UIStyle::label("YOUR MISSION", 29);
    mission->setPosition(Vec2(0, 8));
    window->addChild(mission, 1);

    auto rules = UIStyle::label(
        "Push seeds or crystals onto matching targets.\n"
        "Objects can be pushed, but never pulled.", 26, 800);
    rules->setPosition(Vec2(0, -48));
    window->addChild(rules, 1);

    auto unlock = UIStyle::label(
        "Crystal Dungeon unlocks after Garden Level 4.", 24, 800);
    unlock->setPosition(Vec2(0, -109));
    window->addChild(unlock, 1);

    auto controlsTitle = UIStyle::label("CONTROLS", 29);
    controlsTitle->setPosition(Vec2(0, -157));
    window->addChild(controlsTitle, 1);

    auto controls = UIStyle::label(
        "Arrows / WASD  -  Move\n"
        "Z - Undo    R - Restart    P / Esc - Pause\n"
        "L - Levels    F11 - Fullscreen", 24, 810);
    controls->setPosition(Vec2(0, -214));
    window->addChild(controls, 1);

    addBackButton(window);
}
