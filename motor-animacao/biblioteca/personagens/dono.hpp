// O dono do imóvel: careca, óculos escuros, terno branco e taça na mão.
#pragma once
#include "rosto.hpp"
struct PoseDono { float cabeca = 5, corpo = 0, abre = 1, brinde = 0; };
inline Desenho dono(const PoseDono& o) {
  Desenho d; const V3 PELE = hex(0xffffff), TERNO = hex(0xf6eedd), CAM = hex(0x2f4a86), OURO = hex(0xf6bd27);
  auto linho = [](V2 p, V3 c) { return c * (.94f + .08f * fbm(p.x * 2, p.y * 2)); };
  T2 tb = giro(o.corpo, {0, 60}), tc = giro(o.cabeca, {0, 124});
  for (int s = -1; s <= 1; s += 2) { Peca& p = d.add(mancha({{s * 8.f, 1.2f}, {s * 7.5f, 8}, {s * 14.f, 11}, {s * 22.f, 8}, {s * 30.f, 5}, {s * 32.f, 1.8f}, {s * 24.f, .2f}, {s * 14.f, 0}}), hex(0x3a2a22)); p.volume = 2.2f; }
  for (int s = -1; s <= 1; s += 2) { Peca& p = d.add(tubo({{s * 14.f, 64}, {s * 14.f, 13}}, 8.5f, 7), TERNO); p.tex = linho; p.volume = 3; }
  { V2 om = tb({30, 110}); Peca& a = d.add(tubo({om, {54, 88}, {34, 72}}, 8.6f, 7.6f), TERNO); a.tex = linho; a.volume = 3; Peca& m = d.add(oval({33, 71}, 6.5f, 5.6f), PELE); m.volume = 1.5f; }
  Forma tr = mancha({{-24, 120}, {-33, 104}, {-38, 80}, {-34, 58}, {-14, 52}, {14, 52}, {34, 58}, {38, 80}, {33, 104}, {24, 120}, {0, 126}}, tb);
  Forma cab = mancha({{0, 178}, {-16, 175}, {-25, 163}, {-27, 148}, {-29, 136}, {-22, 124}, {-8, 118}, {8, 118}, {22, 124}, {29, 136}, {27, 148}, {25, 163}, {16, 175}}, tc);
  { Peca& p = d.add(tr, TERNO); p.tex = linho; p.volume = 10; p.projeta = {cab}; p.desl = {4, -7}; }
  { Peca& p = d.add(poli({{-13, 124}, {13, 124}, {2, 78}}, tb), CAM); p.silhueta = false; p.recorte = {tr}; p.projeta = {cab}; p.desl = {4, -7}; }
  for (int s = -1; s <= 1; s += 2) { Peca& p = d.add(poli({{s * 10.f, 126}, {s * 22.f, 121}, {s * 24.f, 104}, {s * 17.f, 101}, {2, 78}}, tb), hex(0xfffaf0)); p.silhueta = false; p.volume = 2; p.projeta = {cab}; p.desl = {4, -7}; }
  d.risco(tubo({{-9, 116}, {-4, 106}, {0, 103}, {4, 106}, {9, 116}}, 1.5f, 1.5f, tb), OURO); { Peca& p = d.add(oval({0, 101}, 3.4f, 3.4f, tb), OURO, 2.4f); p.silhueta = false; p.volume = 1; }
  for (float y : {72.f, 62.f}) { Peca& b = d.add(oval({3, y}, 1.8f, 1.8f, tb), CAM, 2); b.silhueta = false; }
  { Peca& p = d.add(poli({{-28, 98}, {-16, 100}, {-18, 90}}, tb), hex(0xe2502f), 2.4f); p.silhueta = false; p.volume = 1; }
  for (int s = -1; s <= 1; s += 2) { Peca& p = d.add(oval({s * 28.f, 149}, 5, 7, tc), PELE); p.volume = 1.5f; }
  { Peca& p = d.add(cab, PELE); p.volume = 6; } d.risco(tubo({{-15, 125}, {0, 121.5f}, {15, 125}}, .5f, .5f, tc));
  d.risco(oval({-10, 170}, 5.5f, 2.6f, tc, 25), hex(0xeef1fb));
  { Rosto r = rosto(FELIZ); r.abre = o.abre; sobrancelhas(d, r, tc, 11, 164, hex(0x6f6a66)); boca(d, r, tc, {0, 139}); }
  for (int s = -1; s <= 1; s += 2) { Forma l = mancha({{s * 11.f - 9, 157}, {s * 11.f, 159}, {s * 11.f + 9, 157}, {s * 11.f + 8, 148}, {s * 11.f, 145}, {s * 11.f - 8, 148}}, tc); d.risco(l, hex(0x16181f)); Peca& b = d.risco(tubo({{s * 11.f - 6, 148}, {s * 11.f - 1, 157}}, 1.3f, 1.1f, tc), hex(0x5a6b8c)); b.recorte = {l}; }
  d.risco(tubo({{-3, 155}, {3, 155}}, 1.1f, 1.1f, tc)); for (int s = -1; s <= 1; s += 2) d.risco(tubo({{s * 19.f, 156}, {s * 26.f, 154}}, 1, 1, tc));
  { V2 om = tb({-30, 110}), m{-50 + 2 * o.brinde, 128 + 12 * o.brinde}; // taça
    { Peca& p = d.add(tubo({m + V2{0, 2}, m + V2{0, 20}}, .9f, .9f), hex(0xdff1f7), 2); p.toon = false; } Forma t = mancha({m + V2{-7, 46}, m + V2{-8, 32}, m + V2{-4, 22}, m + V2{0, 19.5f}, m + V2{4, 22}, m + V2{8, 32}, m + V2{7, 46}, m + V2{0, 46.5f}}); { Peca& p = d.add(t, hex(0xe6f6fb)); p.volume = 2; } { Peca& p = d.risco(caixa2(m + V2{0, 26}, 10, 11, 1), OURO); p.recorte = {t}; p.alfa = .9f; } for (int k = 0; k < 6; k++) d.risco(oval(m + V2{-4.f + 1.6f * k, 25.f + 9 * hash(k, 3)}, .9f, .9f), hex(0xfff3c4)); d.risco(tubo({m + V2{-5, 43}, m + V2{-5.6f, 31}}, .8f, .6f), {1, 1, 1});
    Peca& a = d.add(tubo({om, {-54, 96}, m + V2{0, -4}}, 8.6f, 7.4f), TERNO); a.tex = linho; a.volume = 3; Peca& h = d.add(mancha({m + V2{-6, 5}, m + V2{0, 8}, m + V2{6, 5}, m + V2{6, -4}, m + V2{0, -7}, m + V2{-6, -4}}), PELE); h.volume = 1.8f; for (int i = 0; i < 3; i++) d.risco(tubo({m + V2{6, 3.5f - 3 * i}, m + V2{1, 3.8f - 3 * i}}, .4f, .3f)); }
  return d;
}
