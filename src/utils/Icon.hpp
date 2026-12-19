#pragma once
#include <Geode/Geode.hpp>

namespace km::icon {
    // true se a textura nativa do Death Tracker foi resolvida (nome do frame descoberto/aprendido).
    bool hasNativeFrame();
    // Sprite com a textura nativa do Death Tracker, ou nullptr (o chamador monta o fallback).
    cocos2d::CCSprite* createNative();
    // "Aprende" o frame real a partir do botao do Death Tracker do LevelSelectLayer (nome varia por plataforma).
    bool learnFromButton(CCMenuItemSpriteExtra* button);
}
