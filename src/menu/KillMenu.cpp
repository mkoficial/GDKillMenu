#include "KillMenu.hpp"
#include "FloatingButton.hpp"

#include "../hacks/QoL.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>

using namespace geode::prelude;

namespace km {

namespace {
    std::string lower(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::tolower(c); });
        return s;
    }

    // Codigos dos steppers fora da tabela de hacks (botao flutuante)
    constexpr int kStepButtonScale = kHackCount + 0;
    constexpr int kStepButtonOpacity = kHackCount + 1;
}

KillMenu* KillMenu::create() {
    auto ret = new KillMenu();
    if (ret->init()) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void KillMenu::toggle() {
    if (s_instance) {
        s_instance->onClose(nullptr);
        return;
    }
    if (auto menu = KillMenu::create()) menu->show();
}

bool KillMenu::isOpen() { return s_instance != nullptr; }

KillMenu::~KillMenu() {
    if (s_instance == this) s_instance = nullptr;
}

void KillMenu::onClose(CCObject* sender) {
    if (s_instance == this) s_instance = nullptr;
    Popup::onClose(sender);
}

bool KillMenu::init() {
    auto win = CCDirector::get()->getWinSize();
    m_w = std::min(470.f, win.width - 24.f);   // responsivo: telas 4:3 / janelas pequenas
    m_h = std::min(292.f, win.height - 12.f);
    m_rowW = m_w - 30.f;

    if (!Popup::init(m_w, m_h)) return false;
    s_instance = this;
    this->setTitle("Kill Menu", "goldFont.fnt", .75f, 18.f);

    // Abas horizontais: a ScrollLayer recorta o excedente e permite arrastar a fileira.
    m_tabScroll = ScrollLayer::create(CCSize{m_w - 40.f, 32.f}, true, false);
    m_tabScroll->setPosition({m_w / 2.f, m_h - 48.f});
    m_tabScroll->setStealingTouches(true);
    m_tabScroll->setCancelTouchLimit(8.f);
    m_mainLayer->addChild(m_tabScroll, 60);

    m_tabMenu = CCMenu::create();
    m_tabMenu->setAnchorPoint(CCPointZero);
    m_tabMenu->setPosition(CCPointZero);
    m_tabScroll->m_contentLayer->addChild(m_tabMenu);
    this->rebuildTabs();

    // Busca / filtro
    m_search = TextInput::create(m_w * .6f, "Buscar hack...", "chatFont.fnt");
    m_search->setPosition({m_w / 2.f, m_h - 80.f});
    m_search->setCallback([this](std::string const& value) {
        m_query = value;
        this->rebuildTabs();
        this->rebuildList();
    });
    m_mainLayer->addChild(m_search, 60);

    // Fundo + lista rolavel
    float listH = m_h - 108.f;
    auto listBg = CCScale9Sprite::create("square02b_001.png", {0.f, 0.f, 80.f, 80.f});
    listBg->setContentSize({m_w - 22.f, listH + 8.f});
    listBg->setColor({0, 0, 0});
    listBg->setOpacity(80);
    listBg->setPosition({m_w / 2.f, 12.f + listH / 2.f});
    m_mainLayer->addChild(listBg, 1);

    m_list = ScrollLayer::create(CCSize{m_w - 30.f, listH});
    m_list->setPosition({m_w / 2.f, 12.f + listH / 2.f});
    m_mainLayer->addChild(m_list, 5);

    this->rebuildList();
    return true;
}

void KillMenu::rebuildTabs() {
    m_tabMenu->removeAllChildrenWithCleanup(true);
    int count = static_cast<int>(Category::Count);
    bool searching = !m_query.empty();
    float maxButtonHeight = 0.f;
    float x = 8.f;
    std::vector<CCMenuItemSpriteExtra*> buttons;
    for (int i = 0; i < count; ++i) {
        bool active = (i == m_tab) && !searching;
        auto spr = ButtonSprite::create(categoryName(static_cast<Category>(i)), "bigFont.fnt",
                                        active ? "km_button_green.png"_spr : "km_button_gray.png"_spr, .48f);
        auto btn = CCMenuItemSpriteExtra::create(spr, nullptr, this, menu_selector(KillMenu::onTab));
        btn->setTag(i);
        float buttonWidth = btn->getContentWidth();
        maxButtonHeight = std::max(maxButtonHeight, btn->getContentHeight());
        btn->setPosition({x + buttonWidth / 2.f, 0.f});
        m_tabMenu->addChild(btn);
        buttons.push_back(btn);
        x += buttonWidth + 8.f;
    }

    float tabHeight = maxButtonHeight + 8.f;
    m_tabScroll->setContentSize({m_w - 40.f, tabHeight});
    m_tabScroll->setPosition({m_w / 2.f, m_h - 32.f - tabHeight / 2.f});
    float contentWidth = std::max(m_tabScroll->getContentWidth(), x);
    m_tabScroll->m_contentLayer->setContentSize({contentWidth, tabHeight});
    m_tabMenu->setContentSize({contentWidth, tabHeight});
    for (auto button : buttons) button->setPositionY(tabHeight / 2.f);
}

bool KillMenu::matchesQuery(HackInfo const& hi) const {
    auto q = lower(m_query);
    return lower(hi.name).find(q) != std::string::npos ||
           lower(hi.desc).find(q) != std::string::npos ||
           lower(hi.key).find(q) != std::string::npos;
}

std::string KillMenu::formatValue(ValueSpec const& spec, float v) const {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%.*f%s", spec.decimals, static_cast<double>(v), spec.unit);
    return buf;
}

void KillMenu::rebuildList() {
    m_valueLabels.clear();
    auto content = m_list->m_contentLayer;
    content->removeAllChildrenWithCleanup(true);
    auto viewSize = m_list->getContentSize();

    std::vector<RowBuilder> rows;
    bool searching = !m_query.empty();

    if (searching) {
        for (auto const& hi : kHacks) {
            if (!this->matchesQuery(hi)) continue;
            H h = hi.id;
            rows.push_back([this, h](CCNode* c, CCMenu* m, float y) { this->addHackRow(c, m, h, y); });
        }
        if (rows.empty()) {
            rows.push_back([this](CCNode* c, CCMenu*, float y) {
                auto l = CCLabelBMFont::create("Nenhum hack encontrado", "chatFont.fnt");
                l->setPosition({m_rowW / 2.f, y});
                c->addChild(l, 2);
            });
        }
    } else if (m_tab == static_cast<int>(Category::QoL)) {
        rows.push_back([this](CCNode* c, CCMenu* m, float y) {
            this->addQolToggleRow(c, m, y, 1, "Botao flutuante",
                                  "Mostra o botao. No celular ele sempre reaparece no menu principal.",
                                  state::button().visible);
        });
        rows.push_back([this](CCNode* c, CCMenu* m, float y) {
            this->addQolToggleRow(c, m, y, 2, "Esconder dentro de niveis",
                                  "Oculta o botao durante o gameplay (PC: use Insert).",
                                  state::button().hideInLevel);
        });
        rows.push_back([this](CCNode* c, CCMenu* m, float y) {
            this->addRowBg(c, y, 90);
            auto n = CCLabelBMFont::create("Tamanho do botao", "bigFont.fnt");
            n->setAnchorPoint({0.f, .5f});
            n->setScale(.4f);
            n->setPosition({14.f, y});
            c->addChild(n, 2);
            this->addStepper(m, y, kStepButtonScale, kButtonScaleSpec, state::button().scale);
        });
        rows.push_back([this](CCNode* c, CCMenu* m, float y) {
            this->addRowBg(c, y, 90);
            auto n = CCLabelBMFont::create("Opacidade do botao", "bigFont.fnt");
            n->setAnchorPoint({0.f, .5f});
            n->setScale(.4f);
            n->setPosition({14.f, y});
            c->addChild(n, 2);
            this->addStepper(m, y, kStepButtonOpacity, kButtonOpacitySpec, state::button().opacity);
        });
        rows.push_back([this](CCNode* c, CCMenu* m, float y) {
            this->addRowBg(c, y, 90);
            auto n = CCLabelBMFont::create("Posicao do botao", "bigFont.fnt");
            n->setAnchorPoint({0.f, .5f});
            n->setScale(.4f);
            n->setPosition({14.f, y});
            c->addChild(n, 2);
            auto spr = ButtonSprite::create("Resetar", "bigFont.fnt", "km_button_gray.png"_spr, .5f);
            auto btn = CCMenuItemSpriteExtra::create(spr, nullptr, this, menu_selector(KillMenu::onResetButton));
            btn->setPosition({m_rowW - 60.f, y});
            m->addChild(btn);
        });
        rows.push_back([this](CCNode* c, CCMenu* m, float y) {
            this->addRowBg(c, y, 90);
            auto n = CCLabelBMFont::create("Presets", "goldFont.fnt");
            n->setAnchorPoint({0.f, .5f});
            n->setScale(.5f);
            n->setPosition({14.f, y});
            c->addChild(n, 2);
            int count = static_cast<int>(presets::Preset::Count);
            float step = std::min(82.f, (m_rowW - 110.f) / static_cast<float>(count));
            for (int i = 0; i < count; ++i) {
                auto spr = ButtonSprite::create(presets::name(static_cast<presets::Preset>(i)), "bigFont.fnt",
                                                "km_button_green.png"_spr, .45f);
                auto btn = CCMenuItemSpriteExtra::create(spr, nullptr, this, menu_selector(KillMenu::onPreset));
                btn->setTag(i);
                btn->setPosition({100.f + step * (static_cast<float>(i) + .5f), y});
                m->addChild(btn);
            }
        });
        rows.push_back([this](CCNode* c, CCMenu*, float y) {
            this->addRowBg(c, y, 60);
            auto l = CCLabelBMFont::create(
                "PC: Insert menu | F1 botao | F2 NoClip | F3 Hitboxes | F4 Speedhack", "chatFont.fnt");
            l->setScale(.55f);
            l->setColor({170, 170, 170});
            l->limitLabelWidth(m_rowW - 20.f, .55f, .1f);
            l->setPosition({m_rowW / 2.f, y});
            c->addChild(l, 2);
        });
    } else {
        auto cat = static_cast<Category>(m_tab);
        for (auto const& hi : kHacks) {
            if (hi.cat != cat) continue;
            H h = hi.id;
            rows.push_back([this, h](CCNode* c, CCMenu* m, float y) { this->addHackRow(c, m, h, y); });
        }
    }

    float total = std::max(static_cast<float>(rows.size()) * m_rowH + 8.f, viewSize.height);
    content->setContentSize({viewSize.width, total});

    auto menu = CCMenu::create();
    menu->setPosition({0.f, 0.f});
    menu->setContentSize(content->getContentSize());
    content->addChild(menu, 5);

    for (size_t i = 0; i < rows.size(); ++i) {
        float cy = total - 4.f - (static_cast<float>(i) + .5f) * m_rowH;
        rows[i](content, menu, cy);
    }
    m_list->moveToTop();
}

void KillMenu::addRowBg(CCNode* content, float cy, GLubyte opacity) {
    auto bg = CCScale9Sprite::create("square02b_001.png", {0.f, 0.f, 80.f, 80.f});
    bg->setContentSize({m_rowW - 6.f, m_rowH - 4.f});
    bg->setColor({0, 0, 0});
    bg->setOpacity(opacity);
    bg->setPosition({m_rowW / 2.f, cy});
    content->addChild(bg, 0);
}

void KillMenu::addStepper(CCMenu* menu, float cy, int idx, ValueSpec const& spec, float value) {
    auto minusSpr = ButtonSprite::create("-", "bigFont.fnt", "km_button_gray.png"_spr, .6f);
    auto minus = CCMenuItemSpriteExtra::create(minusSpr, nullptr, this, menu_selector(KillMenu::onStep));
    minus->setTag(idx * 2);
    minus->setPosition({m_rowW - 104.f, cy});
    menu->addChild(minus);

    auto label = CCLabelBMFont::create(this->formatValue(spec, value).c_str(), "bigFont.fnt");
    label->setScale(.4f);
    label->setPosition({m_rowW - 64.f, cy});
    menu->addChild(label);
    m_valueLabels[idx] = label;

    auto plusSpr = ButtonSprite::create("+", "bigFont.fnt", "km_button_gray.png"_spr, .6f);
    auto plus = CCMenuItemSpriteExtra::create(plusSpr, nullptr, this, menu_selector(KillMenu::onStep));
    plus->setTag(idx * 2 + 1);
    plus->setPosition({m_rowW - 24.f, cy});
    menu->addChild(plus);
}

void KillMenu::addHackRow(CCNode* content, CCMenu* menu, H h, float cy) {
    auto const& hi = info(h);
    bool pending = hi.status == Status::Pending;
    this->addRowBg(content, cy, pending ? 45 : 90);

    auto toggler = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(KillMenu::onToggle), .55f);
    toggler->setTag(static_cast<int>(h));
    toggler->setPosition({26.f, cy});
    toggler->toggle(state::on(h));
    if (pending) toggler->setEnabled(false);
    menu->addChild(toggler);

    float reserveRight = (hi.value ? 118.f : 10.f) + ((pending || hi.status == Status::Experimental) ? 64.f : 0.f);
    float textW = m_rowW - 50.f - reserveRight;

    auto name = CCLabelBMFont::create(hi.name, "bigFont.fnt");
    name->setAnchorPoint({0.f, .5f});
    name->setPosition({48.f, cy + 8.f});
    name->limitLabelWidth(textW, .42f, .1f);
    if (pending) name->setColor({150, 150, 150});
    content->addChild(name, 2);

    // Pendentes mostram o motivo (binding ausente); os demais mostram a descricao.
    const char* subtitle = pending && hi.note ? hi.note : hi.desc;
    auto desc = CCLabelBMFont::create(subtitle, "chatFont.fnt");
    desc->setAnchorPoint({0.f, .5f});
    desc->setPosition({48.f, cy - 9.f});
    desc->setColor({170, 170, 170});
    desc->limitLabelWidth(textW, .5f, .1f);
    content->addChild(desc, 2);

    if (pending || hi.status == Status::Experimental) {
        auto tag = CCLabelBMFont::create(pending ? "PENDENTE" : "EXPERIM.", "bigFont.fnt");
        tag->setScale(.3f);
        tag->setColor(pending ? ccColor3B{255, 140, 60} : ccColor3B{255, 220, 80});
        tag->setAnchorPoint({1.f, .5f});
        tag->setPosition({m_rowW - 14.f - (hi.value ? 110.f : 0.f), cy + 10.f});
        content->addChild(tag, 2);
    }

    if (hi.value && !pending) {
        this->addStepper(menu, cy - 2.f, static_cast<int>(h), *hi.value, state::value(h));
    }
}

