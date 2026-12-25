# Planos em código

`videos/<nome>/planos.hpp` devolve a lista de planos. O modelo criado por `novo_video.sh` compila e serve de partida; `videos/piloto-chave/planos.hpp` tem 16 planos aprovados para copiar ideias.

**Sumário:** anatomia · mundo e medidas · movimento · câmera · atores · textos · cenários · objetos · objeto novo · receitas

## Anatomia
```cpp
add(T.c[1].i, [](Palco& P) { mundoCozinha(P); mesaPosta(P); },   // montar: cenário parado, uma vez
    [=](Palco& P, float t, float D) { ... });                    // cada quadro: t = segundos no plano, D = duração
```
- `T.c[k].i` é o início da cena k (conta do zero). `T.w(cena, palavra)` é o início de uma palavra (conta do **um**). Prenda ação e corte à palavra, nunca a um número fixo: a voz definitiva muda os tempos.
- O primeiro plano começa em `0`. Os planos vão em ordem.
- Dentro do quadro use `t` relativo: `float tB = T.w(3, 4) - T.c[2].i;`, capturado por valor.
- O que se mexe vai em `P.c.movel`; o que não se mexe, em `P.c.malha`, no `montar`. Pôr cenário grande no móvel deixa o render muito mais lento.
- Não use sorteio que muda por quadro. Para variar, `hash(i, semente)`, que é sempre igual.

## Mundo e medidas
Metros. X para a direita, Y para cima, Z para longe da câmera. Chão em y = 0. Personagem tem 1,80 m e em geral fica em z de 3,1 a 3,4. Mesa: tampo em y = 0,78, centro em z = 2,5.

Tela: 1080 × 1920, com Y **negativo para baixo** e origem no alto. Rosto perto de y -650 a -900, legenda em -1120, PIN em -330. Deixe livres os 220 px do alto e os 350 de baixo, onde o aplicativo põe botões, e não encoste texto na direita abaixo de -1100.

**A legenda não pode cair no rosto.** Ela ocupa a faixa de -1070 a -1170. `V2 r = P.naTela({x, 1.5f, z});` diz onde o rosto (altura 1,5) cai com a câmera do momento; mantenha `r.y` acima de -980 ou abaixo de -1290. Num rosto próximo, câmera a 1,36 m com inclinação perto de -4 resolve. Olhando de baixo, passe de 20 graus, para o rosto ficar abaixo da legenda.

Transformações: `mover(x,y,z)`, `girarX/Y/Z(graus)`, `escala(x,y,z)`, combinadas com `*`. `Lugar l(b, transformação);` vale até a chave `}` fechar.

## Movimento
| Função | Para quê |
|---|---|
| `disparaEDeriva(t, D)` | câmera: 85% do caminho em 0,35 s e o resto deriva até o corte |
| `mola(t)` | algo que aparece ou cresce; passa do ponto e volta |
| `impacto(t, força)` | tremida depois de batida |
| `suave(a, b, t)` | 0 a 1 com começo e fim macios |
| `std::sin(t * 9)` | vida: balanço, tremor, respiração |

Tudo no quadro deve se mover um pouco, mas uma coisa de cada vez chama a atenção.

## Câmera
`P.cam = misto(vistaA, vistaB, .55f * u + .45f * t / D);` com `Vista {posição, giro, inclinação, abertura}`, abertura 55. A parte `t / D` garante que ela nunca pare. Rosto próximo: câmera a 1,5 m de altura e z perto de 1,3. Corpo inteiro: z perto de 0 a -0,5 com altura 1,1. Plano alto: y 7 a 11 e inclinação -10 a -20.

## Atores
`P.ator(desenho, {x, y, z}, raioDaSombra, graus, {larg, alt}, tamanho)`. Use `{1 - .03f*k, 1 + .04f*k}` para esticar no pulo. Criança: tamanho .7. Dois atores: afaste ao menos 0,85 m em x, ou use z diferente. Quem fica na frente é decidido pelos pés: com câmera inclinada mais de 12 graus, alguém logo atrás de uma grade ou mesa pode aparecer na frente dela. Recue o ator de 0,25 a 0,6 m e confira.

Objeto na mão: desenhe no próprio `Desenho d = pessoa(v, p); notaNaMao(d, p.maoE + V2{-1, 3}, 20); P.ator(d, ...)`.

## Textos
- Legenda e PIN são automáticos. Não os desenhe.
- `P.selo("R$ 1.200", {x, y}, altura, cor, giro, mola(t - inicio));` texto grande com contorno. Altura 80 a 110, rótulo 42 a 56. Confira a largura com `P.larg(texto, altura)`; máximo 960.
- `P.aviso();` aviso de crédito, obrigatório quando há renda ou parcela.
- `P.pino({x, y}, tamanho);` pino grande.
- Palavras no cenário: `P.escreve(P.N.aluguel, "VENDE-SE")` no `montar`. Servem `aluguel, banco, bilhete, boleto, quadro`. Telas da calculadora: `P.escreveImg(P.N.telas[0], "35%")` e, no quadro, `P.c.mats[P.N.tela].img = P.N.telas[0];`.
- Placa nova: `int m = P.placa("FEIRA", 0xfdf6e8, 0xe2502f);` e depois `b.mat = m; retangulo(b, x, y, z, meiaLarg, meiaAlt, 1);`

