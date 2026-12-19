#include "LevelSelectScene.h"
#include "GameScene.h"
#include "MainMenuScene.h"
#include "../Game/GameProgress.h"
#include "../UI/UIStyle.h"
#include "../Audio/SoundManager.h"
#include <string>

USING_NS_CC;

namespace
{
    // Кремові написи добре читаються на ілюстрованому фоні.
    Label* lightLabel(const std::string& text, int size, int width = 0)
    {
        auto label = UIStyle::label(text, size, width);
        label->setTextColor(Color4B(255, 240, 201, 255));
        label->enableOutline(Color4B(63, 36, 24, 255), 3);
        label->enableShadow(Color4B(21, 16, 12, 160), Size(2, -3), 1);
        return label;
    }
}

Scene* LevelSelectScene::createScene(bool fromGame)
{
    auto scene = new LevelSelectScene();
    if (scene->initWithScreen(fromGame, false, World::Garden))
    {
        scene->autorelease();
        return scene;
    }
    delete scene;
    return nullptr;
}

Scene* LevelSelectScene::createScene(World world, bool fromGame)
{
    if (!GameProgress::isWorldUnlocked(world))
        return createScene(fromGame);

    auto scene = new LevelSelectScene();
    if (scene->initWithScreen(fromGame, true, world))
    {
        scene->autorelease();
        return scene;
    }
    delete scene;
    return nullptr;
}

bool LevelSelectScene::init()
{
    return initWithScreen(false, false, World::Garden);
}

bool LevelSelectScene::initWithScreen(bool fromGame, bool levels, World world)
{
    if (!Scene::init())
        return false;

    openedFromGame = fromGame;
    showingLevels = levels;
    selectedWorld = world;
    SoundManager::playMusic(showingLevels ? selectedWorld : World::Garden);

    auto size = Director::getInstance()->getVisibleSize();
    auto origin = Director::getInstance()->getVisibleOrigin();
    Vec2 center(origin.x + size.width / 2, origin.y + size.height / 2);

    std::string backgroundFile = "UI/MainMenu/main_menu_background.png";
    if (showingLevels)
    {
        backgroundFile = selectedWorld == World::Dungeon
            ? "Themes/Dungeon/Backgrounds/dungeon_background.png"
            : "Themes/Garden/Backgrounds/game_background.png";
    }
    auto background = Sprite::create(backgroundFile);
    if (background)
    {
        background->setContentSize(size);
        background->setPosition(center);
        addChild(background, -1);
    }
    addChild(LayerColor::create(Color4B(19, 35, 29, 85)));

    auto content = Node::create();
    content->setPosition(center);
    addChild(content);

    auto menu = Menu::create(nullptr);
    menu->setPosition(Vec2::ZERO);
    content->addChild(menu, 5);

    if (showingLevels)
        showLevelChoice(content, menu);
    else
        showWorldChoice(content, menu);

    // Navigation: Back returns one screen, Home goes straight to Main Menu.
    // Both use the round-icon scale shared with the game and popup windows.
    const float navInsetX = 160.0f;
    const float navInsetY = 125.0f;
    const float leftX = -size.width / 2 + navInsetX;
    const float rightX = size.width / 2 - navInsetX;
    const float topY = size.height / 2 - navInsetY;

    auto back = UIStyle::roundIcon("UI/Buttons/btn_back.png",
        CC_CALLBACK_1(LevelSelectScene::goBack, this));
    back->setPosition(Vec2(leftX, topY));
    menu->addChild(back);

    auto home = UIStyle::roundIcon("UI/Buttons/btn_menu.png",
        CC_CALLBACK_1(LevelSelectScene::goHome, this));
    home->setPosition(Vec2(rightX, topY));
    menu->addChild(home);

    // No captions under the navigation icons: their symbols are sufficient.

    return true;
}