void KillMenu::addQolToggleRow(CCNode* content, CCMenu* menu, float cy, int code,
                               const char* name, const char* desc, bool on) {
    this->addRowBg(content, cy, 90);
    auto toggler = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(KillMenu::onQolToggle), .55f);
    toggler->setTag(code);
    toggler->setPosition({26.f, cy});
    toggler->toggle(on);
    menu->addChild(toggler);

    auto n = CCLabelBMFont::create(name, "bigFont.fnt");
    n->setAnchorPoint({0.f, .5f});
    n->setPosition({48.f, cy + 8.f});
    n->limitLabelWidth(m_rowW - 60.f, .42f, .1f);
    content->addChild(n, 2);

    auto d = CCLabelBMFont::create(desc, "chatFont.fnt");
    d->setAnchorPoint({0.f, .5f});
    d->setPosition({48.f, cy - 9.f});
    d->setColor({170, 170, 170});
    d->limitLabelWidth(m_rowW - 60.f, .5f, .1f);
    content->addChild(d, 2);
}

// ---------------- callbacks ----------------

void KillMenu::onTab(CCObject* sender) {
    m_tab = static_cast<CCNode*>(sender)->getTag();
    m_query.clear();
    if (m_search) m_search->setString("");
    this->rebuildTabs();
    this->rebuildList();
}

