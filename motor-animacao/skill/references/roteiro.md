# Roteiro e cenas

## Tamanho
20 a 35 segundos. A voz animada fala perto de 3 a 3,4 palavras por segundo: 30 segundos são umas 85 a 100 palavras. Para os tempos de cada cena não chute: `python3 ferramentas/voz_guia.py videos/<nome> mudo` lê `cenas.md`, estima pelo tamanho das palavras e imprime início e fim de cada linha. Copie para a coluna Tempo.

## Estrutura
1. **Gancho, até 2 s.** Uma frase que já traz conflito e o personagem em ação. Se o usuário tiver biblioteca de ganchos ou outra skill de copy disponível, use para gerar opções e escolha uma.
2. **Aperto.** O problema em 3 a 5 imagens, cada uma uma piada visual. A fala diz uma coisa e a imagem acrescenta outra: "e o sonho descia" com um balão em forma de casa murchando.
3. **Virada.** Alguém ou algo muda a conta. É o ponto em que a música passa de menor para maior.
4. **Prova.** Um número simples, com a conta na tela.
5. **Final com quebra.** Uma piada depois da emoção (o cachorro ficou com o melhor quarto).
6. **Chamada.** Uma só, curta: "me chama no direct".

Frases curtas, de gente falando. Números por extenso na fala ("quatro mil") e em algarismos na tela. Um personagem com nome, um desejo e um defeito engraçado. Evite promessa de resultado e "aprovação garantida".

## Ritmo
- Um plano novo a cada 1 a 2,5 s; nos primeiros 5 s nenhum plano passa de 2 s.
- Uma linha da tabela é uma **frase falada**. Se a frase passa de 2,5 s, preveja dois planos na mesma linha e diga em que palavra a imagem troca: "nota rasgada; em *banco*, a porta gigante". Só o final com piada pode segurar um plano longo, porque a câmera revela algo no meio.
- Alterne distância: rosto, corpo, cenário, detalhe da mão. Dois planos seguidos no mesmo enquadramento parecem erro de corte.
- Use pelo menos 4 das 6 expressões ao longo do vídeo.

## cenas.md
Mantenha a tabela com estas sete colunas, nesta ordem. As ferramentas de voz leem a coluna `Fala`, então ela precisa ser exatamente o que será dito, com pontuação (a pontuação também decide onde a legenda quebra).

| # | Tempo | Fala | O que aparece | Expressão | Câmera | Som |

- **O que aparece**: uma ação por plano, que caiba em uma frase.
- **Expressão**: neutro, feliz, bravo, assustado, triste ou desconfiado.
- **Câmera**: nunca parada. Aproxima, recua, contorna, desliza, sobe, desce, impacto.
- **Som**: o objeto que faz barulho na cena.

Prefira o que já existe na biblioteca (lista em `planos.md`) e marque com `(novo)` o objeto ou cenário que não está na lista, para o usuário saber o que encarece. Pose de braço, cabeça e pulo não conta como novo; corpo sentado, deitado, agachado ou abraçando algo conta, porque é outro desenho. Dois ou três objetos novos por vídeo é uma boa medida.

## Sem repetir piada
Leia `cenas.md` dos vídeos que já existem em `videos/`. Cenário e objeto podem voltar; a piada, não. A calculadora que cai e o dono que brinda são do Seu Nilo. Personagem que volta pode continuar uma piada antiga, desde que avance.

## Antes de mostrar
Leia em voz alta na cabeça, confira contagem de palavras, conta dos números, uma chamada só, Maceió dito ou visto. Mostre o texto corrido primeiro e a tabela depois.
