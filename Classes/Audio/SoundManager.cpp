#include "SoundManager.h"
#include "cocos2d.h"
#include "audio/include/AudioEngine.h"

USING_NS_CC;
using cocos2d::experimental::AudioEngine;

namespace
{
    const char* MUSIC_GARDEN = "Audio/Music/music_garden.mp3";
    const char* MUSIC_DUNGEON = "Audio/Music/music_dungeon.mp3";

    const char* CLICK = "Audio/SFX/ui_click.mp3";
    const char* STEP_GRASS = "Audio/SFX/step_grass.mp3";
    const char* STEP_STONE = "Audio/SFX/step_stone.mp3";
    const char* PUSH = "Audio/SFX/push_object.mp3";
    const char* BLOOM = "Audio/SFX/flower_bloom.mp3";
    const char* CRYSTAL = "Audio/SFX/crystal_activate.mp3";
    const char* VICTORY = "Audio/SFX/level_complete.mp3";
    const char* STUCK = "Audio/SFX/seed_stuck.mp3";
    const char* PORTAL = "Audio/SFX/portal_open.mp3";
    const char* END_GARDEN = "Audio/SFX/world_complete_garden.mp3";
    const char* END_DUNGEON = "Audio/SFX/world_complete_dungeon.mp3";

    const float MUSIC_VOLUME = 0.22f;

    // Завантаження коротких ефектів виконується один раз за сеанс гри.
    void preloadEffects()
    {
        static bool loaded = false;
        if (loaded)
            return;
        loaded = true;

        const char* files[] = {
            CLICK, STEP_GRASS, STEP_STONE, PUSH, BLOOM, CRYSTAL,
            VICTORY, STUCK, PORTAL, END_GARDEN, END_DUNGEON
        };
        for (const char* file : files)
        {
            if (FileUtils::getInstance()->isFileExist(file))
                AudioEngine::preload(file);
            else
                CCLOG("Missing sound file: %s", file);
        }
    }
}

int SoundManager::musicId = -1;
World SoundManager::selectedMusicWorld = World::Garden;
World SoundManager::playingMusicWorld = World::Garden;

bool SoundManager::musicEnabled()
{
    return UserDefault::getInstance()->getBoolForKey("musicEnabled", true);
}

bool SoundManager::soundEnabled()
{
    return UserDefault::getInstance()->getBoolForKey("soundEnabled", true);
}

void SoundManager::playMusic(World world)
{
    // Запам'ятовуємо тему, навіть коли в налаштуваннях музика вимкнена.
    // Тоді кнопка Music: On запускає саме поточний світ.
    selectedMusicWorld = world;
    preloadEffects();

    if (!musicEnabled())
        return;

    // Переходи між рівнями одного світу не перезапускають мелодію.
    if (musicId != -1 && playingMusicWorld == world)
        return;

    // Перед запуском іншої теми прибираємо попередню: накладання не буде.
    if (musicId != -1)
    {
        AudioEngine::stop(musicId);
        musicId = -1;
    }

    const char* path = world == World::Dungeon ? MUSIC_DUNGEON : MUSIC_GARDEN;
    if (!FileUtils::getInstance()->isFileExist(path))
    {
        CCLOG("Missing music file: %s", path);
        return;
    }

    musicId = AudioEngine::play2d(path, true, MUSIC_VOLUME);
    if (musicId != -1)
        playingMusicWorld = world;
    else
        CCLOG("Cannot play music: %s", path);
}

void SoundManager::playEffect(const std::string& file, float volume)
{
    if (!soundEnabled())
        return;

    if (!FileUtils::getInstance()->isFileExist(file))
    {
        CCLOG("Missing sound file: %s", file.c_str());
        return;
    }

    // Звуки короткі: їх не зациклюємо.
    if (AudioEngine::play2d(file, false, volume) == -1)
        CCLOG("Cannot play sound: %s", file.c_str());
}

void SoundManager::playClick()                { playEffect(CLICK, 0.65f); }
void SoundManager::playStep(World world)
{
    playEffect(world == World::Dungeon ? STEP_STONE : STEP_GRASS, 0.34f);
}
void SoundManager::playPush()                 { playEffect(PUSH, 0.55f); }
void SoundManager::playBloom()                { playEffect(BLOOM, 0.72f); }
void SoundManager::playCrystalActivate()      { playEffect(CRYSTAL, 0.76f); }
void SoundManager::playVictory()              { playEffect(VICTORY, 0.78f); }
void SoundManager::playStuck()                { playEffect(STUCK, 0.60f); }
void SoundManager::playPortalOpen()           { playEffect(PORTAL, 0.88f); }
void SoundManager::playWorldComplete(World world)
{
    playEffect(world == World::Dungeon ? END_DUNGEON : END_GARDEN, 0.82f);
}

void SoundManager::setMusicEnabled(bool enabled)
{
    auto save = UserDefault::getInstance();
    save->setBoolForKey("musicEnabled", enabled);
    save->flush();

    if (!enabled)
    {
        if (musicId != -1)
            AudioEngine::stop(musicId);
        musicId = -1;
    }
    else
    {
        playMusic(selectedMusicWorld);
    }
}

void SoundManager::setSoundEnabled(bool enabled)
{
    auto save = UserDefault::getInstance();
    save->setBoolForKey("soundEnabled", enabled);
    save->flush();
}
