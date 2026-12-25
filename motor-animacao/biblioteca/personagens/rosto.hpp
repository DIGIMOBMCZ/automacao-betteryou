// Peças do rosto, separadas e combináveis: sobrancelha, olho, boca.
#pragma once
#include "../../src/traco/traco.hpp"
enum Emocao { NEUTRO, FELIZ, BRAVO, ASSUSTADO, TRISTE, DESCONFIADO };
struct Rosto { Emocao sobr = FELIZ, olho = FELIZ, boca = FELIZ; V2 olhar{0, 0}; float pisca = 0; Emocao sobrAnt = FELIZ; float mist = 1, abre = 1; };
inline Rosto rosto(Emocao e) { Rosto r; r.sobr = r.olho = r.boca = r.sobrAnt = e; return r; }

inline void sobrancelhas(Desenho& d, const Rosto& r, const T2& t, float dx, float y, V3 cor) {
  // {altura interna, altura do meio, altura externa}
  static const float A[6][3] = {{0, 1.6f, 0}, {2.7f, 3.9f, -.4f}, {-3.4f, .4f, 3.2f}, {5.2f, 5.4f, 2.2f}, {4.2f, 2.2f, -1.8f}, {-1.6f, 0, 1.2f}};
  for (int s = -1; s <= 1; s += 2) {
    float a[3]; for (int k = 0; k < 3; k++) a[k] = mixf(A[r.sobrAnt][k], A[r.sobr][k], r.mist); float e = r.sobr == DESCONFIADO && s > 0 ? 4.5f : 0;
    d.risco(tubo({{s * (dx - 5.6f), y + a[0] + e}, {s * dx, y + a[1] + e * 1.2f}, {s * (dx + 6), y + a[2] + e}}, 1.35f, 0, t, [](float u) { return .55f + .6f * std::sin(PI * clampf(u)); }), cor);
  }
}
inline void olhos(Desenho& d, const Rosto& r, const T2& t, float dx, float y) {
  for (int s = -1; s <= 1; s += 2) {
    V2 c{s * dx, y}; float ab = 1 - r.pisca;
    if (ab < .25f) { d.risco(tubo({c + V2{-4, 0}, c + V2{0, -1.2f}, c + V2{4, 0}}, .9f, .9f, t)); continue; }
    float rx = 3.5f, ry = 5.2f * ab;
    if (r.olho == ASSUSTADO) { rx = 6; ry = 7.4f * ab; d.add(oval(c, rx, ry, t), {1, 1, 1}, 3).toon = false; d.risco(oval(c + r.olhar, 1.9f, 2.1f, t)); continue; }
    if (r.olho == DESCONFIADO || r.olho == BRAVO) ry *= .62f;
    V2 o = c + r.olhar; d.risco(oval(o, rx, ry, t)); d.risco(oval(o + V2{-1.1f, ry * .42f}, 1.25f, 1.5f * ab, t), {1, 1, 1}); d.risco(oval(o + V2{1.2f, -ry * .45f}, .6f, .7f * ab, t), {.8f, .8f, .8f});
    if (r.olho == FELIZ) d.risco(tubo({c + V2{-4.8f, -5.6f}, c + V2{0, -7}, c + V2{4.8f, -5.6f}}, .45f, .45f, t), hex(0x9a8f8a)); // bochecha levantada
    if (r.olho == DESCONFIADO) d.risco(tubo({c + V2{-5, ry}, c + V2{5, ry}}, .9f, .9f, t));
  }
}
inline void boca(Desenho& d, const Rosto& r, const T2& t, V2 c, V3 traco = hex(0x111111)) {
  float abre = r.abre;
  if (r.boca == FELIZ || r.boca == ASSUSTADO) {
    bool f = r.boca == FELIZ; float h = (f ? 8.8f : 9.5f) * abre;
    Forma b = f ? mancha({c + V2{-9.4f, 1.6f}, c + V2{-4.5f, .5f}, c + V2{0, .1f}, c + V2{4.5f, .5f}, c + V2{9.4f, 1.6f}, c + V2{7.2f, -h * .62f}, c + V2{0, -h}, c + V2{-7.2f, -h * .62f}}, t) : oval(c + V2{0, -4}, 5, h * .6f, t);
    Peca& p = d.add(b, hex(0x5a1420), 3); p.toon = false; p.silhueta = false;
    Peca& l = d.risco(oval(c + V2{.6f, -h * .98f}, 5.6f, h * .42f, t), hex(0xe8646c)); l.recorte = {b};
    if (f) { Peca& e = d.risco(poli({c + V2{-11, 4}, c + V2{11, 4}, c + V2{9.5f, -2.0f}, c + V2{0, -2.9f}, c + V2{-9.5f, -2.0f}}, t), {1, 1, 1}); e.recorte = {b}; }
    Peca& lin = d.add(b, {}, 3); lin.toon = lin.silhueta = false; lin.alfa = 0;
  } else {
    float k = r.boca == TRISTE || r.boca == BRAVO ? -3.f : r.boca == DESCONFIADO ? .6f : 1.f;
    d.risco(tubo({c + V2{-7, k}, c + V2{0, r.boca == DESCONFIADO ? -.4f : 0}, c + V2{7, r.boca == DESCONFIADO ? 2.6f : k}}, .9f, .9f, t), traco);
  }
}
