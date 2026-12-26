# NEON KLEIN — Cosmic Reality

**1.0 | Klein Dream | C++03 | MIT**

Um arcade contemplativo: controles simples, movimento moderado, pontuação, geometria psicodélica e música eletrônica original. A nave é um pentagrama branco e cinza com a ponta para cima. Lolita, a pequena robô espacial, acompanha o piloto sem colisões, aparece no menu, incentiva o jogador e participa do encerramento.

## Créditos

- **Rodrigo Klein** — idealização, direção criativa, desenvolvimento e testes do projeto Klein Dream.
- **Lolita (ChatGPT, OpenAI)** — assistência de programação, design, concepção da mascote e composição procedural.

## Novidades da 1.0 — campanha completa (candidato para testes)

- 500 fases, dez universos de 50 fases, chefes a cada cinco fases. Na fase 500, os 20 chefes existentes aparecem em sequência, um por vez. A vitória só ocorre depois de todos. Boss Rush mantém seus 20 encontros independentes; Survival mantém seu ciclo original.
- Progressão preservada até a fase 100; depois aumentam quantidade de inimigos, velocidade e resistência dos chefes em ritmo mais moderado, sem aumentar o teto simultâneo de 120 inimigos nem de 90 projéteis hostis. Na fase 499 são 521 inimigos no total, distribuídos em ondas; cada chefe final tem 310 HP. Equilíbrio real ainda sujeito a playtest.
- AUTO AIM e AUTO FIRE independentes, ambos ligados por padrão. No menu, LT/F1 alterna mira e RT/F2 alterna tiro; durante o jogo RT/Ctrl dispara manualmente. Analógico direito/setas sempre substitui a mira automática enquanto acionado. Quando AUTO FIRE está OFF, mirar não dispara sem RT/Ctrl. Quando AUTO AIM está OFF e AUTO FIRE está ON, apontar manualmente dispara. Sem comando e com ambos OFF, não há disparo.
- Save compatível com os antigos 100 marcadores de fase; grava 500 marcadores e as duas preferências novas. Preserve seu próprio neon_klein.sav (não incluído). Recorde atualizado normalmente, mas a voz NEW RECORD é acionada uma vez por partida, inclusive se o recorde for superado por uma gema.
- Após a vitória na campanha: resultados (7 s), créditos (7 s), agradecimento em inglês (20 s); reinício automático na fase 1 com contagem regressiva, mantendo recorde, fases desbloqueadas e configurações. START permite antecipar a repetição após 24 s; BACK volta ao menu. O texto foi reconstruído com base na intenção do autor; a redação exata aprovada anteriormente não estava disponível.
- Inclui Compilar_PC.bat e Compilar_Xbox360.bat (com correção do nome do XEX); usa VS2010, DirectX SDK June 2010 e XDK instalados pelo usuário. Sem binários nem SDK incluídos.
- Testes C++03 do núcleo em Linux: 500 transições forçadas, 20 chefes finais (spawn e eliminação simulada), quatro combinações de controle, save antigo/novo, recorde por combate e gemas, créditos e reinício. Windows/XDK, áudio real, equilíbrio e desempenho em hardware ainda não verificados.

## Novidades da 4.1.0 — Cosmic Reality

- Aceleração e frenagem suaves com inércia limitada; inclinação lateral relativa à direção da nave, propulsores que respondem à velocidade, recuo visual dos disparos. Naquela versão, a mira era exclusivamente manual.
- Estrelas com três camadas de paralaxe, nebulosas com gradientes, planeta iluminado e asteroides decorativos; sem colisões com o cenário. As quatro cenas e cinco auras anteriores continuam disponíveis.
- Iluminação por faces com brilho especular simulado, chefes com geometria projetada 3D, inimigos com marcas de dano e brilho de impacto. Separação local leve entre inimigos comuns em combate, sem novos projéteis ou aumento deliberado de velocidade.
- Explosões com fragmentos luminosos, halo suave, partículas e ondas de choque. Escudo visível durante invulnerabilidade; sem mudança no sistema de vidas e bombas. Radar e indicador de propulsão em combate. Pequena resposta de câmera aos impactos.
- Quatro sons de combate sintetizados, com cinco posições estéreo e quatro vozes simultâneas limitadas; preserva as 24 falas e a música. Y silencia. Vibração moderada em explosões e impactos, desativada em efeitos reduzidos (X), menu, pausa, Zen e Jukebox.
- X mantém efeitos reduzidos, desliga tremor, vibração, nebulosas, rastros e efeitos extras. Inércia e mira permanecem iguais. Nenhum novo flash de tela inteira. Não é garantia de segurança para fotossensibilidade.
- Continua sendo um jogo 2.5D, com malhas 3D projetadas e luz simulada, sem bloom de pós-processamento, motion blur real ou reflexos por ray tracing. Os efeitos usam a mesma geometria colorida do renderizador D3D9 para limitar o risco de incompatibilidade. Desempenho no Xbox ainda não medido.
- Pacote incremental: extrair sobre a 4.0.0, manter music/, LICENSE e save. Inclui o compilador Windows V3 e Xbox V3, o script PowerShell correspondente e os 24 WAVs. Testes de núcleo C++03 executados em Linux; backend Windows/XDK ainda não compilado neste ambiente.

