# Conferência

## Rodadas
1. **Por plano, enquanto escreve:** 3 imagens de cada plano, em 640 de altura. Olhe uma a uma, não só a folha.
2. **Rascunho completo** com `fazer.sh <nome> 960 rascunho/`. Olhe as folhas e a sequência de quadros em cada corte.
3. **Crítica de fora.** Se puder abrir um agente, entregue a ele só as folhas, `cenas.md` e o texto abaixo. Quem escreveu o plano enxerga a intenção, não o defeito.
4. Corrija e repita no máximo mais uma vez. Depois disso, mostre ao usuário: ele vê coisa que nenhum de vocês viu.

> Você é diretor de animação. Veja cada quadro e compare com a tabela de cenas. Liste só defeitos que um espectador notaria: plano, tempo, o que está errado e o conserto sugerido, em ordem de gravidade. Procure membro solto ou torto, objeto flutuando ou atravessando outro, texto cortado, coberto ou ilegível, rosto que não combina com a fala, dois planos seguidos iguais, cena que não se entende sem som. Se não houver defeito em um plano, não invente.

## Defeitos que já aconteceram
| Defeito | Regra |
|---|---|
| Legenda partia "mil e / duzentos" ou acabava em "de" | O motor já evita; palavra nova que não pode ficar solta entra em `solta` ou `num`, em `palco.hpp` |
| Primeiro quadro sem legenda | Ela aparece desde o quadro zero; o primeiro quadro vira miniatura |
| Antebraço virava um toco | Cotovelo para fora, mão a 30 cm ou mais dele |
| Aviso de crédito sumia no fundo claro | Use sempre `P.aviso()`, que tem faixa escura |
| Legenda em cima da boca ou dos olhos | Calcule com `P.naTela` e mude altura ou inclinação da câmera (ver `planos.md`) |
| Legenda acende antes da fala | Pausa no meio da frase. As ferramentas já tratam; `palavras em cima da voz` avisa se escapar |
| Faixa escura na borda de baixo do quadro | O chão acaba ali (rua, meio-fio). Aponte a câmera um pouco para cima ou recue o meio-fio |
| Alguém atrás da grade aparece na frente | Recue o ator (ver Atores, em `planos.md`) |
| Selo em cima do rosto ou da legenda | Selo entre y -300 e -560, ou ao lado do rosto; veja em 3 instantes |
| Valor aparecia antes da palavra | Prenda com `T.w(cena, palavra)` |
| Ponto minúsculo antes do selo nascer | `selo` some abaixo de 25% do tamanho; objeto 3D também precisa de tamanho mínimo |
| Personagem dormindo parecia outro | Pose nova usa as mesmas cores, cabelo e traço do personagem |
| Textura "fervendo" | Padrão preso ao objeto, com `hash`, nunca sorteado por quadro |
| Objeto girando sem leitura | Dê pausas: gira, para, gira |
| Cenário flutuando ou vazado por baixo | Em câmera alta ou baixa, confira piso, laje e parede de trás |
| Câmera parada no fim do plano | Mantenha a parte `t / D` na câmera |
| Personagem olhando para o nada | `olhar` aponta para o objeto da cena ou para a câmera |

## Conferência automática
`python3 ferramentas/qualidade.py video.mp4 videos/<nome> <altura>` roda dentro de `fazer.sh`.

- **câmera sempre em movimento** falhou: falta a deriva no plano indicado.
- **cortes no tempo da voz**: dois planos vizinhos quase iguais. Mude o enquadramento.
- **legenda presa à palavra**: algo dourado cruzando a faixa da legenda, ou `tempos.json` trocado depois do render.
- **palavras em cima da voz**: `tempos.json` não bate com `voz.wav`. Refaça os tempos.
- **textura sem fervura**: detalhe fino demais ao longe. Aumente o detalhe ou o tamanho no quadro.
- **volume**: rode `som.py` de novo; se persistir, um efeito está alto demais.

A conferência não vê dois enquadramentos parecidos com fundos diferentes; isso é com o seu olho.

Não afrouxe o limite para passar. Se a medida estiver errada para aquele caso, diga isso ao usuário com o número.
