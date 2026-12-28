# Visual e som

## O que prende
- **A tela prova a fala.** Falou de dado, mostra o dado. Falou de ferramenta, mostra a tela dela.
- **Hierarquia.** Palavras de ligação pequenas, a importante em negrito, a decisiva gigante, a emotiva em serifa colorida.
- **Uma cor de destaque só.** Verde e vermelho apenas para ganhou e perdeu.
- **Fundo muda a cada bloco**, e a câmera nunca para.
- **Cartão levemente inclinado**, com brilho na borda. Nunca chapado no centro.

## Proibido
Texto parado no meio da tela, grade de caixinhas iguais, tudo entrando com o mesmo efeito, ícone genérico no lugar da prova, tela vazia por mais de meio segundo.

## Metas (`medir.py`)
| Medida | Short | Longo |
|---|---|---|
| Quadros parados | menos de 30% | menos de 30% |
| Trocas de imagem a cada 10 s | 4 ou mais | 2,5 ou mais |
| Cena mais longa | 4 s | 7 s |
| Volume / pico | -14 LUFS / abaixo de -1 dB | igual |

No estudo, os virais tinham de 5,4 a 13,4 trocas a cada 10 s e os fracos de 2,5 a 4,7. O jeito de contar dele não é idêntico ao nosso, então 4 é o piso, não o alvo.

## Som
- Efeito tem motivo: sopro no corte, batida na palavra gigante, clique na digitação, estalo quando um item entra.
- A trilha abaixa sozinha quando há fala.
- Ouça as palavras que o `voz.py real` listar como não reconhecidas. Costuma ser pronúncia errada: regrave só aquela frase.

## Pedindo ajuste
Use número, não adjetivo. "Mais dinâmico" vira "6 trocas a cada 10 s e entrada em 0,2 s".
