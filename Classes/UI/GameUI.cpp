#include "GameUI.h"
#include "../Game/GameProgress.h"
#include "UIStyle.h"
#include <string>
#include <algorithm>

USING_NS_CC;

namespace
{
    // Title position is passed in the coordinates of the popup window.
    // The crest on panel_universal.png occupies the topmost part of the frame,
    // so all titles are deliberately placed lower, on the parchment.
    Label* popupHeading(Node* window, const std::string& text,
                        int fontSize, float y, int width = 0)
    {
        auto title = UIStyle::label(text, fontSize, width);
        title->setTextColor(Color4B(83, 44, 22, 255));
        title->setPosition(Vec2(0, y));
        window->addChild(title, 4);
        return title;
    }
}

bool GameUI::init()
{
    return Node::init();
}

void GameUI::createHUD(const Vec2& position, int level, int totalLevels,
                       const ccMenuCallback& onUndo,
                       const ccMenuCallback& onRestart,
                       const ccMenuCallback& onPause,
                       const ccMenuCallback& onMenu,
                       const ccMenuCallback& onLevels)
{
    auto levelPanel = Sprite::create("UI/MainMenu/btn_blank.png");
    levelPanel->setScale(0.15f);
    levelPanel->setPosition(position + Vec2(0, 120));
    addChild(levelPanel);

    auto levelText = UIStyle::label("Level " + std::to_string(level) + " / "
                              + std::to_string(totalLevels), 32);
    levelText->setPosition(position + Vec2(0, 120));
    addChild(levelText, 1);

    auto movesPanel = Sprite::create("UI/Game/moves_panel_empty.png");
    movesPanel->setScale(0.62f);
    movesPanel->setPosition(position);
    addChild(movesPanel);

    movesLabel = UIStyle::label("Moves: 0", 33);
    movesLabel->setPosition(position + Vec2(37, 0));
    addChild(movesLabel, 1);

    auto makeButton = [position](const std::string& image,
                                 const ccMenuCallback& action, float dx, float dy)
    {
        auto button = UIStyle::roundIcon(image, action);
        button->setPosition(position + Vec2(dx, dy));
        return button;
    };

    auto undo = makeButton("UI/Buttons/btn_undo.png", onUndo, -104, -155);
    auto restart = makeButton("UI/Buttons/btn_restart.png", onRestart, 0, -155);
    auto pause = makeButton("UI/Buttons/btn_pause.png", onPause, 104, -155);
    auto home = makeButton("UI/Buttons/btn_menu.png", onMenu, -70, -280);
    auto levels = makeButton("UI/Buttons/btn_levels.png", onLevels, 70, -280);

    hudMenu = Menu::create(undo, restart, pause, home, levels, nullptr);
    hudMenu->setPosition(Vec2::ZERO);
    addChild(hudMenu, 2);
}

void GameUI::setMoveCount(int moves)
{
    if (movesLabel)
        movesLabel->setString("Moves: " + std::to_string(moves));
}

Node* GameUI::createWindow(Node*& layer, float panelScale, unsigned char opacity)
{
    if (layer)
        return nullptr;

    hudMenu->setEnabled(false);
    auto size = Director::getInstance()->getVisibleSize();
    auto origin = Director::getInstance()->getVisibleOrigin();

    auto shade = LayerColor::create(Color4B(15, 25, 20, opacity),
                                    size.width, size.height);
    shade->setPosition(origin);
    addChild(shade, 100);
    layer = shade;

    auto window = Node::create();
    window->setPosition(Vec2(size.width / 2, size.height / 2));
    shade->addChild(window);

    auto panel = Sprite::create("UI/Panels/panel_universal.png");
    panel->setScale(panelScale);
    window->addChild(panel);
    return window;
}

void GameUI::closeWindow(Node*& layer)
{
    if (!layer)
        return;

    layer->removeFromParent();
    layer = nullptr;
    hudMenu->setEnabled(true);
}

void GameUI::showPause(const ccMenuCallback& onResume,
                       const ccMenuCallback& onRestart,
                       const ccMenuCallback& onMenu)
{
    auto window = createWindow(pauseLayer, 0.84f, 175);
    if (!window)
        return;

    popupHeading(window, "PAUSED", 46, 126);

    auto description = UIStyle::label("Your adventure is waiting.", 25, 660);
    description->setPosition(Vec2(0, 74));
    window->addChild(description, 4);

    // All three buttons stay entirely on the parchment.
    auto resume = UIStyle::button("Resume", onResume, 0.128f, 185);
    auto restart = UIStyle::button("Restart", onRestart, 0.128f, 185);
    auto menuButton = UIStyle::button("Main Menu", onMenu, 0.128f, 185);

    resume->setPosition(Vec2(0, 6));
    restart->setPosition(Vec2(0, -84));
    menuButton->setPosition(Vec2(0, -174));

    auto buttons = Menu::create(resume, restart, menuButton, nullptr);
    buttons->setPosition(Vec2::ZERO);
    window->addChild(buttons, 5);
}

