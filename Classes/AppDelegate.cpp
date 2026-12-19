/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#include "AppDelegate.h"
#include "Scenes/MainMenuScene.h"

#define USE_AUDIO_ENGINE 1
// #define USE_SIMPLE_AUDIO_ENGINE 1

#if USE_AUDIO_ENGINE && USE_SIMPLE_AUDIO_ENGINE
#error "Don't use AudioEngine and SimpleAudioEngine at the same time. Please just select one in your game!"
#endif

#if USE_AUDIO_ENGINE
#include "audio/include/AudioEngine.h"
using namespace cocos2d::experimental;
#elif USE_SIMPLE_AUDIO_ENGINE
#include "audio/include/SimpleAudioEngine.h"
using namespace CocosDenshion;
#endif

USING_NS_CC;

AppDelegate::AppDelegate()
{
}

AppDelegate::~AppDelegate()
{
    // Не викликаємо AudioEngine::end() тут: Scheduler уже може бути знищений.
    // Очищення аудіо при закритті вікна потребує окремого lifecycle-рішення.
}

// if you want a different context, modify the value of glContextAttrs
// it will affect all platforms
void AppDelegate::initGLContextAttrs()
{
    // set OpenGL context attributes: red,green,blue,alpha,depth,stencil,multisamplesCount
    GLContextAttrs glContextAttrs = {8, 8, 8, 8, 24, 8, 0};

    GLView::setGLContextAttrs(glContextAttrs);
}

// if you want to use the package manager to install more packages,  
// don't modify or remove this function
static int register_all_packages()
{
    return 0; //flag for packages manager
}

bool AppDelegate::applicationDidFinishLaunching()
{
    auto director = Director::getInstance();
    auto glview = director->getOpenGLView();

    if (!glview)
    {
        // Одразу відкриваємо гру на весь екран.
        glview = GLViewImpl::createWithFullScreen("Realm Keepers: The Lost Magic");
        director->setOpenGLView(glview);
    }

    // Приховуємо лічильник FPS.
    director->setDisplayStats(false);

    // 60 кадрів за секунду.
    director->setAnimationInterval(1.0f / 60);

    // Роздільність гри, як у прикладі.
    glview->setDesignResolutionSize(
        1920, 1080,
        ResolutionPolicy::SHOW_ALL
    );

    // Без додаткового масштабування ресурсів.
    director->setContentScaleFactor(1.0f);

    register_all_packages();


    // create a scene. it's an autorelease object
    auto scene = MainMenuScene::createScene();

    // run
    // Плавна поява головного меню після запуску гри.
    director->runWithScene(TransitionFade::create(0.55f, scene));

#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
    // F11 працює в усіх сценах: меню, вибір рівнів та гра.
    auto keyboard = EventListenerKeyboard::create();
    keyboard->onKeyPressed = [this](EventKeyboard::KeyCode key, Event*)
    {
        if (key != EventKeyboard::KeyCode::KEY_F11 || f11Pressed)
            return;

        f11Pressed = true;
        auto view = static_cast<GLViewImpl*>(
            Director::getInstance()->getOpenGLView());

        if (isFullscreen)
            view->setWindowed(1280, 720);
        else
            view->setFullscreen();

        isFullscreen = !isFullscreen;
        view->setDesignResolutionSize(1920, 1080, ResolutionPolicy::SHOW_ALL);
    };

    keyboard->onKeyReleased = [this](EventKeyboard::KeyCode key, Event*)
    {
        if (key == EventKeyboard::KeyCode::KEY_F11)
            f11Pressed = false;
    };

    director->getEventDispatcher()->addEventListenerWithFixedPriority(keyboard, 1);
#endif

    return true;
}

// This function will be called when the app is inactive. Note, when receiving a phone call it is invoked.
void AppDelegate::applicationDidEnterBackground() {
    Director::getInstance()->stopAnimation();

#if USE_AUDIO_ENGINE
    AudioEngine::pauseAll();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::getInstance()->pauseBackgroundMusic();
    SimpleAudioEngine::getInstance()->pauseAllEffects();
#endif
}

// this function will be called when the app is active again
void AppDelegate::applicationWillEnterForeground() {
    Director::getInstance()->startAnimation();

#if USE_AUDIO_ENGINE
    AudioEngine::resumeAll();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::getInstance()->resumeBackgroundMusic();
    SimpleAudioEngine::getInstance()->resumeAllEffects();
#endif
}