void LevelSelectScene::showWorldChoice(Node* content, Menu* menu)
{
    auto title = lightLabel("CHOOSE YOUR REALM", 57);
    title->setPosition(Vec2(0, 404));
    content->addChild(title, 10);

    auto subtitle = lightLabel("Two worlds. One magical adventure.", 28);
    subtitle->setPosition(Vec2(0, 338));
    content->addChild(subtitle, 10);

    const World worlds[2] = { World::Garden, World::Dungeon };
    for (int i = 0; i < 2; ++i)
    {
        World world = worlds[i];
        bool unlocked = GameProgress::isWorldUnlocked(world);
        float x = i == 0 ? -475.0f : 475.0f;

        // Spread the panels apart and keep the whole layout symmetrical.
        auto card = Sprite::create("UI/Panels/panel_universal.png");
        if (card)
        {
            card->setScale(0.78f);
            card->setPosition(Vec2(x, -30));
            content->addChild(card, 1);
        }

        // World names are BELOW the shield and INSIDE the pale parchment.
        auto name = UIStyle::label(LevelData::getWorldName(world), 38);
        name->setTextColor(Color4B(82, 44, 21, 255));
        name->setPosition(Vec2(x, 92));
        content->addChild(name, 5);

        // A compact preview leaves enough room for the name and level count.
        auto frame = DrawNode::create();
        frame->drawSolidRect(Vec2(-220, -128), Vec2(220, 128),
                            Color4F(0.34f, 0.20f, 0.11f, 1.0f));
        frame->setPosition(Vec2(x, -72));
        content->addChild(frame, 2);

        std::string image = world == World::Dungeon
            ? "Themes/Dungeon/Backgrounds/dungeon_background.png"
            : "Themes/Garden/Backgrounds/game_background.png";
        auto preview = Sprite::create(image);
        if (preview)
        {
            // Keep the original background aspect ratio (approximately 16:9).
            preview->setContentSize(Size(420, 236));
            preview->setPosition(Vec2(x, -72));
            if (!unlocked)
                preview->setColor(Color3B(125, 125, 125));
            content->addChild(preview, 3);
        }

        if (!unlocked)
        {
            auto lock = Sprite::create("UI/LevelSelect/world_lock.png");
            if (lock)
            {
                lock->setScale(100.0f / lock->getContentSize().height);
                lock->setPosition(Vec2(x, -72));
                content->addChild(lock, 4);
            }
        }

        auto count = UIStyle::label(std::to_string(GameProgress::completedLevels(world)) +
            " / 10 Levels   |   " + std::to_string(GameProgress::totalStars(world)) + " / 30 Stars", 25);
        count->setTextColor(Color4B(82, 44, 21, 255));
        count->setPosition(Vec2(x, -218));
        content->addChild(count, 5);

        if (unlocked)
        {
            auto enter = UIStyle::button("Explore",
                [this, world](Ref*) { chooseWorld(world); }, 0.18f, 170);
            enter->setPosition(Vec2(x, -352));
            menu->addChild(enter);
        }
        else
        {
            auto locked = lightLabel("UNLOCKS AFTER GARDEN LEVEL 4", 24, 590);
            locked->setPosition(Vec2(x, -352));
            content->addChild(locked, 6);
        }
    }
}

void LevelSelectScene::showLevelChoice(Node* content, Menu* menu)
{
    auto title = Sprite::create("UI/LevelSelect/level_select_title.png");
    if (title)
    {
        title->setScale(0.67f);
        title->setPosition(Vec2(0, 400));
        content->addChild(title);
    }

    auto worldName = lightLabel(LevelData::getWorldName(selectedWorld), 37);
    worldName->setPosition(Vec2(0, 280));
    content->addChild(worldName);

    int unlocked = GameProgress::getUnlockedLevel(selectedWorld);
    for (int level = 1; level <= LevelData::LEVEL_COUNT; ++level)
    {
        int col = (level - 1) % 5;
        int row = (level - 1) / 5;
        Vec2 position((col - 2) * 190, 125 - row * 225);
        bool locked = level > unlocked;

        Node* tile = nullptr;
        if (locked)
        {
            tile = Sprite::create("UI/LevelSelect/level_locked.png");
        }
        else
        {
            tile = UIStyle::icon("UI/LevelSelect/level_unlocked.png",
                [this, level](Ref*) { openLevel(level); });
        }

        if (!tile)
            continue;

        if (locked)
            content->addChild(tile);
        else
            menu->addChild(tile);
        tile->setScale(0.64f);
        tile->setPosition(position);
        float middle = tile->getContentSize().width / 2;

        auto number = UIStyle::label(std::to_string(level), 54);
        number->setPosition(Vec2(middle, 166));
        tile->addChild(number);

        if (locked)
            continue;

        int stars = GameProgress::getStars(selectedWorld, level);
        for (int i = 0; i < 3; ++i)
        {
            std::string image = i < stars
                ? "UI/LevelSelect/star_gold.png"
                : "UI/LevelSelect/star_empty.png";
            auto star = Sprite::create(image);
            if (!star)
                continue;
            star->setScale(0.22f);
            star->setPosition(Vec2(middle + (i - 1) * 55, 77));
            tile->addChild(star);
        }
    }
}

void LevelSelectScene::chooseWorld(World world)
{
    if (!GameProgress::isWorldUnlocked(world))
        return;
    Director::getInstance()->replaceScene(
        TransitionFade::create(0.45f,
            LevelSelectScene::createScene(world, openedFromGame))
    );
}

void LevelSelectScene::openLevel(int level)
{
    if (!GameProgress::isWorldUnlocked(selectedWorld) ||
        level < 1 || level > GameProgress::getUnlockedLevel(selectedWorld))
        return;

    GameProgress::setCurrentLevel(selectedWorld, level);
    Director::getInstance()->replaceScene(
        TransitionFade::create(0.45f,
            GameScene::createScene(selectedWorld, level))
    );
}

void LevelSelectScene::goBack(Ref* sender)
{
    Scene* scene = nullptr;
    if (showingLevels)
        scene = LevelSelectScene::createScene(openedFromGame);
    else if (openedFromGame)
        scene = GameScene::createScene();
    else
        scene = MainMenuScene::createScene();

    Director::getInstance()->replaceScene(
        TransitionFade::create(0.45f, scene)
    );
}

// Home always opens the main menu without clearing progress or the saved attempt.
void LevelSelectScene::goHome(Ref* sender)
{
    Director::getInstance()->replaceScene(
        TransitionFade::create(0.45f, MainMenuScene::createScene())
    );
}