void GameUI::hidePause()
{
    closeWindow(pauseLayer);
}

void GameUI::showDeadlock(const ccMenuCallback& onUndo,
                          const ccMenuCallback& onRestart)
{
    auto window = createWindow(deadlockLayer, 0.84f, 185);
    if (!window)
        return;

    popupHeading(window, "OBJECT STUCK!", 44, 125);

    auto message = UIStyle::label(
        "This object cannot reach\nits matching target.", 28, 690);
    message->setPosition(Vec2(0, 37));
    window->addChild(message, 4);

    auto hint = UIStyle::label("Undo your last move or restart the level.", 24, 720);
    hint->setPosition(Vec2(0, -49));
    window->addChild(hint, 4);

    // The two choices share a horizontal row, away from the bottom crest.
    auto undo = UIStyle::button("Undo", onUndo, 0.138f, 180);
    auto restart = UIStyle::button("Restart", onRestart, 0.138f, 180);
    undo->setPosition(Vec2(-178, -148));
    restart->setPosition(Vec2(178, -148));

    auto buttons = Menu::create(undo, restart, nullptr);
    buttons->setPosition(Vec2::ZERO);
    window->addChild(buttons, 5);
}

void GameUI::hideDeadlock()
{
    closeWindow(deadlockLayer);
}

void GameUI::showVictory(int moves, int bestResult, int stars, bool hasNextLevel,
                         const ccMenuCallback& onRestart,
                         const ccMenuCallback& onNextLevel,
                         const ccMenuCallback& onMenu,
                         const ccMenuCallback& onLevels,
                         const std::string& character,
                         bool newWorldUnlocked,
                         const ccMenuCallback& onOpenPortal,
                         const ccMenuCallback& onWorldEnding)
{
    auto window = createWindow(victoryLayer, 1.08f, 185);
    if (!window)
        return;

    popupHeading(window, "LEVEL COMPLETE!", 48, 162);

    for (int i = 0; i < 3; ++i)
    {
        std::string image = i < stars
            ? "UI/LevelSelect/star_gold.png"
            : "UI/LevelSelect/star_empty.png";
        auto star = Sprite::create(image);
        if (star)
        {
            star->setScale(0.37f);
            star->setPosition(Vec2((i - 1) * 98, 97));
            window->addChild(star, 3);
        }
    }

    const std::string hero = character == "Lio" ? "Lio" : "Lumi";
    const std::string prefix = hero == "Lio" ? "lio" : "lumi";
    const std::string winPath = "Characters/" + hero + "/Emotions/" + prefix + "_win_";

    auto portrait = Sprite::create(winPath + "1.png");
    if (portrait)
    {
        // The source sprite sizes differ between the heroes.
        portrait->setScale(185.0f / portrait->getContentSize().width);
        portrait->setPosition(Vec2(0, -4));
        window->addChild(portrait, 3);

        auto animation = Animation::create();
        animation->setDelayPerUnit(0.28f);
        for (int i = 1; i <= 3; ++i)
            animation->addSpriteFrameWithFile(winPath + std::to_string(i) + ".png");
        portrait->runAction(RepeatForever::create(Animate::create(animation)));
    }

    auto result = UIStyle::label("Moves: " + std::to_string(moves) + "   Best: " + std::to_string(bestResult), 30);
    result->setPosition(Vec2(0, -112));
    window->addChild(result, 4);

    if (newWorldUnlocked)
    {
        auto unlocked = UIStyle::label("A NEW REALM AWAITS!", 27, 670);
        unlocked->setTextColor(Color4B(106, 57, 132, 255));
        unlocked->setPosition(Vec2(0, -141));
        window->addChild(unlocked, 4);

        auto portal = UIStyle::button("Open Portal", onOpenPortal, 0.127f, 186);
        portal->setPosition(Vec2(0, -201));
        auto portalMenu = Menu::create(portal, nullptr);
        portalMenu->setPosition(Vec2::ZERO);
        window->addChild(portalMenu, 5);
    }
    else if (hasNextLevel)
    {
        // Одна помітна кнопка замість стрілки та окремого напису.
        // Так нижній ряд кнопок не перетинається з головною дією.
        auto next = UIStyle::button("Next Level", onNextLevel, 0.127f, 186);
        next->setPosition(Vec2(0, -193));
        auto nextMenu = Menu::create(next, nullptr);
        nextMenu->setPosition(Vec2::ZERO);
        window->addChild(nextMenu, 5);
    }
    else
    {
        auto ending = UIStyle::button("View Ending", onWorldEnding, 0.127f, 186);
        ending->setPosition(Vec2(0, -193));
        auto endingMenu = Menu::create(ending, nullptr);
        endingMenu->setPosition(Vec2::ZERO);
        window->addChild(endingMenu, 5);
    }

    // These three secondary controls form the same footer for all victories.
    auto home = UIStyle::button("Menu", onMenu, 0.093f, 213);
    auto levels = UIStyle::button("Levels", onLevels, 0.093f, 213);
    auto retry = UIStyle::button("Retry", onRestart, 0.093f, 213);
    // Весь ряд знаходиться всередині пергаменту, над нижнім гербом.
    home->setPosition(Vec2(-225, -274));
    levels->setPosition(Vec2(0, -274));
    retry->setPosition(Vec2(225, -274));

    auto controls = Menu::create(home, levels, retry, nullptr);
    controls->setPosition(Vec2::ZERO);
    window->addChild(controls, 5);
}