## Cenários (no `montar`)
| Chamada | Lugar |
|---|---|
| `mundoCozinha(P, comLustre)` e `mesaPosta(P)` | cozinha com janela, geladeira e mesa. Use `false` se um selo for ficar no alto |
| `quarto(b, M, N)` | quarto com cama em (.05, 0, 4.25) |
| `rua(b, M, N)` | casinhas coloridas com calçada |
| `fachadaBanco(b, M, N)` | banco; some `portaGiratoria(b, M, angulo)` em z = 4.9 |
| `orla(P.c, P.M, primeiroPlano, comKombi)` | orla de Maceió, mar, coqueiros, prédios |
| `terraco(b, M, N, altura)` | cobertura; combine com `orla` |
| `esquina(b, M, N, F, FEIRA)`, `OBRA` ou `PREDIO` | a mesma esquina em três épocas. Precisa de `#include "../../biblioteca/cenarios/feira.hpp"`; veja `videos/neide/planos.hpp` |

`b` é `P.c.malha`, `M` é `P.M`, `N` é `P.N`.

## Objetos
`mesa(b,M,hx,hz,h)` `cadeira(b,M)` `nota(b,N,torce,sem)` `moeda(b,N,r)` `pilha(b,N,n,r,sem)` `xicara(b,M)` `geladeira(b,M,N)` `lustre(b,M,bal)` `calculadora(b,N)` `pizza(b,M,N,[&](int f){return 0.f;})` (10 fatias) `cama(b,M,N)` `casinha(b,M,N,cor,larg,porta)` `placaAluguel(b,M,N,h,ang)` `placaVendido(b,M)` `seta(b,M,h)` `balaoCasa(b,M,cheio)` `predio(b,M,larg,prof,andares,sem,reboco,faixa,detalhe)` `caixaMudanca(b,M,{x,y,z},etiqueta)` `abajur(b,M)` `vasoEspada(b,M,sem)` `coqueiro(b,M,alt,incl,sem)` `arbusto(b,M,r,sem)` `kombi(b,M)` `carrinhoCoco(b,M)` `banco(b,M)` (de praça) `poste(b,M)` `jangada(b,M)`

Em `objetos/feira.hpp`: `bancaFeira(b,M,F)` `caixoteFrutas(b,M,fruta,hx,hz,nx,nz,r,sem)` `manga(b,F,r)` `cestoNaCorda(b,M,F,alto,cheio)` `tapume(b,F,M,x0,x1,h)` e, no desenho do personagem, `mangaNaMao(d, p.maoD)`.

## Objeto novo
Escreva como função em `biblioteca/objetos/`, na origem, com cores da paleta (`M.coral, M.turq, M.ouro, M.navy, M.creme, M.branco, M.madeira, M.folha, M.metal, M.preto, M.azul, M.vidro, M.tecido, M.papelao`…):
```cpp
inline void mala(Malha& b, const Mats& M) {
  b.novoObjeto(); b.mat = M.coral; b.caixa({0, .30f, 0}, {.22f, .28f, .11f}, .05f, 4);   // centro, METADE dos lados, raio do canto, divisões
  b.novoObjeto(); b.mat = M.metal; b.tubo({{-.08f, .58f, 0}, {-.08f, .72f, 0}, {.08f, .72f, 0}, {.08f, .58f, 0}}, [](float) { return .012f; }, 8);
}
```
Também há `b.esfera(centro, raio, divisões)`, `b.torno(perfil {{raio, altura}…}, lados, base)`, `prisma(b, polígono, z0, z1)` e `retangulo`. `b.novoObjeto()` antes de cada peça cria o contorno entre elas. Cantos arredondados e proporção exagerada combinam com o traço; miudeza some. Fumaça e poeira feitas de esferas parecem ovos: prefira outra ideia.

Para usar no vídeo, some o `#include "../../biblioteca/objetos/<arquivo>.hpp"` no alto de `planos.hpp`. Se precisar de cor fora da paleta, crie o material no `montar` e guarde o número para o quadro, porque cada plano monta o seu mundo:
```cpp
auto cor = std::make_shared<int>();
add(0, [=](Palco& P) { *cor = P.c.material({PINTURA, hex(0x4f86c6), hex(0), 1, true, -1}); },
    [=](Palco& P, float t, float D) { P.c.movel.novoObjeto(); P.c.movel.mat = *cor; /* peças */ });
```

## Receitas
**Cai e bate:** `const float B = .3f; float q = t - B;` altura `q < 0 ? y0 + 1.9f*(1-(t/B)*(t/B)) : y0`; depois `P.cam.pitch += impacto(q, 2.f)` e susto do personagem enquanto `q < .6f`.
**Pula:** `float pu = std::sin(PI * clampf((t - a) / .3f));` em y (`.10f*pu`) e no estica.
**Anda:** `float w = t * 11; p.peE.y = max(0.f, 10*std::sin(w)); p.peD.y = max(0.f, -10*std::sin(w));` e mova x ou z do ator.
**Número que troca:** `P.selo("RENDA", …)` antes de `tP`, `P.selo("PARCELA", …)` depois, cada um com `mola(t - início)`, no mesmo lugar.
**Revela no fim:** mantenha `Vista A` até a palavra da piada e só então `misto(A, B, disparaEDeriva(t - tJ, D - tJ))`.
**Muda de humor:** `p.rosto = rosto(TRISTE); p.rosto.sobrAnt = NEUTRO; p.rosto.mist = suave(.1f, .6f, t);`

Se um plano copiado do piloto precisar de contas novas, confira três instantes (começo, meio, fim) em imagem antes de seguir para o próximo.
