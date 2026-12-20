# Kill Menu

Mod menu para **Geometry Dash 2.2091** feito com o **Geode SDK v6.1.0**, com suporte a **Windows (PC)** e **Android** (32 e 64 bits).

Inspirado no Eclipse Menu, mas com **categorias em uma fileira horizontal arrastavel** (abas tocaveis no celular e clicaveis no PC; as abas fora da area visivel ficam recortadas) e um **botao flutuante** que usa a textura nativa do **Death Tracker** do proprio GD 2.2091.

- ID do mod: `mikefox.kill_menu`
- GD: `2.2091` (win + android) | Geode: `v6.1.0`

## Como usar

| Acao | Celular | PC |
|---|---|---|
| Abrir/fechar o menu | Toque no botao flutuante | Clique no botao ou `Insert` |
| Mover o botao | Arraste o botao | Arraste o botao |
| Mostrar/esconder o botao | Aba **QoL** | `F1` |
| NoClip / Hitboxes / Speedhack | Aba correspondente | `F2` / `F3` / `F4` |
| Buscar hack | Campo "Buscar hack..." (filtra todas as abas) | idem |

A aba **QoL** tem: botao flutuante (mostrar, esconder em niveis, tamanho, opacidade, resetar posicao) e **presets** (Clean, Practice, Showcase, Creator).
No celular o botao **sempre reaparece no menu principal**, mesmo que voce o esconda, para nunca perder o acesso ao menu.

Toda a configuracao (hacks, valores, posicao do botao) e salva automaticamente via `Mod::setSavedValue`.
Os botoes usam as texturas personalizadas `resources/km_button_green.png` e `resources/km_button_gray.png`; os textos continuam usando as fontes originais do jogo.

## Status dos hacks no GD 2.2091

Legenda: **Ativo** = implementado com bindings validados | **Experimental** = implementado, comportamento a confirmar in-game | **Pendente** = sem binding seguro (toggle desabilitado no menu, nada inventado).

### Player / Gameplay
| Hack | Status | Como funciona |
|---|---|---|
| NoClip | Ativo | `PlayLayer::destroyPlayer` (preserva o anticheat spike) |
| Safe Mode | Ativo | Com NoClip/Jump Hack/Speedhack ativos, `levelComplete` roda em test mode: nada e salvo |
| Jump Hack | Ativo | `PlayerObject::update` (so em niveis; nao afeta nave/dart) |
| Speedhack | Ativo | `CCScheduler::setTimeScale` (0.1x a 3.0x) |
| Solid Wave | Ativo | `HardStreak::updateStroke` forca `m_isSolid` |
| Practice Music Hack | Experimental | `PlayLayer::playPracticeMusic` toca a musica normal |
| Auto Practice | Experimental | `PlayLayer::startGame` liga o Practice |
| Auto Practice Coins | Pendente | sem binding validado |

### Bypass / Unlocks
| Hack | Status | Como funciona |
|---|---|---|
| Icon Bypass | Ativo | `GameManager::isIconUnlocked/isColorUnlocked`, `GameStatsManager::isItemUnlocked` (so aparencia) |
| Text Length Bypass | Ativo | `CCTextInputNode::onTextFieldInsertText` |
| Character Filter Bypass | Experimental | idem; mantem filtros apenas-numericos |
| Copy Hack | Experimental | `LevelInfoLayer::init` marca o nivel como copiavel (password = 1) |
| Practice Bypass | Pendente | checagens inline no Windows |

### Visual / UI
| Hack | Status | Como funciona |
|---|---|---|
| Hide Attempts | Ativo | `PlayLayer::resetLevel` |
| Hide Pause Menu | Ativo | `PauseLayer::customSetup` + toggle ao vivo |
| No Glow | Ativo | `GameObject::addGlow` (vale para niveis abertos depois) |
| Show Hitboxes | Ativo | `PlayLayer::shouldDrawDebugHitboxes` + `GJBaseGameLayer::updateDebugDraw` |
| FPS Bypass | Ativo | `GameManager::m_customFPSTarget` + `updateCustomFPS` + `CCDirector::setAnimationInterval` |
| Show FPS | Ativo | `CCDirector::setDisplayStats` |
| No Particles, No Shaders, Trajectory, Custom Hitbox Colors | Pendente | ver `TODO.md` |