## Novidades da 4.0.0 — Beyond The Spectrum (histórico)

- 24 falas da Lolita em WAV PCM mono 16-bit/44.1 kHz, carregadas da pasta voice/. Música permanece independente (22.05 kHz), com redução de volume durante a locução. As falas não dependem de internet. Fila limitada; mudança de estado interrompe falas anteriores e eventos simultâneos podem ser descartados para evitar acúmulo.
- Mira manual twin-stick: LS move, RS aponta e dispara somente enquanto deslocado. Nenhum lock-on, nenhum tiro em repouso. Teclado: WASD move, setas apontam/disparam. Tiros já disparados continuam viajando.
- Nave pentagrama 3D facetada com rotação, inclinação, projeção perspectiva e iluminação por faces; ambiente de jogo 2D/2.5D, sem motor 3D completo.
- Vórtice espectral de sete braços, estrelas, planeta com anel, aura, trilhas e ondas de choque. Tremor de até 28 pixels (mundo, não HUD), sem estrobos de tela inteira. X reduz efeitos e elimina tremor. Use efeitos reduzidos se houver sensibilidade visual.
- 48 variantes comuns (14 adicionais), 20 chefes preservados, teto de 120 inimigos comuns na arena e 48 em Trip. Progressão de quantidade e variedade; spawn mais rápido; novos padrões orbitais, investidas, esquivas e atiradores. Campanha 100 fases; modos Zen e Jukebox continuam sem combate.
- Atualização inclui projeto VS2010 com hotfix de link Win32 e script de compilação Windows V3. Preserve a pasta music/ e os demais scripts anteriores; copie voice/ ao lado do default.exe/default.xex caso seu script Xbox antigo não a copie.
- Testes realizados: lógica e geometria em g++ C++03 no Linux, integridade/formato dos WAVs. Não compilado ou executado em Windows/XDK neste ambiente; desempenho, saída de áudio e aparência final no console ainda precisam de teste. Arte procedural inspirada na capa, não reproduz sua renderização cinematográfica.

## Novidades da 3.2.0 — Cosmic Journey (histórico)

- Zen: exploração infinita sem inimigos, tiros, pontuação, mortes ou alteração de progresso. B cria uma onda decorativa; A dá impulso.
- Jukebox: escolha qualquer faixa, com nave estacionária, ambiente e visualizador. As dez músicas originais continuam incluídas.
- Quatro estilos de cenário: mandalas, túnel de perspectiva, vórtice orbital e combinação dos três. Sem efeitos físicos sobre a nave ou inimigos.
- Cinco estilos de aura geométrica, cada qual com uma paleta de rastro. A aura varia também com o universo. O pentagrama branco/cinza continua sendo a nave.
- Reação ao PCM reproduzido: filtros simples estimam energia de graves, médios e agudos em janelas de 512 amostras. Não é FFT nem detecção de batidas; usa pulso BPM como reserva quando não há amostras. O visualizador de três bandas aparece nos modos Zen e Jukebox com HUD ligado.
- Cinco medalhas de campanha baseadas em 1, 5, 25, 50 e 100 fases concluídas. Não são conquistas Xbox Live.
- Menu de seis modos. No menu, B muda a aura e LB muda o cenário. Em Zen/Jukebox, D-pad cima muda cenário, baixo muda aura, esquerda/direita escolhe a faixa; LB esconde HUD. No PC, Espaço e H correspondem a B e LB; setas correspondem ao D-pad.
- Preferências de aura, cenário e FX reduzidos são anexadas ao save original, que continua legível sem esses campos. Faça backup do save antes de atualizar. Não sobrescreva seu save com arquivos de outra instalação.
- X reduz efeitos visuais, removendo os novos cenários animados, aura, rastro e visualizador. Ainda há elementos em movimento; não é garantia de segurança para fotossensibilidade.
- Multiplayer cooperativo e crossfade/carregamento assíncrono de música ainda não implementados. A pausa ao trocar faixa pode continuar.

