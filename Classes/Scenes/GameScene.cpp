#include "GameScene.h"
#include <algorithm>
#include "../Game/GameLogic.h"
#include "../Game/GameProgress.h"
#include "../UI/GameUI.h"
#include "../Audio/SoundManager.h"
#include "LevelSelectScene.h"
#include "MainMenuScene.h"

USING_NS_CC;

// Ресурси обираємо за світом; персонаж незалежний від нього.
namespace
{
    const char* attemptKey(World world)
    {
        return world == World::Dungeon ? "rk_dungeon_attempt" : "rk_garden_attempt";
    }

    std::string themePath(World world)
    {
        return world == World::Dungeon ? "Themes/Dungeon/" : "Themes/Garden/";
    }
}



Scene* GameScene::createScene(int level)
{
    return createScene(GameProgress::getCurrentWorld(), level);
}

Scene* GameScene::createScene(World selectedWorld, int level)
{
    // Захист: заблокований світ не можна відкрити напряму.
    if (!GameProgress::isWorldUnlocked(selectedWorld))
        selectedWorld = World::Garden;

    bool resume = (level == 0);
    if (resume)
        level = GameProgress::getCurrentLevel(selectedWorld);
    else
    {
        UserDefault::getInstance()->deleteValueForKey(attemptKey(selectedWorld));
        UserDefault::getInstance()->flush();
    }

    if (level < 1 || level > GameProgress::getUnlockedLevel(selectedWorld))
        level = 1;

    auto scene = new GameScene();
    if (scene->initWithLevel(selectedWorld, level, resume))
    {
        scene->autorelease();
        return scene;
    }

    delete scene;
    return nullptr;
}

