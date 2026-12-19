// Modulo Bypass / Unlocks: Icon Bypass, Text Length Bypass, Character Filter Bypass, Copy Hack.
// Pendente por falta de binding hookavel: Practice Bypass (ver TODO.md).
//
// Hooks deste arquivo:
//   GameManager::isIconUnlocked, GameManager::isColorUnlocked, GameStatsManager::isItemUnlocked,
//   CCTextInputNode::onTextFieldInsertText, LevelInfoLayer::init
#include <Geode/Geode.hpp>
#include <Geode/modify/GameManager.hpp>
#include <Geode/modify/GameStatsManager.hpp>
#include <Geode/modify/CCTextInputNode.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

#include "../utils/Hacks.hpp"

#include <algorithm>
#include <cctype>

using namespace geode::prelude;

// ---- Icon Bypass (apenas aparencia: nada e gravado como comprado) ----
class $modify(KmGameManagerBypass, GameManager) {
    $override
    bool isIconUnlocked(int id, IconType type) {
        if (km::state::on(km::H::IconBypass)) return true;
        return GameManager::isIconUnlocked(id, type);
    }

    $override
    bool isColorUnlocked(int id, UnlockType type) {
        if (km::state::on(km::H::IconBypass)) return true;
        return GameManager::isColorUnlocked(id, type);
    }
};

class $modify(KmStatsBypass, GameStatsManager) {
    $override
    bool isItemUnlocked(UnlockType type, int id) {
        if (km::state::on(km::H::IconBypass)) return true;
        return GameStatsManager::isItemUnlocked(type, id);
    }
};

// ---- Text Length Bypass + Character Filter Bypass ----
class $modify(KmTextInputBypass, CCTextInputNode) {
    $override
    bool onTextFieldInsertText(CCTextFieldTTF* sender, char const* text, int len, enumKeyCodes key) {
        if (km::state::on(km::H::TextLengthBypass)) {
            m_maxLabelLength = 9999;
        }
        if (km::state::on(km::H::CharFilterBypass)) {
            m_filterSwearWords = false;
            // Mantem filtros apenas-numericos (IDs, paginas); libera filtros com letras (nomes, descricoes).
            bool hasLetters = std::any_of(m_allowedChars.begin(), m_allowedChars.end(),
                [](unsigned char c) { return std::isalpha(c) != 0; });
            if (hasLetters) m_allowedChars.clear();
        }
        return CCTextInputNode::onTextFieldInsertText(sender, text, len, key);
    }
};

// ---- Copy Hack ----
class $modify(KmCopyHack, LevelInfoLayer) {
    $override
    bool init(GJGameLevel* level, bool challenge) {
        // password == 1 => "copia gratuita" no GD. Nao mexe em niveis do editor local.
        if (km::state::on(km::H::CopyHack) && level && level->m_levelType != GJLevelType::Editor) {
            level->m_password = 1;
        }
        return LevelInfoLayer::init(level, challenge);
    }
};
