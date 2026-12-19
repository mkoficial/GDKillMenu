#pragma once

namespace km::presets {
    enum class Preset : int { Clean = 0, Practice, Showcase, Creator, Count };
    const char* name(Preset p);
    // Liga/desliga conjuntos de hacks. Hacks Pending nunca sao tocados.
    void apply(Preset p);
}

namespace km::quick {
    // Atalhos rapidos de PC (F2/F3/F4): alterna o hack e mostra uma notificacao.
    void toggleNoClip();
    void toggleHitboxes();
    void toggleSpeedhack();
}
