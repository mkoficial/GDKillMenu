#pragma once
// Tabela central de hacks do Kill Menu + estado thread-safe.
// Regra: hack sem binding validado no GD 2.2091 / Geode 6.1.0 fica como Status::Pending
// (toggle desabilitado no menu, nenhum hook/offset inventado). Ver TODO.md.

#include <array>
#include <atomic>
#include <string>

namespace km {

enum class Category : int {
    Player = 0, Bypass, Visual, Creator, QoL,
    Category1, Category2, Category3, Category4,
    Count
};

enum class Status : int {
    Active,        // implementado com bindings validados
    Experimental,  // implementado, mas comportamento depende de heuristica (testar in-game)
    Pending        // sem binding seguro: desabilitado e documentado
};

enum class H : int {
    // Player / Gameplay
    NoClip, SafeMode, JumpHack, Speedhack, SolidWave, PracticeMusic, AutoPractice, AutoPracticeCoins,
    // Bypass / Unlocks
    PracticeBypass, IconBypass, TextLengthBypass, CharFilterBypass, CopyHack,
    // Visual / UI
    HideAttempts, HidePauseMenu, NoParticles, NoShaders, NoGlow, Hitboxes, Trajectory,
    FPSBypass, ShowFPS, CustomHitboxColors,
    // Creator / Editor
    VerifyHack, SmoothEditor, ZoomBypass, KeepGrid, HideEditorUI,
    // Template categories: generic disabled slots for future implementations.
    Category1Hack1, Category1Hack2, Category1Hack3, Category1Hack4,
    Category2Hack1, Category2Hack2, Category2Hack3, Category2Hack4,
    Category3Hack1, Category3Hack2, Category3Hack3, Category3Hack4,
    Category4Hack1, Category4Hack2, Category4Hack3, Category4Hack4,
    Count
};

constexpr int kHackCount = static_cast<int>(H::Count);

struct ValueSpec {
    float def;
    float min;
    float max;
    float step;
    const char* unit;
    int decimals;
};

inline constexpr ValueSpec kSpeedSpec{1.f, 0.1f, 3.f, 0.1f, "x", 2};
inline constexpr ValueSpec kFpsSpec{240.f, 30.f, 960.f, 30.f, " FPS", 0};
// Valores do botao flutuante (usados na aba QoL)
inline constexpr ValueSpec kButtonScaleSpec{1.f, 0.5f, 1.5f, 0.1f, "x", 1};
inline constexpr ValueSpec kButtonOpacitySpec{0.85f, 0.2f, 1.f, 0.05f, "", 2};

struct HackInfo {
    H id;
    const char* key;
    const char* name;
    const char* desc;
    Category cat;
    Status status;
    const char* note;        // motivo quando Pending
    const ValueSpec* value;  // != nullptr => hack tem valor numerico (stepper)
};

// OBS: textos da UI sem acentos (bigFont/chatFont do GD nao renderizam bem acentuacao).
inline constexpr HackInfo kHacks[] = {
    // ---------------- Player / Gameplay ----------------
    {H::NoClip, "noclip", "NoClip", "Atravessa espinhos e blocos sem morrer.",
     Category::Player, Status::Active, nullptr, nullptr},
    {H::SafeMode, "safe_mode", "Safe Mode", "Com hacks ativos, nao salva progresso ao completar o nivel.",
     Category::Player, Status::Active, nullptr, nullptr},
    {H::JumpHack, "jump_hack", "Jump Hack", "Pula no ar (cubo/bola/robo; nao afeta nave e dart).",
     Category::Player, Status::Active, nullptr, nullptr},
    {H::Speedhack, "speedhack", "Speedhack", "Multiplicador de velocidade do jogo (time scale).",
     Category::Player, Status::Active, nullptr, &kSpeedSpec},
    {H::SolidWave, "solid_wave", "Solid Wave", "Rastro da wave sempre solido.",
     Category::Player, Status::Active, nullptr, nullptr},
    {H::PracticeMusic, "practice_music", "Practice Music Hack", "Toca a musica normal do nivel no Practice.",
     Category::Player, Status::Experimental, nullptr, nullptr},
    {H::AutoPractice, "auto_practice", "Auto Practice", "Entra no modo Practice ao iniciar o nivel.",
     Category::Player, Status::Experimental, nullptr, nullptr},
    {H::AutoPracticeCoins, "auto_practice_coins", "Auto Practice Coins", "Coleta moedas no Practice.",
     Category::Player, Status::Pending, "Sem binding validado da flag de moedas.", nullptr},

    // ---------------- Bypass / Unlocks ----------------
    {H::PracticeBypass, "practice_bypass", "Practice Bypass", "Libera Practice onde e bloqueado.",
     Category::Bypass, Status::Pending, "Checagens inline no Windows (nao hookavel).", nullptr},
    {H::IconBypass, "icon_bypass", "Icon Bypass", "Todos os icones/cores aparecem desbloqueados.",
     Category::Bypass, Status::Active, nullptr, nullptr},
    {H::TextLengthBypass, "text_length_bypass", "Text Length Bypass", "Remove o limite de caracteres dos campos de texto.",
     Category::Bypass, Status::Active, nullptr, nullptr},
    {H::CharFilterBypass, "char_filter_bypass", "Character Filter Bypass", "Remove filtro de caracteres e de palavroes.",
     Category::Bypass, Status::Experimental, nullptr, nullptr},
    {H::CopyHack, "copy_hack", "Copy Hack", "Permite copiar niveis online (ao abrir o nivel).",
     Category::Bypass, Status::Experimental, nullptr, nullptr},

    // ---------------- Visual / UI ----------------
    {H::HideAttempts, "hide_attempts", "Hide Attempts", "Esconde o contador de tentativas.",
     Category::Visual, Status::Active, nullptr, nullptr},
    {H::HidePauseMenu, "hide_pause_menu", "Hide Pause Menu", "Esconde o menu de pause (para gravar).",
     Category::Visual, Status::Active, nullptr, nullptr},
    {H::NoParticles, "no_particles", "No Particles", "Remove particulas.",
     Category::Visual, Status::Pending, "CCParticleSystem sem binding hookavel no 2.2091.", nullptr},
    {H::NoShaders, "no_shaders", "No Shaders", "Desativa shaders de fase.",
     Category::Visual, Status::Pending, "Semantica de ShaderLayer::visit nao validada (risco de tela preta).", nullptr},
    {H::NoGlow, "no_glow", "No Glow", "Remove o glow dos objetos (vale para niveis abertos depois).",
     Category::Visual, Status::Active, nullptr, nullptr},
    {H::Hitboxes, "hitboxes", "Show Hitboxes", "Mostra hitboxes no jogo.",
     Category::Visual, Status::Active, nullptr, nullptr},
    {H::Trajectory, "trajectory", "Trajectory", "Mostra trajetoria do jogador.",
     Category::Visual, Status::Pending, "Exige simulacao de fisica propria (sem binding pronto).", nullptr},
    {H::FPSBypass, "fps_bypass", "FPS Bypass", "Define o limite de FPS.",
     Category::Visual, Status::Active, nullptr, &kFpsSpec},
    {H::ShowFPS, "show_fps", "Show FPS", "Mostra o contador de FPS do cocos.",
     Category::Visual, Status::Active, nullptr, nullptr},
    {H::CustomHitboxColors, "custom_hitbox_colors", "Custom Hitbox Colors", "Cores personalizadas de hitbox.",
     Category::Visual, Status::Pending, "Cores sao fixas no desenho de debug do GD (sem binding).", nullptr},

    // ---------------- Creator / Editor ----------------
    {H::VerifyHack, "verify_hack", "Verify Hack", "Marca o nivel do editor como verificado ao iniciar.",
     Category::Creator, Status::Experimental, nullptr, nullptr},
    {H::SmoothEditor, "smooth_editor", "Smooth Editor", "Rolagem suave no editor.",
     Category::Creator, Status::Pending, "Sem binding validado.", nullptr},
    {H::ZoomBypass, "zoom_bypass", "Zoom Bypass", "Remove limites de zoom do editor.",
     Category::Creator, Status::Pending, "Clamp de zoom e inline no Windows.", nullptr},
    {H::KeepGrid, "keep_grid", "Keep Grid on Playtest", "Mantem a grade ao dar playtest.",
     Category::Creator, Status::Experimental, nullptr, nullptr},
    {H::HideEditorUI, "hide_editor_ui", "Hide Editor UI", "Esconde a UI do editor (nao persiste).",
     Category::Creator, Status::Active, nullptr, nullptr},

    // ---------------- Template categories ----------------
    {H::Category1Hack1, "category_1_hack_1", "Hack 1", "Template para programar um hack.",
     Category::Category1, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category1Hack2, "category_1_hack_2", "Hack 2", "Template para programar um hack.",
     Category::Category1, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category1Hack3, "category_1_hack_3", "Hack 3", "Template para programar um hack.",
     Category::Category1, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category1Hack4, "category_1_hack_4", "Hack 4", "Template para programar um hack.",
     Category::Category1, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category2Hack1, "category_2_hack_1", "Hack 1", "Template para programar um hack.",
     Category::Category2, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category2Hack2, "category_2_hack_2", "Hack 2", "Template para programar um hack.",
     Category::Category2, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category2Hack3, "category_2_hack_3", "Hack 3", "Template para programar um hack.",
     Category::Category2, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category2Hack4, "category_2_hack_4", "Hack 4", "Template para programar um hack.",
     Category::Category2, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category3Hack1, "category_3_hack_1", "Hack 1", "Template para programar um hack.",
     Category::Category3, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category3Hack2, "category_3_hack_2", "Hack 2", "Template para programar um hack.",
     Category::Category3, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category3Hack3, "category_3_hack_3", "Hack 3", "Template para programar um hack.",
     Category::Category3, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category3Hack4, "category_3_hack_4", "Hack 4", "Template para programar um hack.",
     Category::Category3, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category4Hack1, "category_4_hack_1", "Hack 1", "Template para programar um hack.",
     Category::Category4, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category4Hack2, "category_4_hack_2", "Hack 2", "Template para programar um hack.",
     Category::Category4, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category4Hack3, "category_4_hack_3", "Hack 3", "Template para programar um hack.",
     Category::Category4, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
    {H::Category4Hack4, "category_4_hack_4", "Hack 4", "Template para programar um hack.",
     Category::Category4, Status::Pending, "Template inativo: implemente o hack antes de habilita-lo.", nullptr},
};

constexpr bool hackTableOrderOk() {
    for (int i = 0; i < kHackCount; ++i) {
        if (static_cast<int>(kHacks[i].id) != i) return false;
    }
    return true;
}
static_assert(sizeof(kHacks) / sizeof(kHacks[0]) == kHackCount, "kHacks precisa ter 1 entrada por H");
static_assert(hackTableOrderOk(), "kHacks precisa estar na mesma ordem do enum H");

inline HackInfo const& info(H h) { return kHacks[static_cast<int>(h)]; }

inline const char* categoryName(Category c) {
    switch (c) {
        case Category::Player: return "Player";
        case Category::Bypass: return "Bypass";
        case Category::Visual: return "Visual";
        case Category::Creator: return "Creator";
        case Category::QoL: return "QoL";
        case Category::Category1: return "Categoria 1";
        case Category::Category2: return "Categoria 2";
        case Category::Category3: return "Categoria 3";
        case Category::Category4: return "Categoria 4";
        default: return "?";
    }
}

// Estado global (atomicos: leitura sem lock nos hooks quentes, p.ex. PlayerObject::update).
extern std::array<std::atomic<bool>, kHackCount> gHackOn;
extern std::array<std::atomic<float>, kHackCount> gHackVal;

struct ButtonCfg {
    bool visible = true;
    bool hideInLevel = false;
    float x = 0.045f;       // posicao como fracao da tela (independe da resolucao)
    float y = 0.70f;
    float scale = 1.f;
    float opacity = 0.85f;
};

namespace state {
    void load();                              // le config salva (chamar no Loaded)
    inline bool on(H h) { return gHackOn[static_cast<int>(h)].load(std::memory_order_relaxed); }
    inline float value(H h) { return gHackVal[static_cast<int>(h)].load(std::memory_order_relaxed); }
    void set(H h, bool v);                    // persiste + aplica efeitos
    void setValue(H h, float v);              // persiste + aplica efeitos
    bool cheating();                          // algum hack que invalida progresso esta ativo?
    ButtonCfg button();
    void setButton(ButtonCfg const& cfg);     // persiste
}

} // namespace km
