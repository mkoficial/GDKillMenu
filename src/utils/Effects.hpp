#pragma once
#include "Hacks.hpp"

namespace km::effects {
    // Aplica o efeito "ao vivo" de um hack (speedhack, FPS, UI do editor...). Seguro chamar a qualquer momento.
    void apply(H h);
    // Chamado uma vez quando o jogo esta pronto (MenuLayer::init).
    void applyAll();
}
