---
name: vox-recorte
description: Cria Reel vertical narrado no formato "Vox recorte" - fundo preto com pontinhos, fotos recortadas em alta resolução em camadas, uma palavra gigante atrás da pessoa, câmera que atravessa objetos sem corte seco, e boca de papel que abre e fecha quando alguém fala. Use quando pedirem "vídeo formato Vox", "vídeo com recortes", "boca de papel", "boca recortada" ou um vídeo igual ao do 7x1.
---

# Vox recorte

Vídeo 1080x1920, 30 fps, feito em código (HTML + Playwright + ffmpeg). Cada quadro nasce só do tempo: `window.seek(t)`.
Não é o Vox de papel rasgado com textura: aqui o fundo é preto limpo e as fotos têm luz de cinema.

## A gramática (não negociar)
1. **Fundo** quase preto (#0c0c0c) com pontinhos discretos. Uma cor de destaque só (padrão #FF4A12); o resto do texto é branco.
2. **Cada pessoa ou objeto é uma foto colorida recortada**, em camada própria, com brilho fino na borda. Mínimo de 1400 px na pessoa principal.
3. **Uma palavra gigante por cena**, atrás da pessoa; a cabeça cobre um pedaço dela. As letras sobem de trás de uma linha, uma a uma.
4. **Texto pequeno** no alto à esquerda, palavra a palavra, de desfocado para nítido, junto com a voz.
5. **Lugar vira mapa com alfinete. Notícia vira manchete de jornal. Data vira número gigante. Lista vira placar.**
6. **Nunca corte seco**: a câmera mergulha em algo (boca aberta, tela de TV, camisa, bola) e a próxima cena está lá dentro.
7. Tudo entra rápido e freia no fim. A câmera nunca fica 100% parada. Abre em close e recua em menos de 1 s.
8. **Quem fala tem boca de papel**: lábio inferior + queixo recortados com borda branca, descendo conforme o volume da voz, a 12 quadros por segundo.
9. Alfinete com a cidade do cliente visível o tempo todo (`CIDADE` em `data.js`).

## Regras de conteúdo
- Boca de papel só em personagem fictício ou em quem autorizou. Não pôr fala na boca de pessoa real nem alterar a foto dela.
- Todo número, nome e data conferido antes. Jornal cenográfico não leva nome de jornal de verdade.
- Guardar autor e licença de cada foto e som, e pôr o crédito na legenda.

## Passo a passo
1. **Roteiro** de 25 a 45 s, uma ideia por frase, cada frase com um objeto que dê para mostrar. Uma ou duas falas curtas para o boneco.
2. **Voz**: gerar ou receber o áudio. `python3 scripts/voz.py voz.mp3 proj "Cidade" 4.9-6.1 21.7-24.9` mostra o segundo de cada palavra e cria `data.js` (os intervalos são as falas do boneco).
3. **Fotos**: `python3 scripts/recortar.py foto.jpg=proj/assets/nome.png`. Pessoa que fala: de frente, boca fechada, olhar na câmera, fundo liso. Conferir mãos e dedos no recorte.
4. **Brilho e boca**: `python3 scripts/boca.py proj nome` só cria o brilho. Com os pontos do contorno do queixo (cerca de 19, começando no canto esquerdo da linha dos lábios), cria também a boca.
5. **Cenas**: copiar `motor/*` para `proj/` e escrever `proj/film.js` a partir de `exemplo/film.js`. Peças: `cut`, `giant`+`rise`, `small`+`words`, `boneco`+`fala`, `L` (posição, profundidade `p`, giro, desfoque) e a câmera `C`. `p:0` prende na tela.
6. **Quadros parados primeiro**: `node scripts/still.js saida 0 1.5 3 ...`. Ver um por cena e um no meio de cada passagem. Procurar texto cortado, texto sobre rosto e camada vazando.
7. **Render**: `node scripts/render.js <segundos*30> 0 proj` (cerca de 40 s para 32 s de vídeo). Para refazer só um trecho, passar o quadro inicial.
8. **Som**: `exemplo/mix.py` mostra voz por cima, efeito com o pico no evento e efeitos abaixando durante a fala. Alvo: -14 LUFS, pico -1,5 dB, efeitos uns 12 dB abaixo da voz.
9. **Montar**: `ffmpeg -framerate 30 -i fr/%04d.jpg -i mix.wav -c:v libx264 -crf 16 -pix_fmt yuv420p -c:a aac -b:a 256k -shortest -movflags +faststart final.mp4`

## Armadilhas já resolvidas
- Medir largura de texto com a camada escondida dá zero e o texto sai cortado: usar sempre `lx()`.
- Cena que nasce dentro da outra: esconder os objetos vizinhos até a hora deles, senão aparecem por cima do rosto.
- Recorte automático de jornal ou placa costuma comer a mão que segura: recuperar pela cor da pele.
- Marca-texto do jornal com a largura da palavra, não da coluna.

## O que não vem junto
Fotos, narração e efeitos do exemplo ficam de fora por causa das licenças. `exemplo/film.js` serve de modelo e espera esses arquivos em `assets/`,
além de `UF` (mapa do Brasil: pacote `@svg-maps/brazil`, CC BY 4.0). Fontes Instrument Sans e Fraunces: licença SIL OFL 1.1.