void GameUI::showPortalUnlock(const ccMenuCallback& onExploreDungeon,
                              const ccMenuCallback& onContinueGarden)
{
    if (portalLayer)
        return;

    auto window = createWindow(portalLayer, 0.97f, 215);
    if (!window)
        return;
    if (victoryLayer)
        victoryLayer->setVisible(false);

    // Both headings are below the shield, with ample space between them.
    popupHeading(window, "NEW REALM UNLOCKED!", 41, 161);
    auto realm = UIStyle::label("CRYSTAL DUNGEON", 32);
    realm->setTextColor(Color4B(110, 64, 139, 255));
    realm->setPosition(Vec2(0, 109));
    window->addChild(realm, 4);

    auto portal = Sprite::create("UI/Story/portal_unlocked.png");
    if (portal)
    {
        const float targetScale = 325.0f / portal->getContentSize().width;
        portal->setPosition(Vec2(-229, -76));
        portal->setScale(targetScale * 0.75f);
        portal->setOpacity(0);
        window->addChild(portal, 3);
        portal->runAction(Spawn::create(
            FadeIn::create(0.8f),
            EaseBackOut::create(ScaleTo::create(0.8f, targetScale)),
            nullptr
        ));
    }

    auto story = UIStyle::label(
        "A hidden gateway has awakened\nbeneath the Enchanted Garden!", 27, 385);
    story->setPosition(Vec2(222, 36));
    window->addChild(story, 4);

    auto question = UIStyle::label("Where will you go next?", 25, 385);
    question->setTextColor(Color4B(110, 64, 139, 255));
    question->setPosition(Vec2(222, -49));
    window->addChild(question, 4);

    auto explore = UIStyle::button("Explore Dungeon", onExploreDungeon, 0.138f, 181);
    auto garden = UIStyle::button("Continue Garden", onContinueGarden, 0.138f, 181);
    explore->setPosition(Vec2(222, -117));
    garden->setPosition(Vec2(222, -209));

    auto choices = Menu::create(explore, garden, nullptr);
    choices->setPosition(Vec2::ZERO);
    window->addChild(choices, 5);
}

void GameUI::showWorldEnding(World world,
                             const ccMenuCallback& onChooseRealm,
                             const ccMenuCallback& onMainMenu,
                             const ccMenuCallback& onFinalEnding)
{
    if (endingLayer)
        return;

    auto window = createWindow(endingLayer, 1.17f, 215);
    if (!window)
        return;
    if (victoryLayer)
        victoryLayer->setVisible(false);

    const bool dungeon = world == World::Dungeon;
    const std::string title = dungeon
        ? "CRYSTAL CORE RESTORED!" : "ENCHANTED GARDEN RESTORED!";
    const std::string story = dungeon
        ? "The crystals shine once more.\nThe realm's magic has returned!"
        : "Life and magic have returned.\nThe enchanted forest is blooming again!";
    const std::string background = dungeon
        ? "Themes/Dungeon/Backgrounds/dungeon_background.png"
        : "Themes/Garden/Backgrounds/game_background.png";

    popupHeading(window, title, 40, 192, 920);

    auto completion = UIStyle::label("10 / 10 LEVELS COMPLETE", 27);
    completion->setPosition(Vec2(0, 143));
    window->addChild(completion, 4);

    auto picture = Sprite::create(background);
    if (picture)
    {
        picture->setScale(530.0f / picture->getContentSize().width);
        picture->setPosition(Vec2(0, -24));
        picture->setOpacity(0);
        window->addChild(picture, 3);
        picture->runAction(FadeIn::create(0.70f));
    }

    auto description = UIStyle::label(story, 25, 770);
    description->setPosition(Vec2(0, -218));
    window->addChild(description, 4);

    if (onFinalEnding)
    {
        // Після завершення ОБОХ світів — окрема кнопка спільного фіналу.
        auto realms = UIStyle::button("Choose Realm", onChooseRealm, 0.12f, 175);
        auto finale = UIStyle::button("Final Ending", onFinalEnding, 0.12f, 175);
        auto home = UIStyle::button("Main Menu", onMainMenu, 0.12f, 175);
        realms->setPosition(Vec2(-252, -290));
        finale->setPosition(Vec2(0, -290));
        home->setPosition(Vec2(252, -290));
        auto buttons = Menu::create(realms, finale, home, nullptr);
        buttons->setPosition(Vec2::ZERO);
        window->addChild(buttons, 5);
    }
    else
    {
        auto realms = UIStyle::button("Choose Realm", onChooseRealm, 0.135f, 178);
        auto home = UIStyle::button("Main Menu", onMainMenu, 0.135f, 178);
        realms->setPosition(Vec2(-225, -290));
        home->setPosition(Vec2(225, -290));
        auto buttons = Menu::create(realms, home, nullptr);
        buttons->setPosition(Vec2::ZERO);
        window->addChild(buttons, 5);
    }
}