bool GameScene::initWithLevel(World selectedWorld, int level, bool resume)
{
    if (!Scene::init())
        return false;

    SoundManager::playMusic(selectedWorld);

    world = selectedWorld;
    levelNumber = level;
    characterName = GameProgress::getCharacter();
    GameProgress::setCurrentLevel(world, levelNumber);

    auto visibleSize = Director::getInstance()->getVisibleSize();
    auto origin = Director::getInstance()->getVisibleOrigin();

    // Поле з клітинками 120x120 розміщуємо по центру.
    fieldOrigin = Vec2(
        origin.x + (visibleSize.width - LevelData::COLS * TILE_SIZE) / 2,
        origin.y + (visibleSize.height - LevelData::ROWS * TILE_SIZE) / 2
    );

    // Спокійний фон без написів. Колір трохи приглушений.
    std::string backgroundFile = world == World::Dungeon
        ? "Backgrounds/dungeon_background.png"
        : "Backgrounds/game_background.png";
    auto background = Sprite::create(themePath(world) + backgroundFile);
    if (background)
    {
        background->setContentSize(visibleSize);
        background->setPosition(Vec2(
            origin.x + visibleSize.width / 2,
            origin.y + visibleSize.height / 2
        ));
        background->setColor(Color3B(185, 195, 190));
        addChild(background, -1);
    }

    loadLevel();
    if (resume)
        restoreAttempt();
    drawLevel();
    // Інтерфейс розміщуємо окремо від ігрового поля.
    gameUI = GameUI::create();
    addChild(gameUI, 20);

    Vec2 uiPosition(
        fieldOrigin.x + LevelData::COLS * TILE_SIZE + 180,
        fieldOrigin.y + LevelData::ROWS * TILE_SIZE - 95
    );
    gameUI->createHUD(
        uiPosition, levelNumber, LevelData::LEVEL_COUNT,
        CC_CALLBACK_1(GameScene::undoMove, this),
        CC_CALLBACK_1(GameScene::restartLevel, this),
        CC_CALLBACK_1(GameScene::pauseGame, this),
        CC_CALLBACK_1(GameScene::openMenu, this),
        CC_CALLBACK_1(GameScene::openLevels, this)
    );
    gameUI->setMoveCount(static_cast<int>(history.size()));

    // Керування клавіатурою.
    auto listener = EventListenerKeyboard::create();
    listener->onKeyPressed = CC_CALLBACK_2(GameScene::onKeyPressed, this);
    listener->onKeyReleased = CC_CALLBACK_2(GameScene::onKeyReleased, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
    scheduleUpdate(); // Перевіряємо, чи утримується клавіша.
    if (resume && GameLogic::isDeadlock(field, objects))
    {
        isStuck = true;
        gameUI->showDeadlock(CC_CALLBACK_1(GameScene::undoMove, this),
                             CC_CALLBACK_1(GameScene::restartLevel, this));
    }

    return true;
}

void GameScene::loadLevel()
{
    for (int row = 0; row < LevelData::ROWS; row++)
    {
        for (int col = 0; col < LevelData::COLS; col++)
        {
            char cell = LevelData::getRow(world, levelNumber, row)[col];
            field[row][col] = cell;
            objects[row][col] = '.';

            // Персонаж і об’єктіви зберігаються окремо від поля.
            if (cell == 'P')
            {
                playerRow = row;
                playerCol = col;
                field[row][col] = '.';
            }
            else if (cell == 'R' || cell == 'B' ||
                     cell == 'Y' || cell == 'V')
            {
                objects[row][col] = cell;
                field[row][col] = '.';
            }
        }
    }
}

// Зберігаємо послідовність ходів, а не копію всього поля.
void GameScene::saveAttempt()
{
    auto save = UserDefault::getInstance();
    if (levelComplete)
        save->deleteValueForKey(attemptKey(world));
    else
    {
        std::string data = std::to_string(levelNumber) + ":";
        for (const auto& move : history)
            data += move.rowChange == -1 ? 'U' : move.rowChange == 1 ? 'D' :
                    move.colChange == -1 ? 'L' : 'R';
        save->setStringForKey(attemptKey(world), data);
    }
    save->flush();
}

void GameScene::restoreAttempt()
{
    const std::string data = UserDefault::getInstance()->getStringForKey(attemptKey(world), "");
    const std::string prefix = std::to_string(levelNumber) + ":";
    if (data.compare(0, prefix.size(), prefix) != 0)
        return;

    for (size_t i = prefix.size(); i < data.size(); ++i)
    {
        int dr = 0, dc = 0;
        std::string direction;
        switch (data[i])
        {
        case 'U': dr = -1; direction = "up"; break;
        case 'D': dr = 1; direction = "down"; break;
        case 'L': dc = -1; direction = "left"; break;
        case 'R': dc = 1; direction = "right"; break;
        default: break;
        }
        int row = playerRow, col = playerCol;
        bool pushed = false;
        if (direction.empty() || !GameLogic::move(field, objects, playerRow, playerCol, dr, dc, pushed)
            || GameLogic::isWin(field, objects))
        {
            history.clear();
            facing = "down";
            loadLevel();
            saveAttempt();
            return;
        }
        history.push_back({row, col, dr, dc, pushed, facing});
        facing = direction;
    }
}

Vec2 GameScene::cellPosition(int row, int col) const
{
    // Центр клітинки. Рядки карти записані зверху вниз.
    return Vec2(
        fieldOrigin.x + (col + 0.5f) * TILE_SIZE,
        fieldOrigin.y + (LevelData::ROWS - row - 0.5f) * TILE_SIZE
    );
}

Sprite* GameScene::addImage(const std::string& path, int row, int col, float size)
{
    auto sprite = Sprite::create(path);
    if (!sprite)
    {
        CCLOG("Image not found: %s", path.c_str());
        return nullptr;
    }

    // Задаємо розмір один раз, щоб анімація його не змінювала.
    sprite->setScale(size / sprite->getContentSize().width);
    sprite->setPosition(cellPosition(row, col));
    addChild(sprite);
    return sprite;
}

void GameScene::drawLevel()
{
    for (int row = 0; row < LevelData::ROWS; row++)
    {
        for (int col = 0; col < LevelData::COLS; col++)
        {
            int number = (row * 3 + col * 5) % 6 + 1;
            std::string tileName = world == World::Dungeon
                ? "Tiles/dungeon_floor_0" : "Tiles/grass_0";
            std::string grass = themePath(world) + tileName
                + std::to_string(number) + ".png";

            auto tile = addImage(grass, row, col, TILE_SIZE);
            if (tile)
                tile->setColor(Color3B(225, 232, 220));

            char cell = field[row][col];

            // Одні коди карти, різні малюнки непрохідних перешкод.
            const char* obstacle = nullptr;
            if (world == World::Dungeon)
            {
                if (cell == '#') obstacle = "dungeon_rock_crystals.png";
                else if (cell == 'X') obstacle = "dungeon_crystal_cluster.png";
                else if (cell == 'T') obstacle = "dungeon_broken_column.png";
                else if (cell == 'L') obstacle = "dungeon_stone_tunnel.png";
                else if (cell == 'F') obstacle = "dungeon_iron_gate.png";
                else if (cell == 'C') obstacle = "dungeon_rune_crate.png";
            }
            else
            {
                if (cell == '#') obstacle = "rock_moss.png";
                else if (cell == 'X') obstacle = "bush_berries.png";
                else if (cell == 'T') obstacle = "stump.png";
                else if (cell == 'L') obstacle = "hollow_log.png";
                else if (cell == 'F') obstacle = "wood_fence.png";
                else if (cell == 'C') obstacle = "wood_crate.png";
            }
            if (obstacle)
                addImage(themePath(world) + "Obstacles/" + obstacle,
                         row, col, TILE_SIZE);
            else if (cell == 'r' || cell == 'b' ||
                     cell == 'y' || cell == 'v')
                addImage(objectPath(cell, "flowerbed_empty.png"), row, col, TILE_SIZE);

            // Насінини зберігаються окремо від основи поля.
            char color = objects[row][col];
            if (color != '.')
            {
                objectSprites[row][col] = addImage(
                    objectPath(color, "magic_seed.png"), row, col, TILE_SIZE);

                if (objectSprites[row][col])
                {
                    objectSprites[row][col]->setLocalZOrder(5);
                    // Відновлена об’єктіва на своїй цілі вже розквітла.
                    if (field[row][col] == GameLogic::matchingTarget(color))
                        changeImage(objectSprites[row][col],
                                    objectPath(color, "flower_bloom_06.png"));
                }
            }
        }
    }

    player = addImage(
        characterPath("Idle", "idle_" + facing),
        playerRow, playerCol, PLAYER_SIZE);
    if (player)
        player->setLocalZOrder(10);
}

// Обидва персонажі мають однакові назви кадрів, відрізняється лише префікс.
std::string GameScene::characterPath(const std::string& folder,
                                     const std::string& filename) const
{
    std::string prefix = characterName == "Lio" ? "lio" : "lumi";
    return "Characters/" + characterName + "/" + folder + "/" +
        prefix + "_" + filename + ".png";
}

// Вибираємо папку із зображеннями потрібного кольору.
std::string GameScene::objectPath(char color, const std::string& filename) const
{
    std::string folder = "Pink";
    std::string prefix = "pink";
    if (color == 'B' || color == 'b') { folder = "Blue"; prefix = "blue"; }
    else if (color == 'Y' || color == 'y') { folder = "Yellow"; prefix = "yellow"; }
    else if (color == 'V' || color == 'v') { folder = "Purple"; prefix = "purple"; }

    if (world == World::Garden)
        return themePath(world) + "Seeds/" + folder + "/" + filename;

    // Для підземелля використовуємо ті самі події: предмет, ціль, активація.
    std::string dungeonFile;
    if (filename == "magic_seed.png")
        dungeonFile = prefix + "_crystal.png";
    else if (filename == "flowerbed_empty.png")
        dungeonFile = prefix + "_platform_empty.png";
    else if (filename.find("flower_bloom_") == 0)
        dungeonFile = prefix + "_match_" + filename.substr(13);
    else
        dungeonFile = filename;

    return themePath(world) + "Crystals/" + folder + "/" + dungeonFile;
}

void GameScene::changeImage(Sprite* sprite, const std::string& path)
{
    if (!sprite)
        return;

    // Замінюємо кадр без зміни масштабу спрайта.
    auto texture = Director::getInstance()->getTextureCache()->addImage(path);
    if (!texture)
        return;

    auto size = texture->getContentSize();
    sprite->setSpriteFrame(SpriteFrame::createWithTexture(
        texture, Rect(0, 0, size.width, size.height)
    ));
}

// Переміщуємо спрайт об’єктіви після того, як GameLogic оновив карту.
void GameScene::moveObject(int rowChange, int colChange)
{
    // Після штовхання персонаж уже стоїть на попередньому місці об’єктіви.
    int row = playerRow;
    int col = playerCol;
    int nextRow = row + rowChange;
    int nextCol = col + colChange;

    auto object = objectSprites[row][col];
    objectSprites[row][col] = nullptr;
    objectSprites[nextRow][nextCol] = object;

    if (!object)
        return;

    // Якщо об’єктіву зрушили з цілі, знову показуємо її звичайний вигляд.
    char color = objects[nextRow][nextCol];
    changeImage(object, objectPath(color, "magic_seed.png"));

    // Предмет починає рух після короткого замаху персонажа.
    // Загальна тривалість точно збігається з тривалістю кроку.
    object->runAction(Sequence::create(
        DelayTime::create(PUSH_WINDUP),
        MoveTo::create(MOVE_DURATION - PUSH_WINDUP,
                       cellPosition(nextRow, nextCol)),
        nullptr
    ));
}

// Два кадри ходьби або штовхання повторюються тричі.
Animation* GameScene::createMoveAnimation(const std::string& direction,
                                          bool pushed)
{
    auto animation = Animation::create();
    animation->setDelayPerUnit(MOVE_DURATION / 6.0f);

    for (int i = 0; i < 6; i++)
    {
        std::string frame = std::to_string(i % 2 + 1);
        std::string path = pushed
            ? characterPath("Push", "push_" + direction + "_" + frame)
            : characterPath("Walk", "walk_" + direction + "_" + frame);
        animation->addSpriteFrameWithFile(path);
    }

    return animation;
}

// Запускаємо розквітання та завершуємо хід після останнього кадру.
void GameScene::activateObject(int row, int col, char color)
{
    auto object = objectSprites[row][col];
    if (!object)
    {
        finishMove();
        return;
    }

    auto animation = Animation::create();
    animation->setDelayPerUnit(0.08f);

    for (int i = 1; i <= 6; i++)
    {
        std::string path = objectPath(color, "flower_bloom_0"
            + std::to_string(i) + ".png");
        animation->addSpriteFrameWithFile(path);
    }

    // Звук розквітання потрібний навіть для останньої об’єктіви.
    if (world == World::Dungeon)
        SoundManager::playCrystalActivate();
    else
        SoundManager::playBloom();

    // Коротка пауза перед перемогою; повна довжина звуку може бути іншою.
    float pause = GameLogic::isWin(field, objects) ? 0.35f : 0.0f;
    object->runAction(Sequence::create(
        Animate::create(animation),
        DelayTime::create(pause),
        CallFunc::create([this]() { finishMove(); }),
        nullptr
    ));
}

// Плавне переміщення персонажа; при штовханні об’єктіва починає рух із затримкою.
void GameScene::animatePlayer(int oldRow, int oldCol,
                              int rowChange, int colChange, bool pushed,
                              const std::string& direction)
{
    // Усі шість кадрів ходьби й переміщення завершуються одночасно.
    Vec2 end = cellPosition(playerRow, playerCol);
    ActionInterval* movement = MoveTo::create(MOVE_DURATION, end);

    if (pushed)
    {
        Vec2 start = cellPosition(oldRow, oldCol);
        Vec2 middle = start + (end - start) * 0.55f;

        movement = Sequence::create(
            MoveTo::create(PUSH_WINDUP, middle),
            MoveTo::create(MOVE_DURATION - PUSH_WINDUP, end),
            nullptr
        );
    }

    std::string idle = characterPath("Idle", "idle_" + direction);
    auto finish = CallFunc::create([this, idle, pushed, rowChange, colChange]()
    {
        changeImage(player, idle);

        // Розквітання відбувається тільки на цілі свого кольору.
        if (pushed)
        {
            int row = playerRow + rowChange;
            int col = playerCol + colChange;
            char color = objects[row][col];

            if (field[row][col] == GameLogic::matchingTarget(color))
            {
                activateObject(row, col, color);
                return;
            }
        }

        finishMove();
    });

    // Анімація кроків і переміщення спрайта виконуються одночасно.
    player->runAction(Sequence::create(
        Spawn::create(movement,
                      Animate::create(createMoveAnimation(direction, pushed)),
                      nullptr),
        finish,
        nullptr
    ));
}

void GameScene::movePlayer(int rowChange, int colChange,
                           const std::string& direction)
{
    // Не дозволяємо новий хід під час паузи, анімації чи після перемоги.
    if (!player || isMoving || isPaused || levelComplete || isStuck)
        return;

    int oldRow = playerRow;
    int oldCol = playerCol;
    bool pushed = false;

    // Невдалий хід не записуємо в історію і не анімуємо.
    if (!GameLogic::move(field, objects, playerRow, playerCol,
                         rowChange, colChange, pushed))
        return;

    // Запам'ятовуємо стан до ходу для Undo.
    history.push_back({ oldRow, oldCol, rowChange, colChange, pushed, facing });

    facing = direction;
    isMoving = true;
    gameUI->setMoveCount(static_cast<int>(history.size()));

    if (pushed)
    {
        SoundManager::playPush();
        moveObject(rowChange, colChange);
    }
    else
    {
        SoundManager::playStep(world);
    }

    // Запускаємо рух спрайта, після нього — перевірку розквітання.
    animatePlayer(oldRow, oldCol, rowChange, colChange, pushed, direction);
}

void GameScene::finishMove()
{
    isMoving = false;

    // Після розквітання всіх об’єктів показуємо результат.
    if (GameLogic::isWin(field, objects))
    {
        levelComplete = true;
        saveAttempt();
        heldKey = EventKeyboard::KeyCode::KEY_NONE;
        SoundManager::playVictory();

        int moves = static_cast<int>(history.size());
        int best = LevelData::getBestMoves(world, levelNumber);
        int stars = 1;

        // Оцінюємо кількість ходів відносно найкоротшого розв'язку.
        if (moves <= best + std::max(1, best / 10))
            stars = 3;
        else if (moves <= best + std::max(5, best / 4))
            stars = 2;

        // Четвертий рівень Garden вперше відкриває Crystal Dungeon.
        bool unlockedDungeon = world == World::Garden && levelNumber == 4 &&
            !GameProgress::isWorldUnlocked(World::Dungeon);

        GameProgress::completeLevel(world, levelNumber, stars);
        GameProgress::recordResult(world, levelNumber, moves);

        gameUI->showVictory(
            moves, GameProgress::bestResult(world, levelNumber), stars, levelNumber < LevelData::LEVEL_COUNT,
            CC_CALLBACK_1(GameScene::restartLevel, this),
            CC_CALLBACK_1(GameScene::nextLevel, this),
            CC_CALLBACK_1(GameScene::openMenu, this),
            CC_CALLBACK_1(GameScene::openLevels, this),
            characterName, unlockedDungeon,
            CC_CALLBACK_1(GameScene::openPortal, this),
            CC_CALLBACK_1(GameScene::openWorldEnding, this)
        );
        return;
    }

    saveAttempt();

    // Після штовхання перевіряємо, чи залишився шлях до відповідної цілі.
    if (!history.empty() && history.back().pushed &&
        GameLogic::isDeadlock(field, objects))
    {
        isStuck = true;
        heldKey = EventKeyboard::KeyCode::KEY_NONE;
        SoundManager::playStuck();
        gameUI->showDeadlock(
            CC_CALLBACK_1(GameScene::undoMove, this),
            CC_CALLBACK_1(GameScene::restartLevel, this)
        );
    }
}

// Повертаємо штовхнуту об’єктіву на попередню клітинку і відновлюємо спрайт.
void GameScene::undoObject(const Move& last)
{
    // Насінина зараз на одну клітинку далі від персонажа.
    int objectRow = playerRow + last.rowChange;
    int objectCol = playerCol + last.colChange;

    auto object = objectSprites[objectRow][objectCol];
    objectSprites[objectRow][objectCol] = nullptr;
    objectSprites[playerRow][playerCol] = object;

    // Undo повертає об’єктіву її власного кольору.
    char color = objects[objectRow][objectCol];
    objects[objectRow][objectCol] = '.';
    objects[playerRow][playerCol] = color;

    if (object)
    {
        object->setPosition(cellPosition(playerRow, playerCol));

        if (field[playerRow][playerCol] == GameLogic::matchingTarget(color))
            changeImage(object, objectPath(color, "flower_bloom_06.png"));
        else
            changeImage(object, objectPath(color, "magic_seed.png"));
    }
}

void GameScene::undoMove(Ref* sender)
{
    // Під час анімації та за порожньої історії скасування недоступне.
    if (isMoving || levelComplete || history.empty())
        return;

    heldKey = EventKeyboard::KeyCode::KEY_NONE;
    repeatTimer = 0.0f;

    // Після Undo прибираємо попередження та повертаємо керування.
    if (isStuck)
    {
        isStuck = false;
        gameUI->hideDeadlock();
    }

    Move last = history.back();
    history.pop_back();

    if (last.pushed)
        undoObject(last);

    // Повертаємо персонажа на попередню клітинку та відновлюємо напрямок.
    playerRow = last.row;
    playerCol = last.col;
    facing = last.previousFacing;
    player->setPosition(cellPosition(playerRow, playerCol));
    changeImage(player, characterPath("Idle", "idle_" + facing));

    gameUI->setMoveCount(static_cast<int>(history.size()));
    saveAttempt();
}

void GameScene::restartLevel(Ref* sender)
{
    // Не перериваємо анімацію клавішею Restart.
    if (isMoving)
        return;

    // Нова сцена завантажує поточний рівень з початку.
    Director::getInstance()->replaceScene(
        TransitionFade::create(0.45f, GameScene::createScene(world, levelNumber))
    );
}

void GameScene::nextLevel(Ref* sender)
{
    if (levelNumber >= LevelData::LEVEL_COUNT)
        return;

    int next = levelNumber + 1;
    GameProgress::setCurrentLevel(world, next);

    Director::getInstance()->replaceScene(
        TransitionFade::create(0.45f, GameScene::createScene(world, next))
    );
}

// Garden 4: після зірок можна відкрити сюжетну заставку.
void GameScene::openPortal(Ref* sender)
{
    if (!levelComplete || world != World::Garden || levelNumber != 4 ||
        !GameProgress::isWorldUnlocked(World::Dungeon))
        return;

    SoundManager::playPortalOpen();
    gameUI->showPortalUnlock(
        CC_CALLBACK_1(GameScene::exploreDungeon, this),
        CC_CALLBACK_1(GameScene::nextLevel, this)
    );
}

void GameScene::exploreDungeon(Ref* sender)
{
    if (!levelComplete || !GameProgress::isWorldUnlocked(World::Dungeon))
        return;

    // Відразу перший рівень Dungeon, без повторного навчання.
    GameProgress::setCurrentLevel(World::Dungeon, 1);
    Director::getInstance()->replaceScene(
        TransitionFade::create(0.65f, GameScene::createScene(World::Dungeon, 1))
    );
}

// Фінал доступний лише після успішного проходження рівня 10.
void GameScene::openWorldEnding(Ref* sender)
{
    if (!levelComplete || levelNumber != LevelData::LEVEL_COUNT)
        return;

    SoundManager::playWorldComplete(world);
    // Кнопка спільного фіналу з'являється після проходження 20/20.
    // Порядок проходження Garden і Dungeon не має значення.
    gameUI->showWorldEnding(
        world,
        CC_CALLBACK_1(GameScene::openRealmSelection, this),
        CC_CALLBACK_1(GameScene::openMenu, this),
        GameProgress::isGameCompleted()
            ? CC_CALLBACK_1(GameScene::openFinalEnding, this)
            : ccMenuCallback()
    );
}

// Доступно після 20 завершених рівнів; стан перегляду зберігається
// і не впливає на зірки, обраного персонажа чи відкриті світи.
void GameScene::openFinalEnding(Ref* sender)
{
    if (!levelComplete || !GameProgress::isGameCompleted())
        return;

    GameUI::showFinalEnding(
        this,
        CC_CALLBACK_1(GameScene::openRealmSelection, this),
        CC_CALLBACK_1(GameScene::openMenu, this)
    );
}

// Після фіналу «Назад» на екрані світів має вести до головного меню,
// а не до щойно завершеного рівня 10.
void GameScene::openRealmSelection(Ref* sender)
{
    if (!levelComplete)
        return;

    saveAttempt();
    Director::getInstance()->replaceScene(
        TransitionFade::create(0.45f, LevelSelectScene::createScene(false))
    );
}

void GameScene::openMenu(Ref* sender)
{
    if (isMoving)
        return;

    saveAttempt();
    Director::getInstance()->replaceScene(
        TransitionFade::create(0.45f, MainMenuScene::createScene())
    );
}

void GameScene::openLevels(Ref* sender)
{
    if (isMoving)
        return;

    // Запам'ятовуємо поточний стан до переходу до списку рівнів.
    saveAttempt();
    Director::getInstance()->replaceScene(
        TransitionFade::create(0.45f, LevelSelectScene::createScene(true))
    );
}

void GameScene::pauseGame(Ref* sender)
{
    // Під час руху або після перемоги пауза не відкривається.
    if (isMoving || levelComplete || isStuck)
        return;

    heldKey = EventKeyboard::KeyCode::KEY_NONE;
    repeatTimer = 0.0f;

    if (isPaused)
    {
        isPaused = false;
        gameUI->hidePause();
    }
    else
    {
        isPaused = true;
        gameUI->showPause(
            CC_CALLBACK_1(GameScene::pauseGame, this),
            CC_CALLBACK_1(GameScene::restartLevel, this),
            CC_CALLBACK_1(GameScene::openMenu, this)
        );
    }
}

// Час утримання рахуємо і під час анімації, щоб не було пауз між кроками.
void GameScene::update(float dt)
{
    if (heldKey == EventKeyboard::KeyCode::KEY_NONE ||
        isPaused || levelComplete || isStuck)
        return;

    repeatTimer += dt;
    if (repeatTimer >= REPEAT_DELAY && !isMoving)
    {
        repeatTimer = 0.0f;
        moveByKey(heldKey);
    }
}

// Одна функція для звичайного натискання й утримання клавіші.
void GameScene::moveByKey(EventKeyboard::KeyCode key)
{
    if (key == EventKeyboard::KeyCode::KEY_UP_ARROW ||
        key == EventKeyboard::KeyCode::KEY_W)
        movePlayer(-1, 0, "up");
    else if (key == EventKeyboard::KeyCode::KEY_DOWN_ARROW ||
             key == EventKeyboard::KeyCode::KEY_S)
        movePlayer(1, 0, "down");
    else if (key == EventKeyboard::KeyCode::KEY_LEFT_ARROW ||
             key == EventKeyboard::KeyCode::KEY_A)
        movePlayer(0, -1, "left");
    else if (key == EventKeyboard::KeyCode::KEY_RIGHT_ARROW ||
             key == EventKeyboard::KeyCode::KEY_D)
        movePlayer(0, 1, "right");
}

void GameScene::onKeyReleased(EventKeyboard::KeyCode key, Event* event)
{
    // Відпускання клавіші скасовує наступні кроки, але не поточну анімацію.
    if (key == heldKey)
    {
        heldKey = EventKeyboard::KeyCode::KEY_NONE;
        repeatTimer = 0.0f;
    }
}

void GameScene::onKeyPressed(EventKeyboard::KeyCode key, Event* event)
{
    bool directionKey =
        key == EventKeyboard::KeyCode::KEY_UP_ARROW ||
        key == EventKeyboard::KeyCode::KEY_DOWN_ARROW ||
        key == EventKeyboard::KeyCode::KEY_LEFT_ARROW ||
        key == EventKeyboard::KeyCode::KEY_RIGHT_ARROW ||
        key == EventKeyboard::KeyCode::KEY_W ||
        key == EventKeyboard::KeyCode::KEY_A ||
        key == EventKeyboard::KeyCode::KEY_S ||
        key == EventKeyboard::KeyCode::KEY_D;

    if (directionKey)
    {
        if (isPaused || levelComplete || isStuck)
            return;

        // Повторні події Windows не запускають додаткових кроків.
        if (heldKey == key)
            return;

        heldKey = key;
        repeatTimer = 0.0f;
        if (!isMoving)
            moveByKey(key); // Перше натискання — відразу один крок.
        return;
    }

    // Решта команд залишаються недоступними під час анімації.
    if (isMoving)
        return;

    // При безвихідному штовханні працюють тільки Undo та Restart.
    if (isStuck)
    {
        if (key == EventKeyboard::KeyCode::KEY_Z)
            undoMove(nullptr);
        else if (key == EventKeyboard::KeyCode::KEY_R)
            restartLevel(nullptr);
        return;
    }

    if (key == EventKeyboard::KeyCode::KEY_P ||
        key == EventKeyboard::KeyCode::KEY_ESCAPE)
    {
        if (levelComplete)
            openMenu(nullptr);
        else
            pauseGame(nullptr);
        return;
    }

    // Поки відкрита пауза, ігрові клавіші не працюють.
    if (isPaused)
        return;

    if (key == EventKeyboard::KeyCode::KEY_L)
        openLevels(nullptr);
    else if (key == EventKeyboard::KeyCode::KEY_Z)
        undoMove(nullptr);
    else if (key == EventKeyboard::KeyCode::KEY_R)
        restartLevel(nullptr);
}
