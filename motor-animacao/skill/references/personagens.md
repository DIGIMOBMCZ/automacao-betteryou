# Personagens

## Quem já existe
Seu Nilo (`nilo(p)`: chapéu de palha, bigode, camisa florida), Dona Cida (`pessoa(donaCida(), p)`: coque grisalho, óculos, vestido de bolinha), Jéssica (`jessica()`: cachos, listras), Beto (`beto()`: boné, barba, xadrez), Lia (`lia()`: cabelo longo, camiseta turquesa), Neide (`neide()`: feirante, cabelo no queixo, lenço listrado, avental), o cachorro Caramelo (`caramelo(k)`), o dono do prédio (`dono(o)`), e as poses deitadas `carameloDeitado`, `niloDormindo` e `maoCaneta`. Todos em `biblioteca/personagens/`.

## Criar um novo
Copie uma função de `elenco.hpp` e mude o `Visual`:

- cores: `pele, roupa, gola, calca, barra, sapato, cabelo, sobrancelha, chapeuCor, fita, oculosCor` com `hex(0xRRGGBB)`
- `estampa`: `lisa()`, `floral`, `listras(cor)`, `poa(cor)`, `xadrezado(cor)`
- `corte`: `CURTO, LONGO, COQUE, CACHEADO, CARECA, CHANEL` (`CURTO` sem chapéu fica masculino; mulher de cabelo curto, use `CHANEL`); `chapeu`: `SEM_CHAPEU, PALHINHA, BONE`
- liga e desliga: `camisaAberta, vestido, bigode, barba, oculos, cilios, brinco, avental, lenco` (cores em `aventalCor, aventalBarra, lencoCor, lencoBarra`)

`pele` branca é o estilo aprovado (traço de quadrinho); tons de pele funcionam se o usuário quiser.

Um personagem bom se reconhece só pela silhueta: dê a cada um **um** volume próprio na cabeça e **uma** estampa. Não repita a combinação de quem divide a cena com ele. Evite roupa dourada ou amarela: a legenda passa na altura do peito e a palavra da vez é dourada.

Se faltar uma peça (crachá, avental, bengala), acrescente em `pessoa.hpp` atrás de um campo novo desligado por padrão. Assim os outros personagens não mudam.

Desconfie de semelhança com personagem famoso, principalmente em orelha, laço, bigode, chapéu e luva. Se lembrar algum, mude a forma ou a estampa.

## Ficha
```bash
make elenco QUEM='donaCida()' && ./elenco saida/ficha.png
```
Sai uma folha com as 6 expressões e 2 poses. Olhe: sobrancelha coberta pelo cabelo ou chapéu, óculos sobre os olhos, boca sumindo na barba, brinco solto. Depois veja o personagem dentro de um cenário, num quadro real do vídeo, porque cor de roupa que some no fundo só aparece ali. É essa imagem que vai para a Parada 1.

## Pose
`Pose p = parado(FELIZ); P.vida(p);` dá braços soltos, respiração e piscada. Medidas em centímetros, origem entre os pés, cabeça de 122 a 190, ombros perto de 118.

| Campo | O que faz |
|---|---|
| `rosto = rosto(BRAVO)` | troca sobrancelha, olho e boca juntos |
| `rosto.sobrAnt` e `rosto.mist` (0 a 1) | a sobrancelha passa de uma emoção para a outra |
| `rosto.olhar {x, y}` | para onde olha, de -2,5 a 2,5; olhe para o objeto da cena |
| `cabeca`, `corpo` | graus de inclinação |
| `maoD/cotD`, `maoE/cotE` | mão e cotovelo; D é a direita **da tela** |
| `peD`, `peE` | pés; levante um para andar |
| `temChave`, `chave` | chave na mão D e seu ângulo |
| `aponta` | a mão E levanta o indicador |

Posições que já funcionam: mão na cintura `maoE {-27,72} cotE {-47,91}`; apontando `maoE {-49,134} cotE {-46,98}`; chave erguida `maoD {52,141} cotD {45,104}`; mãos no peito `maoD {24,116} cotD {42,92}`; braços para cima `maoD {38,146} cotD {46,112}`; mão na testa, procurando `maoD {30,163} cotD {55,131}`.

`DESCONFIADO` parece convencido, não perdido. Para quem procura ou tem dúvida, use `TRISTE` com `olhar` indo e voltando, ou misture: `p.rosto.boca = TRISTE`.

O cotovelo precisa ficar para fora do corpo e a uns 30 a 45 cm da mão. Mão perto demais do ombro dobra o antebraço sobre a manga e parece um toco.
