#include "Hacks.hpp"
#include "Effects.hpp"

#include <Geode/Geode.hpp>
#include <cmath>
#include <mutex>

using namespace geode::prelude;

namespace km {

std::array<std::atomic<bool>, kHackCount> gHackOn{};
std::array<std::atomic<float>, kHackCount> gHackVal{};

namespace {
    std::mutex gButtonMutex;
    ButtonCfg gButton;

    std::string hackKey(H h) { return std::string("hack/") + info(h).key; }
    std::string valueKey(H h) { return std::string("value/") + info(h).key; }
    bool isTransient(H h) { return h == H::HideEditorUI; }
}

namespace state {

void load() {
    auto mod = Mod::get();
    for (int i = 0; i < kHackCount; ++i) {
        auto h = static_cast<H>(i);
        bool def = (h == H::SafeMode); // Safe Mode vem ligado por padrao
        gHackOn[i].store(isTransient(h) ? false : mod->getSavedValue<bool>(hackKey(h), def));
        float vdef = info(h).value ? info(h).value->def : 0.f;
        gHackVal[i].store(info(h).value ? mod->getSavedValue<float>(valueKey(h), vdef) : 0.f);
    }
    std::lock_guard lock(gButtonMutex);
    gButton.visible = mod->getSavedValue<bool>("button/visible", true);
    gButton.hideInLevel = mod->getSavedValue<bool>("button/hide_in_level", false);
    gButton.x = mod->getSavedValue<float>("button/x", 0.045f);
    gButton.y = mod->getSavedValue<float>("button/y", 0.70f);
    gButton.scale = mod->getSavedValue<float>("button/scale", 1.f);
    gButton.opacity = mod->getSavedValue<float>("button/opacity", 0.85f);
}

void set(H h, bool v) {
    gHackOn[static_cast<int>(h)].store(v);
    if (!isTransient(h)) Mod::get()->setSavedValue<bool>(hackKey(h), v);
    effects::apply(h);
}

void setValue(H h, float v) {
    auto const* spec = info(h).value;
    if (!spec) return;
    v = std::clamp(v, spec->min, spec->max);
    gHackVal[static_cast<int>(h)].store(v);
    Mod::get()->setSavedValue<float>(valueKey(h), v);
    effects::apply(h);
}

bool cheating() {
    if (on(H::NoClip) || on(H::JumpHack)) return true;
    if (on(H::Speedhack) && std::fabs(value(H::Speedhack) - 1.f) > 0.001f) return true;
    return false;
}

ButtonCfg button() {
    std::lock_guard lock(gButtonMutex);
    return gButton;
}

void setButton(ButtonCfg const& cfg) {
    {
        std::lock_guard lock(gButtonMutex);
        gButton = cfg;
    }
    auto mod = Mod::get();
    mod->setSavedValue<bool>("button/visible", cfg.visible);
    mod->setSavedValue<bool>("button/hide_in_level", cfg.hideInLevel);
    mod->setSavedValue<float>("button/x", cfg.x);
    mod->setSavedValue<float>("button/y", cfg.y);
    mod->setSavedValue<float>("button/scale", cfg.scale);
    mod->setSavedValue<float>("button/opacity", cfg.opacity);
}

} // namespace state
} // namespace km
