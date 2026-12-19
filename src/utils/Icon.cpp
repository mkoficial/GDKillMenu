#include "Icon.hpp"

#include <algorithm>
#include <cctype>
#include <string>

using namespace geode::prelude;

namespace km::icon {

namespace {
    constexpr const char* kLearnedName = "km-death-tracker-icon";

    // Nomes provaveis do frame do Death Tracker. O nome exato pode variar entre plataformas/versoes,
    // por isso: (1) frame aprendido em runtime, (2) candidatos, (3) varredura do cache por "death"+"track".
    constexpr const char* kCandidates[] = {
        "GJ_deathTrackerBtn_001.png",
        "GJ_deathTracker_001.png",
        "GJ_deathMarkerBtn_001.png",
        "GJ_dtBtn_001.png",
        "deathTracker_001.png",
    };

    std::string gFrameName;

    bool frameExists(const char* name) {
        auto cache = CCSpriteFrameCache::get();
        return cache && cache->spriteFrameByName(name) != nullptr;
    }

    std::string scanCache() {
        auto cache = CCSpriteFrameCache::get();
        if (!cache || !cache->m_pSpriteFrames) return {};
        CCDictElement* el = nullptr;
        CCDICT_FOREACH(cache->m_pSpriteFrames, el) {
            const char* raw = el->getStrKey();
            if (!raw) continue;
            std::string low = raw;
            std::transform(low.begin(), low.end(), low.begin(), [](unsigned char c) { return std::tolower(c); });
            if (low.find("death") != std::string::npos && low.find("track") != std::string::npos) {
                return raw;
            }
        }
        return {};
    }

    void resolve() {
        if (!gFrameName.empty() && frameExists(gFrameName.c_str())) return;
        gFrameName.clear();
        if (frameExists(kLearnedName)) { gFrameName = kLearnedName; return; }
        for (auto const* c : kCandidates) {
            if (frameExists(c)) { gFrameName = c; return; }
        }
        gFrameName = scanCache();
    }
}

bool hasNativeFrame() {
    resolve();
    return !gFrameName.empty();
}

CCSprite* createNative() {
    resolve();
    if (gFrameName.empty()) return nullptr;
    return CCSprite::createWithSpriteFrameName(gFrameName.c_str());
}

bool learnFromButton(CCMenuItemSpriteExtra* button) {
    if (!button) return false;
    CCNode* node = button->getNormalImage();
    if (!node) return false;
    CCSprite* spr = typeinfo_cast<CCSprite*>(node);
    if (!spr) spr = node->getChildByType<CCSprite>(0);
    if (!spr) return false;
    auto frame = spr->displayFrame();
    if (!frame) return false;
    CCSpriteFrameCache::get()->addSpriteFrame(frame, kLearnedName);
    gFrameName = kLearnedName;
    return true;
}

} // namespace km::icon
