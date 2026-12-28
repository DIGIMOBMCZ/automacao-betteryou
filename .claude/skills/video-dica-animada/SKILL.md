---
name: video-dica-animada
description: Cria vídeo explicativo animado por código (Short, Reel ou vídeo deitado) sobre IA, tecnologia ou renda extra, com a voz clonada do dono do canal e o texto entrando palavra por palavra junto com a fala. Use quando pedirem "vídeo no formato do Matheus Celtic", "vídeo explicativo animado", "Short sobre IA", "transforma essa dica em vídeo", "vídeo com a minha voz e animação" ou quando a skill pauta-de-referencias entregar um tema aprovado.
---

# Vídeo-dica animado

Entrega um MP4 pronto a partir de um roteiro. O motor desenha cada quadro por código e a voz comanda tudo: cada palavra aparece no segundo em que é falada.

O método veio do estudo de um canal de referência (`references/estudo-do-canal.md`). Copie o **método**. Nunca copie texto, desenho, personagem, cores, música ou voz de outro criador.

## Passo a passo

1. **Tema.** Uma pessoa, um verbo simples, entendido só pelo título. Se for dica de terceiros, passe antes pela skill `pauta-de-referencias`.
2. **Título e capa antes do roteiro.** Escreva 3 títulos e deixe a pessoa escolher. Regras em `references/roteiro.md`.
3. **Roteiro.** Escreva `cenas.json` (formato abaixo) numa pasta nova fora desta skill, por exemplo `videos/2026-12-28-tema/`. Leia `references/roteiro.md` e `references/visual.md`.
4. **Aprovação do texto.** Mostre o roteiro limpo e o custo da voz: `voz.py <pasta> texto`. Perto de 1 letra = 1 crédito.
5. **Prévia grátis.** Voz-guia, render e medição. Mande a prévia e espere o "pode gerar".
6. **Voz de verdade.** Só depois do sim: gere no ElevenLabs com a voz clonada do dono (liste as vozes dele, nunca adivinhe), baixe o áudio e rode `voz.py <pasta> real audio.mp3`.
7. **Final.** `fazer.sh <pasta>`. Todas as linhas da medição precisam dar OK.
8. **Olhar.** Abra `saida/folha.jpg` e uns quadros soltos. Medida boa não prova que ficou bonito.
9. **Entregar** o vídeo, 3 títulos, legenda e descrição (`references/postagem.md`). Não publique sem ordem.

## Comandos

```bash
S=.claude/skills/video-dica-animada/scripts; P=videos/minha-pasta
$S/instalar.sh                                   # uma vez por máquina
export PYTHON=$HOME/.cache/video-dica/venv/bin/python NODE_PATH=$(npm root -g)
$PYTHON $S/voz.py $P texto                       # texto falado e custo
$PYTHON $S/voz.py $P guia                        # voz provisória grátis
cp $P/voz.wav $P/guia.wav && $PYTHON $S/voz.py $P real $P/guia.wav   # tempo medido em vez de estimado
node $S/render.mjs $P ver 0 2.5 8                # quadros soltos, em segundos
$S/fazer.sh $P                                   # render, som, montagem e medição
```

Um Short de 18 s leva cerca de 1 min 15 s para renderizar com 4 núcleos.

## cenas.json

Veja `exemplo/cenas.json`, que renderiza inteiro.

- `formato`: `"9:16"` ou `"16:9"`. `local`: texto do pin de localização; use a cidade que o dono do canal pediu, ou tire o campo. `tema`: troca as cores (`noite`, `mar`, `gelo`, `preto`, `destaque`, `brilho`). `pronuncia`: grafia falada, muda só a voz (`{"CLAUDE":"clód"}`). `bpm`: ritmo da trilha.
- Cada cena tem `fala`, uma frase de até 4 s:
  - `/` quebra a linha na tela;
  - `*palavra*` negrito, `_palavra_` serifa colorida para emoção, `!PALAVRA!` gigante. A marca vale para uma palavra só. No máximo uma gigante por cena.
- `fundo`: `noite`, `mar`, `gelo` ou `preto`. Não repita o da cena anterior.
- `vira`: `{"em": 6, "fundo": "gelo"}` troca o fundo e avança a câmera na palavra 6. Use em cena com mais de 2,5 s.
- `entrada`: `zoom`, `lado` ou `sobe`. `fonte`: rodapé pequeno com a origem do dado. Todo número precisa dele.
- `obj`: a prova da frase. `em` é o número da palavra em que ele entra (0 = já está na tela):

| tipo | campos |
|---|---|
| `janela` | `titulo`, `texto` (`**x**` destaca), `cps` letras por segundo |
| `numero` | `ate`, `de`, `prefixo`, `sufixo`, `casas`, `rotulo` |
| `lista` | `itens`, `passos` (a palavra em que cada item entra) |
| `barras` | `dados` `[["Antes",4],["Depois",13]]`, `sufixo`, `casas` |
| `imagem` | `arquivo` dentro de `imagens/`, `proporcao` altura/largura |
| `timeline` | `risca`: palavra em que a linha do tempo é riscada |
| `onda`, `quadros` | `dur` / `n` |

Objeto novo: acrescente uma função em `OBJ` no `motor/motor.js`. Ela recebe o tempo e desenha; nunca use relógio nem sorteio, senão os 4 navegadores saem diferentes.

## Regras que não se quebram

- Quadro 0 com o título inteiro e a prova à vista. A cena 1 já faz isso sozinha.
- Só número verdadeiro, com fonte. Nada de promessa de ganho em tema de renda.
- Print e imagem: próprios, ou com licença conferida.
- `medir.py` falhou: conserte o vídeo, não a meta.

## Quando usar outra coisa

- A pessoa aparece falando e quer animação por cima: `motion-vox` ou `animacao-tela-dividida`.
- Cortar vídeo longo: `corte-viral`.
- Filme de lançamento ou 3D: `motionmaxxing`, `pacote-animacao:title-sequence-3d`.
- Gráfico ou mapa complexo: `remotion:*`.
