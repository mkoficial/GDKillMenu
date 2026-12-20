#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/ui/TextInput.hpp>

#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

#include "../utils/Hacks.hpp"

namespace km {

// Menu estilo Eclipse: fileira de abas no topo (Player / Bypass / Visual / Creator / QoL),
// busca/filtro e lista rolavel de hacks (touch + mouse/scroll).
class KillMenu : public geode::Popup {
public:
    static KillMenu* create();
    static void toggle();
    static bool isOpen();
    void onClose(cocos2d::CCObject* sender) override;

protected:
    static inline KillMenu* s_instance = nullptr;

    float m_w = 470.f;
    float m_h = 292.f;
    float m_rowH = 40.f;
    float m_rowW = 0.f;
    int m_tab = 0;
    std::string m_query;

    geode::ScrollLayer* m_tabScroll = nullptr;
    cocos2d::CCMenu* m_tabMenu = nullptr;
    geode::TextInput* m_search = nullptr;
    geode::ScrollLayer* m_list = nullptr;
    std::unordered_map<int, cocos2d::CCLabelBMFont*> m_valueLabels;

    ~KillMenu() override;
    bool init();
    void rebuildTabs();
    void rebuildList();

    using RowBuilder = std::function<void(cocos2d::CCNode*, cocos2d::CCMenu*, float)>;
    void addHackRow(cocos2d::CCNode* content, cocos2d::CCMenu* menu, H h, float cy);
    void addRowBg(cocos2d::CCNode* content, float cy, GLubyte opacity);
    void addStepper(cocos2d::CCMenu* menu, float cy, int idx, ValueSpec const& spec, float value);
    void addQolToggleRow(cocos2d::CCNode* content, cocos2d::CCMenu* menu, float cy, int code,
                         const char* name, const char* desc, bool on);
    std::string formatValue(ValueSpec const& spec, float v) const;
    bool matchesQuery(HackInfo const& hi) const;

    void onTab(cocos2d::CCObject* sender);
    void onToggle(cocos2d::CCObject* sender);
    void onQolToggle(cocos2d::CCObject* sender);
    void onStep(cocos2d::CCObject* sender);
    void onPreset(cocos2d::CCObject* sender);
    void onResetButton(cocos2d::CCObject* sender);
};

} // namespace km
