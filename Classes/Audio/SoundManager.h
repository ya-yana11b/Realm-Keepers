#pragma once

#include "../Game/LevelData.h"
#include <string>

// Окремі музичні теми та звукові ефекти двох світів.
// Обидва налаштування (Music і Sound) зберігаються незалежно.
class SoundManager
{
public:
    // Викликати під час входу в кожну сцену: одна й та сама тема не перезапускається.
    static void playMusic(World world);
    static void playEffect(const std::string& file, float volume = 1.0f);

    static void playClick();
    static void playStep(World world);
    static void playPush();
    static void playBloom();
    static void playCrystalActivate();
    static void playVictory();
    static void playStuck();
    static void playPortalOpen();
    static void playWorldComplete(World world);

    static bool musicEnabled();
    static bool soundEnabled();
    static void setMusicEnabled(bool enabled);
    static void setSoundEnabled(bool enabled);

private:
    static int musicId;
    static World selectedMusicWorld;
    static World playingMusicWorld;
};