// Завершення всієї пригоди: повноекранна заставка, однакова незалежно
// від того, який світ був пройдений останнім.
Node* GameUI::showFinalEnding(Node* parent,
                              const ccMenuCallback& onChooseRealm,
                              const ccMenuCallback& onMainMenu)
{
    if (!parent)
        return nullptr;

    const auto size = Director::getInstance()->getVisibleSize();
    const auto origin = Director::getInstance()->getVisibleOrigin();
    const Vec2 center(origin.x + size.width / 2, origin.y + size.height / 2);

    auto layer = LayerColor::create(Color4B(18, 17, 28, 255), size.width, size.height);
    layer->setPosition(origin);
    parent->addChild(layer, 300);

    auto picture = Sprite::create("UI/Story/final_magic_restored.png");
    if (picture)
    {
        // Картинка заповнює екран зі збереженням пропорцій.
        const auto imgSize = picture->getContentSize();
        const float scale = std::max(size.width / imgSize.width,
                                     size.height / imgSize.height);
        picture->setScale(scale);
        picture->setPosition(center - origin);
        picture->setOpacity(0);
        layer->addChild(picture, 0);
        picture->runAction(FadeIn::create(1.2f));
    }

    // Підпис та кнопки не зливаються з яскравим фоном.
    const float headerHeight = 155.0f;
    auto topShade = LayerColor::create(Color4B(24, 18, 33, 166),
                                        size.width, headerHeight);
    topShade->setPosition(Vec2(0, size.height - headerHeight));
    layer->addChild(topShade, 1);

    auto footer = LayerColor::create(Color4B(24, 18, 33, 178),
                                      size.width, 218);
    footer->setPosition(Vec2::ZERO);
    layer->addChild(footer, 1);

    auto heading = Label::createWithTTF(
        "THE LOST MAGIC IS RESTORED!", UIStyle::font(), 59);
    heading->setTextColor(Color4B(255, 239, 188, 255));
    heading->enableOutline(Color4B(70, 38, 43, 255), 3);
    heading->setPosition(Vec2(size.width / 2, size.height - 65));
    layer->addChild(heading, 3);

    auto progress = Label::createWithTTF("20 / 20 LEVELS COMPLETE   |   STARS: " +
        std::to_string(GameProgress::totalStars(World::Garden) + GameProgress::totalStars(World::Dungeon)) + " / 60",
                                          UIStyle::font(), 28);
    progress->setTextColor(Color4B(255, 246, 222, 255));
    progress->setPosition(Vec2(size.width / 2, size.height - 124));
    layer->addChild(progress, 3);

    auto congratulations = Label::createWithTTF(
        "Both realms are saved!", UIStyle::font(), 35);
    congratulations->setTextColor(Color4B(255, 237, 191, 255));
    congratulations->setPosition(Vec2(size.width / 2, 173));
    layer->addChild(congratulations, 3);

    auto message = Label::createWithTTF(
        "The Garden blooms, the crystals shine, and magic has returned.",
        UIStyle::font(), 26, Size(size.width - 120, 0), TextHAlignment::CENTER);
    message->setTextColor(Color4B(255, 247, 225, 255));
    message->setPosition(Vec2(size.width / 2, 121));
    layer->addChild(message, 3);

    auto choose = UIStyle::button("Choose Realm", onChooseRealm, 0.155f, 165);
    auto home = UIStyle::button("Main Menu", onMainMenu, 0.155f, 165);
    choose->setPosition(Vec2(size.width / 2 - 230, 52));
    home->setPosition(Vec2(size.width / 2 + 230, 52));
    auto buttons = Menu::create(choose, home, nullptr);
    buttons->setPosition(Vec2::ZERO);
    layer->addChild(buttons, 4);

    return layer;
}
