# NEON KLEIN — Beyond the Spectrum

**3.0.0 RC2 | Klein Dream | C++03 | MIT**

Um arcade contemplativo: controles simples, movimento moderado, pontuação, geometria psicodélica e música eletrônica original. A nave é um pentagrama branco e cinza com a ponta para cima. Lolita, a pequena robô espacial, acompanha o piloto sem colisões, aparece no menu, incentiva o jogador e participa do encerramento.

## Créditos

- **Rodrigo Klein** — idealização, direção criativa, desenvolvimento e testes do projeto Klein Dream.
- **Lolita (ChatGPT, OpenAI)** — assistência de programação, design, concepção da mascote e composição procedural.

## Modos

- **Campaign:** 100 fases em dez universos, 20 encontros com chefes nomeados, com variantes de geometria e cinco famílias de comportamento. Desbloqueio persistente da maior fase alcançada, quando o diretório de gravação estiver disponível. Selecione uma fase já alcançada no menu; apenas partidas iniciadas na fase 1 contam para o recorde oficial.
- **Trip Mode / Modo Viagem:** sessão infinita, invencibilidade, bombas ilimitadas, alternância dos dez ambientes a cada 35 segundos, seleção de música, HUD ocultável. Os pontos da sessão não alteram o recorde, não avançam fases e não desbloqueiam conteúdo. A mascote acompanha o jogador.
- **Survival:** ondas contínuas, sem encerramento na fase 100; não altera o recorde oficial da campanha.

- **Boss Rush:** 20 encontros consecutivos, com projéteis inimigos, sem alterar o progresso ou recorde da campanha.

## Recursos implementados

- Arena e menu horizontal de 1280 × 720 (16:9), com margens internas para TV, mandalas, partículas, rastros luminosos e paletas por universo.
- 30 variantes de inimigos comuns (10 padrões de movimento com tiers de resistência), 20 chefes nomeados (cinco famílias de disparos e quatro tiers, não 20 mecânicas exclusivas), cinco níveis de arma, mira automática, movimento moderado, escudo temporário, bombas e gemas.
- Pontuação com multiplicador até 20×, recorde e maior fase alcançada gravados em arquivo quando possível.
- Avisos LEVEL START, LEVEL UP, LEVEL COMPLETE, BOSS INCOMING, PLAYER WIN e GAME OVER; sinais sonoros sintetizados e mensagens de Lolita. Modo Viagem não apresenta avisos competitivos.
- Derrota com fase, pontos, eliminações e opção de tentar novamente. Vitória após a fase 100, mandala animada, nave e Lolita no centro da sequência, resultados e créditos.
- Dez músicas completas em WAV e dez loops de reserva de 132 a 148 BPM, sem samples ou músicas externas; opção de silenciar, trocar faixa e reduzir efeitos. O ritmo da música não aumenta a velocidade do jogo.
- Interface em inglês. Multiplayer, tradução, ranking de múltiplas entradas, conquistas são melhorias futuras, não recursos deste pacote.

## Trilha externa

Dez faixas originais completas inclusas em WAV PCM (mono, 22050 Hz, 16 bits). RB/T troca faixa. Faixas externas avançam ao terminar; slots sem arquivo usam loop interno. Use `tools/prepare_music.bat` com FFmpeg instalado para converter MP3s autorizados, copiando `music/` para junto do executável. Veja a lista em `music/TRACKLIST.md`. Nenhuma gravação de terceiros está incluída; veja `MUSIC_LICENSES.txt`. O carregamento usa a faixa inteira em memória e pode causar pausa durante a troca; testar em hardware.

## Compilação Xbox 360

1. Use Visual Studio 2010 SP1 com sua própria instalação autorizada do Xbox 360 XDK e integração MSBuild.
2. Abra `NeonKlein.sln` e escolha `Release | Xbox 360`.
3. Compile com Ctrl+Shift+B. O projeto usa o toolset `2010-01`, e o executável esperado é `bin/Xbox 360/Release/default.xex`.
4. Caso o XDK não reconheça o projeto, use a configuração que funcionou na versão 0.1.0 ou crie um Xbox 360 Title no assistente do XDK, adicione os três arquivos de `src/` e desative cabeçalhos pré-compilados.
5. Teste em seu hardware antes de apresentar a versão como funcional no console. Não incluímos SDK, bibliotecas proprietárias ou XEX compilado.

## Windows

Abra a solução com VS2010 e DirectX SDK June 2010, escolha `Release | Win32` e compile. O executável esperado é `bin/Win32/Release/default.exe`. Os headers e libs do DirectX devem estar configurados no ambiente. F12 encerra a aplicação.

## Controles

| Xbox 360 | Teclado | Função |
|---|---|---|
| Analógico esquerdo | WASD | Mover |
| Analógico direito | Setas | Mira manual; automática quando solto |
| D-pad cima/baixo | Setas cima/baixo | Escolher modo no menu |
| D-pad esquerda/direita | Setas esquerda/direita | Selecionar fase desbloqueada no menu Campaign |
| START | Enter | Iniciar, pausar, retomar; menu após derrota/vitória |
| A | Shift | Confirmar, impulso, tentar novamente |
| B | Espaço | Bomba |
| X | X | Alternar efeitos reduzidos |
| Y | Y | Silenciar áudio |
| RB | T | Trocar faixa |
| LB | H | Ocultar/mostrar HUD no Modo Viagem |
| BACK | Esc | Voltar ao menu |

## Validação e limitações

Núcleo compilado em Linux com g++ C++03. Testes automatizados: 36.000 ciclos arcade, 100 conclusões de fase simuladas (sem jogar todos os combates), vitória e créditos, 12.000 ciclos de Modo Viagem sem modificar progresso/recorde, derrota, reinício, seleção de fases e geometria. A renderização Direct3D, áudio XAudio2, escrita de saves em hardware e desempenho alvo de 60 FPS não foram validados neste ambiente. A versão 0.1.0 foi relatada como funcional pelo idealizador; isso não constitui validação da versão 3.0.0 RC2. Este é um candidato a lançamento para testes, não uma versão comercial certificada.

```
g++ -std=c++03 -O2 src/game.cpp tests/test.cpp -o neon-test
./neon-test
```

Efeitos reduzidos diminuem partículas e movimentos do fundo, mas não constituem certificação de acessibilidade ou garantia contra desconforto visual. A música e os gráficos podem ser ajustados após testes reais.

## Licença

Código original sob MIT (veja `LICENSE`). O SDK e componentes Microsoft não estão incluídos e mantêm suas próprias licenças. Trilha sintetizada por parâmetros e notas originais, sem gravações de terceiros; não há garantia jurídica de exclusividade de material gerado por IA.

## Controle de qualidade

Veja `TEST_RESULTS.txt` para o resultado real dos testes e `QA_CHECKLIST.md` para a homologação da demonstração. Os 100 marcadores de conclusão são registrados no save quando gravável. Não há multiplayer, ranking de múltiplas entradas, tradução ou análise espectral real nesta versão.
