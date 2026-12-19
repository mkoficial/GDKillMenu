#include "FloatingButton.hpp"
#include "KillMenu.hpp"

#include "../hacks/QoL.hpp"
#include "../utils/Hacks.hpp"
#include "../utils/Icon.hpp"

#include <Geode/ui/OverlayManager.hpp>
#include <Geode/binding/PlayLayer.hpp>
#include <Geode/binding/MenuLayer.hpp>

#include <algorithm>
#include <cmath>

using namespace geode::prelude;

namespace km {

namespace {
    constexpr float kSize = 38.f;         // tamanho base do botao (pixels de design do GD)
    constexpr float kDragThreshold = 9.f; // acima disso o toque vira "arrastar"
}

FloatingButton* FloatingButton::get() { return s_instance; }

FloatingButton* FloatingButton::ensure() {
    if (s_instance) return s_instance;
    auto ret = new FloatingButton();
    if (ret->init()) {
        ret->autorelease();
        if (auto overlay = OverlayManager::get()) {
            overlay->addChild(ret, 10000);
            s_instance = ret;
            return ret;
        }
        return nullptr; // sem overlay: autorelease limpa o objeto
    }
    delete ret;
    return nullptr;
}

FloatingButton::~FloatingButton() {
    if (s_instance == this) s_instance = nullptr;
}

bool FloatingButton::init() {
    if (!CCLayer::init()) return false;
    this->setID("floating-button"_spr);

    m_btn = CCNodeRGBA::create();
    m_btn->setContentSize({kSize, kSize});
    m_btn->setAnchorPoint({.5f, .5f});
    m_btn->setCascadeOpacityEnabled(true);
    this->addChild(m_btn);

    this->buildIcon();
    this->setTouchEnabled(true);
    this->setKeyboardEnabled(true);
    this->schedule(schedule_selector(FloatingButton::tick), 0.25f);
    this->applyConfig();
    return true;
}

void FloatingButton::buildIcon() {
    if (m_icon) {
        m_icon->removeFromParent();
        m_icon = nullptr;
    }
    m_hasNative = false;

    CCNode* icon = nullptr;
    if (auto native = icon::createNative()) {
        float biggest = std::max(native->getContentWidth(), native->getContentHeight());
        if (biggest > 0.f) native->setScale(kSize / biggest);
        icon = native;
        m_hasNative = true;
    } else {
        // Fallback seguro: circulo verde nativo + "K". Nunca quebra se o frame do Death Tracker variar.
        auto holder = CCNode::create();
        holder->setContentSize({kSize, kSize});
        if (auto bg = CCSprite::createWithSpriteFrameName("GJ_button_01.png")) {
            float biggest = std::max(bg->getContentWidth(), bg->getContentHeight());
            if (biggest > 0.f) bg->setScale(kSize / biggest);
            bg->setPosition({kSize / 2.f, kSize / 2.f});
            holder->addChild(bg);
        }
        auto label = CCLabelBMFont::create("K", "goldFont.fnt");
        label->setScale(.8f);
        label->setPosition({kSize / 2.f, kSize / 2.f + 1.f});
        holder->addChild(label);
        icon = holder;
    }
    icon->setPosition({kSize / 2.f, kSize / 2.f});
    m_btn->addChild(icon);
    m_icon = icon;
}

void FloatingButton::refreshIcon() {
    this->buildIcon();
}

void FloatingButton::applyConfig() {
    auto cfg = state::button();
    auto win = CCDirector::get()->getWinSize();
    m_lastWin = win;
    m_baseScale = cfg.scale;
    m_btn->setScale(m_baseScale);
    m_btn->setOpacity(static_cast<GLubyte>(std::clamp(cfg.opacity, 0.f, 1.f) * 255.f));
    m_btn->setPosition({win.width * cfg.x, win.height * cfg.y});
    m_btn->setVisible(cfg.visible);
}

void FloatingButton::resetPosition() {
    auto cfg = state::button();
    ButtonCfg def;
    cfg.x = def.x;
    cfg.y = def.y;
    state::setButton(cfg);
    this->applyConfig();
}

void FloatingButton::tick(float) {
    auto cfg = state::button();
    // No menu principal o botao sempre aparece: garante um caminho de volta no celular.
    auto scene = CCDirector::get()->getRunningScene();
    bool inMainMenu = scene && scene->getChildByType<MenuLayer>(0) != nullptr;
    bool hide = (!cfg.visible && !inMainMenu) || (cfg.hideInLevel && PlayLayer::get() != nullptr);
    m_btn->setVisible(!hide);

    auto win = CCDirector::get()->getWinSize();
    if (win.width != m_lastWin.width || win.height != m_lastWin.height) {
        this->applyConfig(); // janela redimensionada / rotacao de tela
    }

    // Tenta resolver o frame nativo do Death Tracker de tempos em tempos (a cada ~2s).
    if (!m_hasNative && (++m_ticks % 8 == 0) && icon::hasNativeFrame()) {
        this->buildIcon();
    }
}

void FloatingButton::registerWithTouchDispatcher() {
    // Prioridade acima de popups (-500) para o botao continuar tocavel com o menu aberto.
    CCTouchDispatcher::get()->addTargetedDelegate(this, -600, true);
}

bool FloatingButton::ccTouchBegan(CCTouch* touch, CCEvent*) {
    if (!m_btn || !m_btn->isVisible()) return false;
    auto local = m_btn->convertToNodeSpace(touch->getLocation());
    auto size = m_btn->getContentSize();
    CCRect hit(-8.f, -8.f, size.width + 16.f, size.height + 16.f); // margem extra p/ dedo
    if (!hit.containsPoint(local)) return false;

    m_dragging = false;
    m_touchStart = touch->getLocation();
    m_btnStart = m_btn->getPosition();
    m_btn->stopAllActions();
    m_btn->runAction(CCScaleTo::create(.08f, m_baseScale * .88f));
    return true;
}

void FloatingButton::ccTouchMoved(CCTouch* touch, CCEvent*) {
    auto now = touch->getLocation();
    auto delta = now - m_touchStart;
    if (!m_dragging && std::hypot(delta.x, delta.y) > kDragThreshold) m_dragging = true;
    if (!m_dragging) return;

    auto win = CCDirector::get()->getWinSize();
    float x = std::clamp(m_btnStart.x + delta.x, kSize * .5f, win.width - kSize * .5f);
    float y = std::clamp(m_btnStart.y + delta.y, kSize * .5f, win.height - kSize * .5f);
    m_btn->setPosition({x, y});
}

void FloatingButton::ccTouchEnded(CCTouch*, CCEvent*) {
    m_btn->stopAllActions();
    m_btn->runAction(CCScaleTo::create(.08f, m_baseScale));
    if (m_dragging) {
        auto win = CCDirector::get()->getWinSize();
        auto pos = m_btn->getPosition();
        auto cfg = state::button();
        cfg.x = std::clamp(pos.x / win.width, 0.f, 1.f);
        cfg.y = std::clamp(pos.y / win.height, 0.f, 1.f);
        state::setButton(cfg);
        m_dragging = false;
        return;
    }
    KillMenu::toggle();
}

void FloatingButton::ccTouchCancelled(CCTouch*, CCEvent*) {
    m_dragging = false;
    m_btn->stopAllActions();
    m_btn->runAction(CCScaleTo::create(.08f, m_baseScale));
}

void FloatingButton::keyDown(enumKeyCodes key, double) {
    switch (key) {
        case KEY_Insert:
            KillMenu::toggle();
            break;
        case KEY_F1: {
            auto cfg = state::button();
            cfg.visible = !cfg.visible;
            state::setButton(cfg);
            this->applyConfig();
        } break;
        case KEY_F2: quick::toggleNoClip(); break;
        case KEY_F3: quick::toggleHitboxes(); break;
        case KEY_F4: quick::toggleSpeedhack(); break;
        default: break;
    }
}

} // namespace km
