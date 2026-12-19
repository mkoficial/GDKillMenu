#pragma once
#include <Geode/Geode.hpp>

namespace km {

// Botao flutuante (arrastavel) com a textura nativa do Death Tracker.
// Vive no OverlayManager do Geode, entao aparece em todas as cenas (menus, niveis, editor).
// Toque curto = abre/fecha o Kill Menu; arrastar = reposiciona (posicao salva como fracao da tela).
// PC: Insert abre/fecha o menu, F1 mostra/esconde o botao, F2 NoClip, F3 Hitboxes, F4 Speedhack.
class FloatingButton : public cocos2d::CCLayer {
public:
    static FloatingButton* ensure();   // cria (uma vez) e anexa ao OverlayManager
    static FloatingButton* get();

    void refreshIcon();    // reconstroi o icone (ex.: apos aprender o frame nativo)
    void applyConfig();    // aplica posicao/escala/opacidade/visibilidade salvas
    void resetPosition();

protected:
    static inline FloatingButton* s_instance = nullptr;

    cocos2d::CCNodeRGBA* m_btn = nullptr;
    cocos2d::CCNode* m_icon = nullptr;
    bool m_hasNative = false;
    bool m_dragging = false;
    float m_baseScale = 1.f;
    int m_ticks = 0;
    cocos2d::CCPoint m_touchStart{};
    cocos2d::CCPoint m_btnStart{};
    cocos2d::CCSize m_lastWin{};

    ~FloatingButton() override;
    bool init() override;
    void buildIcon();
    void tick(float dt);

    void registerWithTouchDispatcher() override;
    bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event) override;
    void keyDown(cocos2d::enumKeyCodes key, double timestamp) override;
};

} // namespace km