void KillMenu::onToggle(CCObject* sender) {
    auto toggler = static_cast<CCMenuItemToggler*>(sender);
    auto h = static_cast<H>(toggler->getTag());
    // O toggler do GD dispara o callback antes de inverter o estado visual.
    state::set(h, !toggler->isToggled());
}

void KillMenu::onQolToggle(CCObject* sender) {
    auto toggler = static_cast<CCMenuItemToggler*>(sender);
    bool next = !toggler->isToggled();
    auto cfg = state::button();
    if (toggler->getTag() == 1) cfg.visible = next;
    else if (toggler->getTag() == 2) cfg.hideInLevel = next;
    state::setButton(cfg);
    if (auto fb = FloatingButton::get()) fb->applyConfig();
}

void KillMenu::onStep(CCObject* sender) {
    int tag = static_cast<CCNode*>(sender)->getTag();
    int idx = tag >> 1;
    float dir = (tag & 1) ? 1.f : -1.f;

    ValueSpec const* spec = nullptr;
    float current = 0.f;
    auto cfg = state::button();
    if (idx < kHackCount) {
        spec = info(static_cast<H>(idx)).value;
        current = state::value(static_cast<H>(idx));
    } else if (idx == kStepButtonScale) {
        spec = &kButtonScaleSpec;
        current = cfg.scale;
    } else if (idx == kStepButtonOpacity) {
        spec = &kButtonOpacitySpec;
        current = cfg.opacity;
    }
    if (!spec) return;

    float next = std::round((current + dir * spec->step) / spec->step) * spec->step;
    next = std::clamp(next, spec->min, spec->max);

    if (idx < kHackCount) {
        state::setValue(static_cast<H>(idx), next);
    } else {
        if (idx == kStepButtonScale) cfg.scale = next;
        else cfg.opacity = next;
        state::setButton(cfg);
        if (auto fb = FloatingButton::get()) fb->applyConfig();
    }

    auto it = m_valueLabels.find(idx);
    if (it != m_valueLabels.end() && it->second) {
        it->second->setString(this->formatValue(*spec, next).c_str());
    }
}

void KillMenu::onPreset(CCObject* sender) {
    presets::apply(static_cast<presets::Preset>(static_cast<CCNode*>(sender)->getTag()));
    this->rebuildList();
}

void KillMenu::onResetButton(CCObject*) {
    if (auto fb = FloatingButton::get()) fb->resetPosition();
}

} // namespace km
