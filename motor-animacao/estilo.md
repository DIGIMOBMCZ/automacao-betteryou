# Estilo: personagem 2D em cenário 3D

Estado: **aprovado em 24/12/2026**, pelo primeiro quadro (`videos/estilo/quadro_estilo.png`).

| Item | Valor (1080×1920) | Onde está |
|---|---|---|
| Contorno externo / traço interno | 8 px / 3 px, `#111111` | `src/traco/traco.hpp` |
| Sombreado do personagem | 3 tons; sombra = cor × 0,66, puxada para o azul | `src/traco/traco.hpp` |
| Contorno dos objetos 3D próximos | ~2 px, some com a distância | `src/nucleo/render.hpp` |
| Luz | sol do alto à esquerda, 44° de altura; céu azulado de preenchimento | `src/nucleo/render.hpp` |
| Foco | nítido até 5,5 m; fundo com até 5 px; primeiro plano ~13 px | `src/nucleo/render.hpp` |
| Câmera do quadro | 1,02 m de altura, 55° de abertura vertical | `src/quadro.cpp` |
| Vinheta | até 10% | `src/nucleo/render.hpp` |
| Legenda | Baloo 2 ExtraBold, 72 px de caixa alta, centro a 58% da altura | `src/quadro.cpp` |

Paleta: coral `#E2502F`, turquesa `#1FA39A`, ouro `#F6BD27`, azul `#2F4A86`, creme `#FDF6E8`, papelão `#D9A066`, folha `#5FAE45`, céu `#4F9FE8`.

## Rodar

Precisa de `g++`, `libstb-dev` e `make`.

```bash
make && ./quadro saida.png 1920 1   # altura; 1 = com legenda e PIN
```

Compilar com `-ffast-math` faz o programa quebrar: não use.
