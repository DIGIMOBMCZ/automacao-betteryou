# Motor de animação

Vídeos verticais em que o código desenha cada quadro (C++) e o FFmpeg monta. Estilo em `estilo.md`.

## Fazer ou refazer um vídeo
```
ferramentas/preparar.sh                                           # instala o que falta e baixa os modelos de voz
ferramentas/novo_video.sh <nome>                                  # cria videos/<nome>/ a partir do modelo
python3 ferramentas/voz_guia.py videos/<nome> modelos/voz.onnx    # voz provisória, a partir de cenas.md
python3 ferramentas/tempos_da_voz.py videos/<nome> narracao.mp3 modelos/whisper   # OU a voz de verdade: acha o tempo de cada palavra
ferramentas/fazer.sh <nome> 960 rascunho/                         # compila, som, planos, montagem, folhas e conferência
ferramentas/fazer.sh <nome> 1920 final/                           # final
```
Um plano só (o número começa em 0): `make VIDEO=<nome> && videos/<nome>/filme 960 24 rascunho/ 4`. Conferência rápida, 3 imagens por plano: `videos/<nome>/filme 640 24 saida/ -1 3` e `python3 ferramentas/folha.py saida/ saida/folhas`.

Capa: `CAPA="LINHA 1|LINHA 2" videos/<nome>/filme 1920 24 saida/ 13 4` gera 4 quadros do plano 14 com o título no lugar da legenda; escolha um.

Ficha de personagem: `make elenco QUEM='donaCida()' && ./elenco ficha.png`.

O método completo (roteiro, planos, personagens, som, conferência) está em `skill/`. `ferramentas/empacotar_skill.sh` gera o arquivo `.skill` com uma cópia do motor.

## Onde fica cada coisa
- `src/nucleo` motor 3D; `src/traco` desenho 2D; `src/movimento` curvas, tempos e palco (câmera, atores, legenda)
- `ferramentas/` voz, sons, montagem, folhas de contato e conferência
- `biblioteca/` personagens, objetos e cenários reaproveitáveis
- `videos/<nome>/` roteiro, cenas, planos (`planos.hpp`), tempos e som de cada vídeo
