# Catálogo de técnicas

Situação: `pronta` = componente renderizado e conferido. `a testar` = observada, ainda sem componente. `filmar` = depende de gravação, não de código.
Componentes em `assets/kit/tecnicas.tsx` (T02 em `base.tsx`). Origem = ficha em `estudos/`.

| Cód. | Técnica | Quando usar | Componente | Som que acompanha | Situação | Origem |
|---|---|---|---|---|---|---|
| T01 | Vídeo dentro do monitor: reação de 1 s, câmera desce para a tela e fica parada | Gancho. Mostra bastidor e dá motivo para olhar o anúncio | sem componente | som real da sala, clique do play | filmar | E01 |
| T02 | Texto palavra a palavra, sans + serifa itálica | Sempre. É a espinha do estilo | `Texto` | nenhum, a voz conduz | pronta | E01 |
| T03 | Relógio disparando, número atrás da cabeça | "Demora", "perde tempo" | `RelogioCartao` | tique que acelera | pronta | E01 |
| T04 | Cartões pausados: cor vira cinza, ícone de pausa um a um | "Para tudo", interrupção | `Pausados` | 3 cliques | pronta | E01 |
| T05 | Tira cortada: lâmina passa, pedaço gira e cai, resto se junta | "Corta", "elimina", "tira o que não serve" | `TiraCorte` | lâmina a cada corte | pronta | E01 |
| T06 | Carrossel curvo que freia, traço à mão circula a escolhida | "Escolhe", comparar opções | `Carrossel` | passagem + pop | pronta | E01 |
| T07 | Recorte com contorno branco e fundo que apaga | Destacar pessoa ou produto | `RecorteCamadas` | clique | pronta | E01 |
| T08 | Camadas em 3D: frente e fundo se separam, fotos entram atrás da cabeça, tudo fecha | Mostrar construção, "bota atrás" | `RecorteCamadas` | pops em sequência | pronta | E01 |
| T09 | Ondas sonoras roladas com agulha | "Procura música", busca em lista | sem componente | trechos curtos | a testar | E01 |
| T10 | X de erro em dois riscos, cartão escurece, tomba e cai | "Errava", objeção, jeito antigo | `Erro` | 2 riscos + queda | pronta | E01 |
| T11 | Ícone que faz o trabalho: gira e viaja até cada item que muda | Dar autoria à ação; liga uma cena à outra | `Icone` | pop na chegada | pronta | E01 |
| T12 | Digitação com cursor | Pedido, mensagem, busca | `Digita` | teclas baixas | pronta | E01 |
| T13 | Emoji cobre o rosto e é chutado para fora | Quebra de humor, "sem cara de..." | sem componente | pop + passagem | a testar | E01 |
| T14 | Mural: um cartão recua e revela dezenas, que escurecem para o texto | Prova de volume | `Mural` | passagem grande | pronta | E01 |
| T15 | Odômetro: dígitos rolam e travam da esquerda para a direita | O número do vídeo | `Odometro` | rolagem + baque na trava | pronta | E01 |
| T16 | Mural explode para a câmera e sobra uma palavra por vez | Virar da prova para a oferta | `Mural` (explode) | subida, silêncio, baque | pronta | E01 |
| T17 | CTA: ícone, palavra-chave em itálico, sublinhado à mão | Fecho | `Icone` + `Texto` + `Sublinha` | pop + risco | pronta | E01 |
| T18 | Virada: música leve, silêncio curto, grave entra com a cena nova | Passagem do antes para o depois | `som.py` (virada, silencios) | 808 por compasso | pronta | E01 |

## Estruturas

**Antes / depois acelerado (E01):** gancho filmado, dor em 5 ou 6 verbos encenados (8 s), virada sonora, os mesmos verbos resolvidos mais rápido (6 s), prova em número (4 s), promessa em 3 palavras, CTA com palavra para comentar.
O truque é a simetria: o "depois" repete as ações do "antes" na metade do tempo, e a velocidade vira o argumento.
