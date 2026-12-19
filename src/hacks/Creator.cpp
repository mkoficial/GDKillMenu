// Modulo Creator / Editor: Verify Hack, Keep Grid on Playtest. (Hide Editor UI: utils/Effects.cpp.)
// Pendentes por falta de binding: Smooth Editor, Zoom Bypass (ver TODO.md).
//
// Hooks deste arquivo:
//   PlayLayer::setupHasCompleted, LevelEditorLayer::onPlaytest
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>

#include "../utils/Hacks.hpp"

using namespace geode::prelude;

// ---- Verify Hack ----
// Ao iniciar um nivel do EDITOR, marca-o como verificado (flag local do nivel).
class $modify(KmCreatorPlayLayer, PlayLayer) {
    $override
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        if (km::state::on(km::H::VerifyHack) && m_level && m_level->m_levelType == GJLevelType::Editor) {
            m_level->m_isVerified = 1;
            m_level->m_isVerifiedRaw = true;
        }
    }
};

// ---- Keep Grid on Playtest ----
class $modify(KmCreatorEditorLayer, LevelEditorLayer) {
    $override
    void onPlaytest() {
        if (km::state::on(km::H::KeepGrid)) m_hideGridOnPlay = false;
        LevelEditorLayer::onPlaytest();
    }
};
