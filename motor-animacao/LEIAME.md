# Motor de animação

Vídeos verticais em que o código desenha cada quadro (C++) e o FFmpeg monta. Estilo em `estilo.md`.

## Fazer ou refazer um vídeo
```
make                                                              # compila
python3 ferramentas/voz_guia.py videos/<nome> voz.onnx            # voz provisória (Piper), a partir de cenas.md
python3 ferramentas/tempos_da_voz.py videos/<nome> narracao.mp3   # OU a voz de verdade: acha o tempo de cada palavra
python3 videos/<nome>/som.py                                      # efeitos, música e mixagem
./filme videos/<nome> 960 24 rascunho/                            # um arquivo por plano; use 1920 no final
ferramentas/montar.sh videos/<nome> rascunho/ video.mp4
python3 ferramentas/qualidade.py video.mp4 videos/<nome> 960
```
Conferência rápida, 3 imagens por plano: `./filme videos/<nome> 640 24 saida/ -1 3`. Refazer só um plano: troque `-1` pelo número dele (começa em 0) e tire o `3`.

Capa: `CAPA="LINHA 1|LINHA 2" ./filme videos/<nome> 1920 24 saida/ 13 4` gera 4 quadros do plano 14 com o título no lugar da legenda; escolha um.

Dependências: g++, libstb-dev, ffmpeg, Python com numpy, scipy, faster-whisper e, para a voz-guia, piper-tts.

## Onde fica cada coisa
- `src/nucleo` motor 3D; `src/traco` desenho 2D; `src/movimento` curvas, tempos e palco (câmera, atores, legenda)
- `biblioteca/` personagens, objetos e cenários reaproveitáveis
- `videos/<nome>/` roteiro, cenas, planos (`planos.hpp`), tempos e som de cada vídeo
