#include "Effects.hpp"

#include <Geode/Geode.hpp>
#include <Geode/binding/PauseLayer.hpp>
#include <Geode/binding/EditorUI.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/GameManager.hpp>

using namespace geode::prelude;

namespace km::effects {

namespace {
    bool gReady = false;
    float gOrigFps = 0.f;

    void applySpeed() {
        float v = state::on(H::Speedhack) ? state::value(H::Speedhack) : 1.f;
        if (auto scheduler = CCDirector::get()->getScheduler()) {
            scheduler->setTimeScale(v);
        }
    }

    void applyFps() {
        auto gm = GameManager::get();
        if (!gm) return;
        if (state::on(H::FPSBypass)) {
            if (gOrigFps <= 0.f) gOrigFps = gm->m_customFPSTarget;
            float fps = std::max(1.f, state::value(H::FPSBypass));
            gm->m_customFPSTarget = fps;
            gm->updateCustomFPS();
            CCDirector::get()->setAnimationInterval(1.0 / static_cast<double>(fps));
        } else if (gOrigFps > 0.f) {
            gm->m_customFPSTarget = gOrigFps;
            gm->updateCustomFPS();
            gOrigFps = 0.f;
        }
    }

    void applyHidePause() {
        if (auto scene = CCDirector::get()->getRunningScene()) {
            if (auto pause = scene->getChildByType<PauseLayer>(0)) {
                pause->setVisible(!state::on(H::HidePauseMenu));
            }
        }
    }

    void applyHideEditorUI() {
        // So mexe na UI se o editor estiver realmente aberto.
        if (!LevelEditorLayer::get()) return;
        if (auto ui = EditorUI::get()) {
            ui->showUI(!state::on(H::HideEditorUI));
        }
    }
}

void apply(H h) {
    if (!gReady) return;
    switch (h) {
        case H::Speedhack: applySpeed(); break;
        case H::FPSBypass: applyFps(); break;
        case H::ShowFPS: CCDirector::get()->setDisplayStats(state::on(H::ShowFPS)); break;
        case H::HidePauseMenu: applyHidePause(); break;
        case H::HideEditorUI: applyHideEditorUI(); break;
        default: break; // demais hacks agem via hooks
    }
}

void applyAll() {
    gReady = true;
    apply(H::Speedhack);
    apply(H::FPSBypass);
    apply(H::ShowFPS);
}

} // namespace km::effects
