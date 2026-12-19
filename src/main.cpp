// Kill Menu - ponto de entrada.
// Hooks deste arquivo: MenuLayer::init, LevelSelectLayer::init.
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/LevelSelectLayer.hpp>

#include "menu/FloatingButton.hpp"
#include "utils/Effects.hpp"
#include "utils/Hacks.hpp"
#include "utils/Icon.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    km::state::load();
}

class $modify(KmMenuLayer, MenuLayer) {
    $override
    bool init() {
        if (!MenuLayer::init()) return false;

        // Efeitos "ao vivo" (speedhack, FPS...) so depois que o jogo esta pronto.
        static bool applied = false;
        if (!applied) {
            applied = true;
            km::effects::applyAll();
        }

        km::FloatingButton::ensure();
        return true;
    }
};

// O botao do Death Tracker do GD e a fonte da textura nativa: aprendemos o nome real do frame em runtime
// (o nome pode variar entre plataformas), sem depender de strings fixas.
class $modify(KmLevelSelectLayer, LevelSelectLayer) {
    $override
    bool init(int page) {
        if (!LevelSelectLayer::init(page)) return false;
        if (km::icon::learnFromButton(m_deathTrackerButton)) {
            if (auto fb = km::FloatingButton::get()) fb->refreshIcon();
        }
        return true;
    }
};
