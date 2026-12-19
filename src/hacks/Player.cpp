// Modulo Player / Gameplay: NoClip, Safe Mode, Jump Hack, Solid Wave, Practice Music, Auto Practice.
// (Speedhack e aplicado por utils/Effects.cpp via CCScheduler::setTimeScale, sem hook.)
//
// Hooks deste arquivo (cada funcao e hookada UMA unica vez no mod inteiro):
//   PlayLayer::destroyPlayer, PlayLayer::levelComplete, PlayLayer::startGame, PlayLayer::playPracticeMusic,
//   PlayerObject::update, HardStreak::updateStroke
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <Geode/modify/HardStreak.hpp>
#include <Geode/ui/Notification.hpp>

#include "../utils/Hacks.hpp"

using namespace geode::prelude;

class $modify(KmPlayerPlayLayer, PlayLayer) {
    // ---- NoClip ----
    $override
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        // Nunca bloqueia o "anticheat spike" do GD (evita comportamento quebrado de verificacao).
        if (object == m_anticheatSpike) {
            PlayLayer::destroyPlayer(player, object);
            return;
        }
        if (km::state::on(km::H::NoClip)) return;
        PlayLayer::destroyPlayer(player, object);
    }

    // ---- Safe Mode ----
    // Se hacks que invalidam progresso estao ativos, completa o nivel em "test mode":
    // o GD nao salva porcentagem/estrelas/moedas nem envia o score.
    $override
    void levelComplete() {
        bool block = km::state::on(km::H::SafeMode) && km::state::cheating();
        if (!block) {
            PlayLayer::levelComplete();
            return;
        }
        bool previous = m_isTestMode;
        m_isTestMode = true;
        PlayLayer::levelComplete();
        m_isTestMode = previous;
        Notification::create("Kill Menu: Safe Mode ativo - progresso nao salvo", NotificationIcon::Warning, 2.5f)->show();
    }

    // ---- Auto Practice ----
    $override
    void startGame() {
        PlayLayer::startGame();
        if (km::state::on(km::H::AutoPractice) && !m_isPracticeMode && !m_isTestMode) {
            this->togglePracticeMode(true);
        }
    }

    // ---- Practice Music Hack ----
    $override
    void playPracticeMusic() {
        if (km::state::on(km::H::PracticeMusic)) {
            this->startMusic(); // toca a musica normal do nivel em vez da faixa de practice
            return;
        }
        PlayLayer::playPracticeMusic();
    }
};

// ---- Jump Hack ----
class $modify(KmPlayerObject, PlayerObject) {
    $override
    void update(float dt) {
        // So dentro de um nivel (PlayLayer) e fora de modos de voo.
        if (km::state::on(km::H::JumpHack) && PlayLayer::get() && !m_isShip && !m_isDart) {
            m_isOnGround = true;
        }
        PlayerObject::update(dt);
    }
};

// ---- Solid Wave ----
class $modify(KmHardStreak, HardStreak) {
    $override
    void updateStroke(float dt) {
        if (km::state::on(km::H::SolidWave)) m_isSolid = true;
        HardStreak::updateStroke(dt);
    }
};
