# TODO / Pendencias de bindings (GD 2.2091 + Geode 6.1.0)

Regra do projeto: onde nao ha hook/offset validado nos bindings do Geode 6.1.0, **nao inventamos enderecos nem assinaturas**.
O hack fica `Status::Pending` em `src/utils/Hacks.hpp` (toggle desabilitado + motivo na UI).

## Pendentes
| Hack | Motivo | Como retomar |
|---|---|---|
| Auto Practice Coins | Nenhum campo/funcao validado para coletar moedas no Practice. | Procurar em `PlayLayer`/`GJBaseGameLayer` (`m_coinArray`, `m_collectibles`) e testar in-game. |
| Practice Bypass | Checagens de pause/practice sao `inline` no Windows (`PlayLayer::canPauseGame`), nao hookaveis. | Aguardar binding nao-inline ou patch de memoria validado por plataforma. |
| No Particles | `CCParticleSystem` nao tem funcao de update/add hookavel nos bindings 2.2091. | Hook em `CCParticleSystem::update` quando existir binding. |
| No Shaders | A semantica de `ShaderLayer::visit` nao foi validada (pular o draw pode gerar tela preta). | Testar desligar via `GJShaderState`/`ShaderLayer::update` in-game antes de ativar. |
| Trajectory | Exige simulacao de fisica propria do jogador. | Implementar simulador baseado em `PlayerObject` + `GJBaseGameLayer`. |
| Custom Hitbox Colors | Cores do debug draw sao fixas dentro de `GJBaseGameLayer::updateDebugDraw`. | Interceptar o `CCDrawNode` (`m_debugDrawNode`) e redesenhar, ou binding das cores. |
| Smooth Editor | Sem binding validado. | Estudar `EditorUI::scrollWheel`/`updateZoom`. |
| Zoom Bypass | Clamp de zoom e `inline` no Windows. | Aguardar binding nao-inline. |

## Experimentais (implementados, precisam de teste in-game)
- **Practice Music Hack**: troca a faixa de practice por `PlayLayer::startMusic()`.
- **Auto Practice**: chama `togglePracticeMode(true)` ao fim de `startGame()`.
- **Character Filter Bypass**: limpa `m_allowedChars` quando o filtro contem letras; confirmar em todos os campos.
- **Copy Hack**: forca `password = 1` em `LevelInfoLayer::init`; niveis baixados depois podem reverter.
- **Verify Hack**: marca `m_isVerified` ao iniciar nivel do editor.
- **Keep Grid on Playtest**: seta `m_hideGridOnPlay = false` antes de `onPlaytest`.

## Verificacoes recomendadas no primeiro build
1. Compilar no CI (Windows + Android32 + Android64) e conferir os logs.
2. Confirmar o frame nativo do Death Tracker: abrir a tela de niveis uma vez; o botao muda do "K" verde para o icone nativo.
3. Testar NoClip + Safe Mode: completar um nivel com NoClip e confirmar que a porcentagem nao e salva.
4. Testar rotacao/redimensionamento (a posicao do botao e salva como fracao da tela).

## Ideias futuras
- Keybinds personalizaveis (via Geode keybinds API) e mais presets.
- Persistencia de presets do usuario.
