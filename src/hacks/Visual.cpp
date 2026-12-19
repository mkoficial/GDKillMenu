// Modulo Visual / UI: Hide Attempts, Hide Pause Menu, No Glow, Show Hitboxes.
// (FPS Bypass e Show FPS: utils/Effects.cpp. Pendentes: No Particles, No Shaders, Trajectory, Custom Hitbox Colors.)
//
// Hooks deste arquivo:
//   PlayLayer::resetLevel, PlayLayer::shouldDrawDebugHitboxes, GJBaseGameLayer::updateDebugDraw,
//   PauseLayer::customSetup, GameObject::addGlow
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/GameObject.hpp>

#include "../utils/Hacks.hpp"

using namespace geode::prelude;

class $modify(KmVisualPlayLayer, PlayLayer) {
    // ---- Hide Attempts ----
    $override
    void resetLevel() {
        PlayLayer::resetLevel();
        if (km::state::on(km::H::HideAttempts) && m_attemptLabel) {
            m_attemptLabel->setVisible(false);
        }
    }

    // ---- Show Hitboxes (parte 1: o PlayLayer passa a pedir desenho de hitboxes) ----
    $override
    bool shouldDrawDebugHitboxes() {
        if (km::state::on(km::H::Hitboxes)) return true;
        return PlayLayer::shouldDrawDebugHitboxes();
    }
};

// ---- Show Hitboxes (parte 2: liga o debug draw) ----
class $modify(KmVisualBaseGameLayer, GJBaseGameLayer) {
    $override
    void updateDebugDraw() {
        bool force = km::state::on(km::H::Hitboxes);
        if (force) m_isDebugDrawEnabled = true;
        GJBaseGameLayer::updateDebugDraw();
        if (force && m_debugDrawNode) m_debugDrawNode->setVisible(true);
    }
};

// ---- Hide Pause Menu ----
class $modify(KmVisualPauseLayer, PauseLayer) {
    $override
    void customSetup() {
        PauseLayer::customSetup();
        if (km::state::on(km::H::HidePauseMenu)) this->setVisible(false);
    }
};

// ---- No Glow (aplica a objetos criados depois de ativar; reentre no nivel) ----
class $modify(KmVisualGameObject, GameObject) {
    $override
    void addGlow(std::string frame) {
        if (km::state::on(km::H::NoGlow)) return;
        GameObject::addGlow(std::move(frame));
    }
};
