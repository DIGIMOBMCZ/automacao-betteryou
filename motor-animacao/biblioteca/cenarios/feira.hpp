// O ponto da Neide: a mesma esquina em três tempos (feira de antigamente, tapume de obra, prédio pronto).
#pragma once
#include "palco.hpp"
#include "../objetos/feira.hpp"
inline MatsFeira criarMatsFeira(Cena& c, const Fonte& f) {
  auto m = [&](Tipo t, uint32_t a, uint32_t b = 0, float e = 1, bool k = false, int im = -1) { return c.material({t, hex(a), hex(b), e, k, im}); };
  auto txt = [&](const char* s, int w, int h) { c.imgs.push_back(f.carimbo(s, w, h, .07f)); return (int)c.imgs.size() - 1; };
  MatsFeira F; F.manga = m(COCO, 0xf6a531, 0xe0632a, 1, true); F.limao = m(COCO, 0x8cc152, 0x4f8f35, 1, true); F.tapume = m(PINTURA, 0x4f86c6, 0, 1, true); F.palhaCesto = m(PALHA, 0xd9a45c, 0xa8703a, 1, true);
  F.nome = m(IMAGEM, 0xfdf6e8, 0xc3341c, 1, false, txt("BANCA DA NEIDE", 800, 221)); F.obra = m(IMAGEM, 0xfdf6e8, 0xe2502f, 1, true, txt("OBRA", 800, 400)); return F;
}
enum Epoca { FEIRA, OBRA, PREDIO };
inline void esquina(Malha& b, const Mats& M, const MatsCena& N, const MatsFeira& F, Epoca e, bool placaObra = true) {
  b.novoObjeto(); b.mat = N.cimento; b.placa({-14, 0, 2.2f}, {-14, 0, 40}, {14, 0, 40}, {14, 0, 2.2f}); b.novoObjeto(); b.mat = M.meioFio; b.caixa({0, -.05f, 2.15f}, {14, .062f, .07f}, .015f, 2); b.novoObjeto(); b.mat = M.asfalto; b.placa({-14, -.13f, -8}, {-14, -.13f, 2.2f}, {14, -.13f, 2.2f}, {14, -.13f, -8});
  { Lugar l(b, mover(-6.3f, 0, 5.6f)); casinha(b, M, N, N.amarela, 3.4f, true); } { Lugar l(b, mover(3.75f, 0, 5.6f)); casinha(b, M, N, N.rosa, 3.4f, true); }
  if (e == FEIRA) { b.novoObjeto(); b.mat = N.rosa; b.caixa({.42f, .55f, 5.9f}, {3.3f, .55f, .10f}, .02f, 1); b.novoObjeto(); b.mat = M.branco; b.caixa({.42f, 1.13f, 5.9f}, {3.34f, .05f, .15f}, .02f, 2); for (int i = 0; i < 7; i++) { Lugar l(b, mover(-2.5f + i * .95f, .95f, 6.7f)); arbusto(b, M, .62f + .2f * hash(i, 3), i, 90); } { Lugar l(b, mover(-1.35f, 0, 8.5f)); coqueiro(b, M, 5.6f, .6f, 21, 22); } { Lugar l(b, mover(1.75f, 0, 10.5f)); coqueiro(b, M, 6.8f, -.5f, 24, 20); } }
  if (e == OBRA) { { Lugar l(b, mover(0, 0, 5.75f)); tapume(b, F, M, -2.85f, 3.7f, 2.05f); }
    if (placaObra) { b.novoObjeto(); b.mat = M.branco; b.caixa({1.02f, 1.66f, 5.67f}, {.60f, .31f, .02f}, .012f, 2); b.novoObjeto(); b.mat = F.obra; retangulo(b, 1.02f, 1.66f, 5.645f, .57f, .285f, 1); } }
  if (e == PREDIO) {   // varandas em y = 3,91 e 6,91, piso em z de 5,2 a 7,2
    { Lugar l(b, mover(-2.75f, 0, 5.75f)); predio(b, M, 8.6f, 8, 4, 1, M.reboco, M.azul, false); for (int s = 0; s < 2; s++) { b.novoObjeto(); b.mat = M.branco; b.caixa({1.6f + s * 3.1f, 1.35f, .68f}, {.98f, 1.40f, .04f}, .02f, 1); b.novoObjeto(); b.mat = M.vidro; b.caixa({1.6f + s * 3.1f, 1.33f, .65f}, {.88f, 1.32f, .03f}, .01f, 1); } }
    { Lugar l(b, mover(2.55f, 0, 4.9f)); vasoEspada(b, M, 4); }
  }
}