## Novidades da 3.1.0 Preview — Psy Pulse

- Aura de três anéis luminosos ao redor do pentagrama, fundo com pulsação suave e transições contínuas de cor.
- Pulso sincronizado ao BPM conhecido das dez faixas originais usando a posição de reprodução do XAudio2; relógio do núcleo como reserva. Não é análise espectral. Faixas substituídas pelo jogador podem não coincidir com o BPM original.
- Rastro com até 24 amostras, anéis de explosão com até 32 efeitos simultâneos e ondas de energia nas bombas. X desliga os novos efeitos pulsantes e rastros; nenhum flash de tela inteira foi adicionado.
- Quatro variantes geométricas adicionais, com padrões de movimento já existentes e resistência do tier anterior; aparecem nas fases avançadas ou no modo Viagem. Velocidade, vidas, armas e modo Viagem preservados.
- Vozes inglesas sintetizadas offline (eSpeak) para os seis avisos, sem dependência do eSpeak no jogo. Novo painel de homenagem à Lolita no encerramento após os créditos.
- Correções anteriores do projeto Win32 e dependências Xbox 360 incorporadas. Scripts de compilação já conhecidos incluídos; o script Xbox agora copia os arquivos de voz.
- O save usa o mesmo formato e nome da 3.0.0. Faça backup antes de substituir os arquivos. Não foi implementado carregamento assíncrono da música; a pausa na troca ainda pode ocorrer.

## Modos

- **Campaign:** 500 fases em dez universos, chefes a cada cinco fases e 20 chefes consecutivos na última fase, com variantes de geometria e cinco famílias de comportamento. Desbloqueio persistente da maior fase alcançada, quando o diretório de gravação estiver disponível. Selecione uma fase já alcançada no menu; apenas partidas iniciadas na fase 1 contam para o recorde oficial.
- **Trip Mode / Modo Viagem:** sessão infinita, invencibilidade, bombas ilimitadas, alternância dos dez ambientes a cada 35 segundos, seleção de música, HUD ocultável. Os pontos da sessão não alteram o recorde, não avançam fases e não desbloqueiam conteúdo. A mascote acompanha o jogador.
- **Survival:** ondas contínuas, sem encerramento na fase 100; não altera o recorde oficial da campanha.

- **Boss Rush:** 20 encontros consecutivos, com projéteis inimigos, sem alterar o progresso ou recorde da campanha.

## Recursos implementados

- Arena e menu horizontal de 1280 × 720 (16:9), com margens internas para TV, mandalas, partículas, rastros luminosos e paletas por universo.
- 48 variantes de inimigos comuns (10 padrões de movimento com tiers de resistência), 20 chefes nomeados (cinco famílias de disparos e quatro tiers, não 20 mecânicas exclusivas), cinco níveis de arma, mira automática, movimento moderado, escudo temporário, bombas e gemas.
- Pontuação com multiplicador até 20×, recorde e maior fase alcançada gravados em arquivo quando possível.
- Avisos LEVEL START, LEVEL UP, LEVEL COMPLETE, BOSS INCOMING, PLAYER WIN e GAME OVER; seis avisos de voz sintetizada (com sinais sonoros de reserva) e mensagens de Lolita. Modo Viagem não apresenta avisos competitivos.
- Derrota com fase, pontos, eliminações e opção de tentar novamente. Vitória após a fase 500, mandala animada, nave e Lolita no centro da sequência, resultados e créditos.
- Dez músicas completas em WAV e dez loops de reserva de 132 a 148 BPM, sem samples ou músicas externas; opção de silenciar, trocar faixa e reduzir efeitos. O ritmo da música não aumenta a velocidade do jogo.
- Interface em inglês. Multiplayer, tradução e ranking de múltiplas entradas são melhorias futuras. Medalhas locais estão disponíveis na 3.2.0.

## Trilha externa

