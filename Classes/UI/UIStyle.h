#pragma once

#include "cocos2d.h"
#include "../Audio/SoundManager.h"
#include <string>

// Спільне оформлення тексту й кнопок у всіх сценах.
namespace UIStyle
{
    // All round navigation and game buttons are 128x128 PNG.
    // A common scale keeps Back, Home, Undo, Restart, Pause and Next consistent.
    constexpr float ROUND_ICON_SCALE = 0.80f;

    inline std::string font()
    {
        return "fonts/Fredoka-SemiBold.ttf";
    }

    // Створюємо коричневий напис. width потрібна для довшого тексту.
    inline cocos2d::Label* label(const std::string& text,
                                 int size, int width = 0)
    {
        auto result = cocos2d::Label::createWithTTF(
            text, font(), size,
            cocos2d::Size(width, 0), cocos2d::TextHAlignment::CENTER
        );
        result->setTextColor(cocos2d::Color4B(92, 51, 23, 255));
        return result;
    }

    // Спочатку анімація натискання, потім виконання дії.
    // Застосовується автоматично до кожної кнопки.
    inline cocos2d::ccMenuCallback withPress(
        const cocos2d::ccMenuCallback& action)
    {
        return [action](cocos2d::Ref* sender)
        {
            SoundManager::playClick();
            auto item = static_cast<cocos2d::MenuItem*>(sender);
            float scale = item->getScale();
            item->setEnabled(false);

            item->runAction(cocos2d::Sequence::create(
                cocos2d::ScaleTo::create(0.08f, scale * 0.90f),
                cocos2d::ScaleTo::create(0.10f, scale),
                cocos2d::CallFunc::create([item, action]()
                {
                    item->setEnabled(true);
                    if (action)
                        action(item);
                }),
                nullptr
            ));
        };
    }

    // Піктограма сама отримує затемнення й анімацію натискання.
    inline cocos2d::MenuItemSprite* icon(
        const std::string& image, const cocos2d::ccMenuCallback& action)
    {
        auto normal = cocos2d::Sprite::create(image);
        auto pressed = cocos2d::Sprite::create(image);
        pressed->setColor(cocos2d::Color3B(220, 220, 220));
        return cocos2d::MenuItemSprite::create(normal, pressed, withPress(action));
    }

    // Shared size only for the 128x128 round buttons. Level tiles and
    // horizontal wooden buttons intentionally keep their own dimensions.
    inline cocos2d::MenuItemSprite* roundIcon(
        const std::string& image, const cocos2d::ccMenuCallback& action)
    {
        auto item = icon(image, action);
        item->setScale(ROUND_ICON_SCALE);
        return item;
    }

    // Текст і дію дерев'яної кнопки задаємо в C++, не в PNG.
    inline cocos2d::MenuItemSprite* button(
        const std::string& text,
        const cocos2d::ccMenuCallback& action,
        float scale = 0.15f,
        int fontSize = 175,
        cocos2d::Label** labelOut = nullptr)
    {
        auto item = icon("UI/MainMenu/btn_blank.png", action);
        item->setScale(scale);

        auto caption = label(text, fontSize);
        auto size = item->getContentSize();
        caption->setPosition(cocos2d::Vec2(size.width / 2, size.height / 2));
        item->addChild(caption);

        if (labelOut)
            *labelOut = caption;

        return item;
    }
}
