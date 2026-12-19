// Modulo QoL: presets e toggles rapidos. (Persistencia: utils/State.cpp; busca/filtro e UI: menu/KillMenu.cpp.)
#include "QoL.hpp"

#include <Geode/Geode.hpp>
#include <Geode/ui/Notification.hpp>
#include <initializer_list>

#include "../utils/Hacks.hpp"

using namespace geode::prelude;

namespace km::presets {

const char* name(Preset p) {
    switch (p) {
        case Preset::Clean: return "Clean";
        case Preset::Practice: return "Practice";
        case Preset::Showcase: return "Showcase";
        case Preset::Creator: return "Creator";
        default: return "?";
    }
}

static void setOnly(std::initializer_list<H> enabled) {
    for (int i = 0; i < kHackCount; ++i) {
        auto h = static_cast<H>(i);
        if (info(h).status == Status::Pending) continue;
        bool want = false;
        for (auto e : enabled) if (e == h) want = true;
        state::set(h, want);
    }
}

void apply(Preset p) {
    switch (p) {
        case Preset::Clean:
            setOnly({H::SafeMode});
            break;
        case Preset::Practice:
            setOnly({H::SafeMode, H::AutoPractice, H::PracticeMusic, H::Hitboxes});
            break;
        case Preset::Showcase:
            setOnly({H::SafeMode, H::HideAttempts, H::HidePauseMenu, H::ShowFPS});
            break;
        case Preset::Creator:
            setOnly({H::SafeMode, H::KeepGrid, H::TextLengthBypass, H::CharFilterBypass});
            break;
        default: break;
    }
}

} // namespace km::presets

namespace km::quick {

static void toggle(H h) {
    bool v = !state::on(h);
    state::set(h, v);
    std::string text = std::string(info(h).name) + (v ? ": ON" : ": OFF");
    Notification::create(text, v ? NotificationIcon::Success : NotificationIcon::Info, 1.2f)->show();
}

void toggleNoClip() { toggle(H::NoClip); }
void toggleHitboxes() { toggle(H::Hitboxes); }
void toggleSpeedhack() { toggle(H::Speedhack); }

} // namespace km::quick