Dez faixas originais completas inclusas em WAV PCM (mono, 22050 Hz, 16 bits). RB/T troca faixa. Faixas externas avançam ao terminar; slots sem arquivo usam loop interno. Use `tools/prepare_music.bat` com FFmpeg instalado para converter MP3s autorizados, copiando `music/` para junto do executável. Veja a lista em `music/TRACKLIST.md`. Nenhuma gravação de terceiros está incluída; veja `MUSIC_LICENSES.txt`. O carregamento usa a faixa inteira em memória e pode causar pausa durante a troca; testar em hardware.

## Compilação Xbox 360

1. Use Visual Studio 2010 SP1 com sua própria instalação autorizada do Xbox 360 XDK e integração MSBuild.
2. Execute `Compilar_Xbox360.bat` na pasta raiz, ou abra `NeonKlein_Xbox360_V3.vcxproj` e escolha `Release | Xbox 360`.
3. Compile com Ctrl+Shift+B. O projeto usa o toolset `2010-01`, e o BAT gera `bin/Xbox360_Auto_.../default.xex` e copia music/ e voice/.
4. Caso o XDK não reconheça o projeto, use a configuração que funcionou na versão 0.1.0 ou crie um Xbox 360 Title no assistente do XDK, adicione os três arquivos de `src/` e desative cabeçalhos pré-compilados.
5. Teste em seu hardware antes de apresentar a versão como funcional no console. Não incluímos SDK, bibliotecas proprietárias ou XEX compilado.

## Windows

Execute `Compilar_PC.bat` na pasta raiz, ou abra a solução com VS2010 e DirectX SDK June 2010, escolha `Release | Win32` e compile. O executável esperado é `bin/Win32/Release/default.exe`. Os headers e libs do DirectX devem estar configurados no ambiente. F12 encerra a aplicação.

## Controles

| Xbox 360 | Teclado | Função |
|---|---|---|
| Analógico esquerdo | WASD | Mover |
| Analógico direito | Setas | Mira manual enquanto acionado; ao soltar, mira automática se habilitada |
| LT (menu) | F1 | Alternar AUTO AIM |
| RT (menu) | F2 | Alternar AUTO FIRE |
| RT (jogo) | Ctrl | Disparo manual |
| D-pad cima/baixo | Setas cima/baixo | Escolher modo no menu |
| D-pad esquerda/direita | Setas esquerda/direita | Selecionar fase desbloqueada no menu Campaign; faixa em Zen/Jukebox |
| START | Enter | Iniciar, pausar, retomar; menu após derrota; repetir campanha após créditos |
| A | Shift | Confirmar, impulso, tentar novamente |
| B | Espaço | Bomba; onda em Zen; aura no menu |
| X | X | Alternar efeitos reduzidos |
| Y | Y | Silenciar áudio |
| RB | T | Trocar faixa |
| LB | H | Ocultar/mostrar HUD em Viagem, Zen e Jukebox; cenário no menu |
| BACK | Esc | Voltar ao menu |

## Validação e limitações

Núcleo compilado em Linux com g++ C++03. Testes automatizados: 36.000 ciclos arcade, 500 conclusões de fase simuladas (sem jogar todos os combates), vitória e créditos, 12.000 ciclos de Modo Viagem sem modificar progresso/recorde, derrota, reinício, seleção de fases e geometria. A renderização Direct3D, áudio XAudio2, escrita de saves em hardware e desempenho alvo de 60 FPS não foram validados neste ambiente. A versão 3.0.0 foi relatada como funcional pelo idealizador em PC e Xbox 360; isso não constitui validação da versão 3.1.0 Preview. Este é um candidato a lançamento para testes, não uma versão comercial certificada.

```
g++ -std=c++03 -O2 src/game.cpp tests/test.cpp -o neon-test
./neon-test
```

Efeitos reduzidos diminuem partículas e movimentos do fundo, mas não constituem certificação de acessibilidade ou garantia contra desconforto visual. A música e os gráficos podem ser ajustados após testes reais.

## Licença

Código original sob MIT (veja `LICENSE`). O SDK e componentes Microsoft não estão incluídos e mantêm suas próprias licenças. Trilha sintetizada por parâmetros e notas originais, sem gravações de terceiros; não há garantia jurídica de exclusividade de material gerado por IA.

## Controle de qualidade

Veja `TEST_RESULTS.txt` para o resultado real dos testes e `QA_CHECKLIST.md` para a homologação da demonstração. Os 500 marcadores de conclusão são registrados no save quando gravável. Não há multiplayer, ranking de múltiplas entradas, tradução ou análise espectral real nesta versão.