### Creator / Editor
| Hack | Status | Como funciona |
|---|---|---|
| Verify Hack | Experimental | `PlayLayer::setupHasCompleted` marca nivel do editor como verificado |
| Keep Grid on Playtest | Experimental | `LevelEditorLayer::onPlaytest` |
| Hide Editor UI | Ativo | `EditorUI::showUI` (nao persiste entre sessoes) |
| Smooth Editor, Zoom Bypass | Pendente | ver `TODO.md` |

### Categorias de template

As abas **Categoria 1** a **Categoria 4** tem quatro slots genericos cada (`Hack 1` a `Hack 4`), todos pendentes e desativados ate receberem uma implementacao. Para personaliza-los, edite os nomes em `categoryName` e os campos `name`, `desc` e `key` das entradas correspondentes em `src/utils/Hacks.hpp`; implemente os hooks em `src/hacks/` e so mude o status para `Active` quando estiverem prontos.

> Observacao sobre o botao: a textura do Death Tracker e resolvida em runtime (candidatos conhecidos -> varredura do `CCSpriteFrameCache` -> "aprendida" a partir do botao do Death Tracker na tela de niveis). Se nada for encontrado, um circulo verde nativo com um "K" e usado, sem quebrar o build nem o jogo.

## Estrutura

```
GDKillMenu/
├── mod.json
├── CMakeLists.txt
├── TODO.md
├── .github/workflows/build.yml
└── src/
    ├── main.cpp                 # entrada: $on_mod(Loaded), MenuLayer::init, LevelSelectLayer::init
    ├── menu/                    # UI: KillMenu (popup + abas + busca + lista) e FloatingButton
    ├── hacks/                   # Player.cpp, Bypass.cpp, Visual.cpp, Creator.cpp, QoL.cpp
    └── utils/                   # Hacks.hpp (tabela + estado atomico), State, Effects, Icon
```

Decisoes de arquitetura:
- **Estado thread-safe**: flags/valores em `std::atomic`, config do botao protegida por mutex.
- **Sem hooks duplicados**: cada funcao e hookada uma unica vez (o cabecalho de cada arquivo em `src/hacks/` lista os hooks que ele possui).
- **Sem leaks/crashes ao entrar/sair de niveis**: nenhum hook guarda ponteiros de `PlayLayer`; o botao vive no `OverlayManager` e o popup limpa seu ponteiro estatico no `onClose`/destrutor.
- **Hacks sem binding** ficam `Pending`: o toggle e desabilitado e o motivo aparece na propria UI.

## Build (GitHub Actions)

O workflow `.github/workflows/build.yml` usa `geode-sdk/build-geode-mod`, compila **Windows**, **Android32** e **Android64** e combina tudo em **um unico `.geode`**.

- **Push / Pull Request**: o `.geode` fica em *Actions -> run -> Artifacts -> `Kill-Menu-geode`*.
- **Tag `v*`** (ex.: `git tag v1.0.0 && git push origin v1.0.0`): o `.geode` e anexado a uma **Release**.
- Cache de dependencias (CPM) e do compilador (sccache) e feito pela propria action; cada job escreve um resumo (`GITHUB_STEP_SUMMARY`) com os arquivos gerados.

Para instalar: copie o `.geode` para a pasta `geode/mods` do jogo (PC) ou instale pelo launcher Geode (Android).

## Build local

Requer o [Geode CLI](https://github.com/geode-sdk/cli) com o SDK `v6.1.0`:

```bash
geode sdk install   # uma vez
geode sdk update
geode build
```

## Aviso

Este mod altera o comportamento do jogo. O **Safe Mode** (ligado por padrao) evita salvar progresso quando hacks que invalidam o nivel estao ativos. Use por sua conta e risco e nao envie progresso obtido com hacks para rankings/leaderboards.
