// Versões deitadas (quarto) e detalhe da mão com caneta.
#pragma once
#include "rosto.hpp"
inline Desenho carameloDeitado(float resp, float pata) {   // de barriga para cima, ~120 cm
  Desenho d; const V3 P = hex(0xd8944a), C = hex(0xf6d9ab), E = hex(0xa8652c); float b = resp * 1.6f;
  auto pelo = [](V2 p, V3 c) { return c * (.86f + .28f * fbm(p.x * .25f, p.y * .9f, 2, 3)); };
  { Peca& r = d.add(tubo({{44, 9}, {58, 6}, {68, 11 + pata}}, 4.4f, 0, {}, [](float u) { return 1 - .45f * u; }), P); r.tex = pelo; r.volume = 1.6f; }
  for (float x : {-4.f, 34.f}) { Peca& p = d.add(tubo({{x, 18}, {x + 5, 31}, {x + 1 + pata, 39}}, 4.6f, 3.6f), P); p.tex = pelo; p.volume = 1.6f; Peca& q = d.add(oval({x + .5f + pata, 41}, 4.6f, 4.0f), C); q.volume = 1.2f; d.risco(oval({x + pata, 41.2f}, 1.7f, 1.4f), hex(0x6b3a2a)); }
  Forma co = mancha({{-20, 6}, {-22, 16}, {-8, 25 + b}, {14, 28 + b}, {36, 24 + b}, {48, 14}, {44, 3}, {20, 0}, {-6, 1}});
  { Peca& p = d.add(co, P); p.tex = pelo; p.volume = 5; Peca& q = d.add(mancha({{-12, 21 + b}, {12, 29 + b}, {34, 25 + b}, {28, 15}, {8, 14}, {-8, 14}}), C, 0); q.silhueta = q.toon = false; q.recorte = {co}; }
  for (float x : {6.f, 44.f}) { Peca& p = d.add(tubo({{x, 16}, {x + 7, 29}, {x + 5 - pata, 35}}, 4.6f, 3.6f), P); p.tex = pelo; p.volume = 1.6f; Peca& q = d.add(oval({x + 4.5f - pata, 37}, 4.6f, 4.0f), C); q.volume = 1.2f; d.risco(oval({x + 4.3f - pata, 37.2f}, 1.7f, 1.4f), hex(0x6b3a2a)); }
  { Peca& p = d.add(mancha({{-22, 22}, {-14, 20}, {-14, 4}, {-22, 3}}), hex(0x1f8f86)); p.volume = 2; }
  Forma ca = mancha({{-20, 24}, {-30, 28}, {-44, 26}, {-52, 17}, {-50, 7}, {-38, 2}, {-24, 3}, {-18, 12}});
  { Peca& e = d.add(mancha({{-24, 6}, {-16, 4}, {-12, -4}, {-20, -7}, {-28, -2}}), E); e.tex = pelo; e.volume = 1.4f; } { Peca& p = d.add(ca, P); p.tex = pelo; p.volume = 4; }
  { Peca& p = d.add(mancha({{-38, 24}, {-50, 22}, {-54, 14}, {-48, 7}, {-38, 8}, {-34, 16}}), C, 0); p.silhueta = p.toon = false; p.recorte = {ca}; }
  { Peca& e = d.add(mancha({{-26, 26}, {-18, 27}, {-12, 20}, {-15, 13}, {-22, 15}}), E); e.tex = pelo; e.volume = 1.4f; }
  d.risco(tubo({{-37, 21}, {-33, 18.6f}, {-29, 20.6f}}, 1, 1)); d.risco(oval({-54, 16.5f}, 3.2f, 3.8f)); d.risco(oval({-54.8f, 18}, .8f, 1), {1, 1, 1});
  { Peca& p = d.add(mancha({{-47, 8.5f}, {-41, 8}, {-41, 0}, {-45, -3.5f}, {-49, 0}}), hex(0xf07c86), 2.6f); p.silhueta = false; p.volume = 1; } d.risco(tubo({{-52, 12}, {-46, 8.4f}, {-38, 9.4f}, {-35, 12}}, .6f, .6f));
  return d;
}
inline Desenho niloDormindo(float resp) {   // no chão, chapéu no rosto, ~175 cm
  Desenho d; float b = resp * 2.2f; auto la = [](V2 p, V3 c) { float k = fractf(p.x / 17); return (k < .5f ? c : k < .62f || k > .88f ? hex(0xfff1dc) : hex(0x2f4a86)) * (.92f + .12f * fbm(p.x * 1.5f, p.y * 1.5f)); };
  { Peca& p = d.add(mancha({{-92, 1}, {-94, 9}, {-78, 14}, {-58, 12}, {-54, 3}, {-72, 0}}), hex(0xfdf6e8)); p.volume = 3; }
  for (float x : {82.f, 90.f}) { Peca& p = d.add(mancha({{x - 6, 2}, {x - 6, 13}, {x - 1, 21}, {x + 5, 20}, {x + 5, 3}}), hex(0xffffff)); p.volume = 2; }
  Forma cab = mancha({{-52, 8}, {-54, 24}, {-64, 34}, {-78, 33}, {-86, 22}, {-84, 10}, {-70, 5}}); { Peca& p = d.add(cab, hex(0xffffff)); p.volume = 4; }
  { Peca& p = d.add(mancha({{-68, 20}, {-62, 34}, {-54, 36}, {-60, 26}, {-58, 14}, {-52, 9}, {-62, 8}}), hex(0x5b3a22)); p.silhueta = false; p.volume = 1.6f; }
  { Peca& p = d.add(mancha({{-56, 1}, {-57, 12}, {-44, 24 + b}, {-16, 31 + b}, {14, 26 + b * .6f}, {48, 17}, {76, 17}, {82, 6}, {80, 0}, {10, -1}}), hex(0xe2502f)); p.tex = la; p.volume = 6; d.risco(tubo({{-30, 26}, {-20, 16}, {-14, 8}}, .5f, .3f)); d.risco(tubo({{20, 24}, {26, 14}}, .5f, .3f)); }
  { Peca& a = d.add(tubo({{-46, 17 + b * .6f}, {-30, 30 + b}, {-10, 31 + b}}, 5.2f, 4.6f), hex(0xffffff)); a.volume = 2; Peca& m = d.add(oval({-7, 31 + b}, 6.2f, 5), hex(0xffffff)); m.volume = 1.4f; }
  T2 t = giro(74, {-78, 34}); auto palha = [](V2 p, V3 c) { return mix(c, hex(0xc9943f), clampf(.16f + .3f * std::sin(p.x * 3) * std::sin(p.y * 3))); };
  Forma copa = mancha({{-94, 36}, {-95, 48}, {-88, 57}, {-78, 54}, {-68, 57}, {-61, 48}, {-62, 36}}, t); { Peca& p = d.add(copa, hex(0xf0cf7c)); p.tex = palha; p.volume = 4; Peca& q = d.add(poli({{-98, 37}, {-58, 37}, {-58, 43}, {-98, 43}}, t), hex(0x1f8f86)); q.silhueta = false; q.recorte = {copa}; }
  { Peca& p = d.add(mancha({{-108, 31}, {-92, 33}, {-78, 34}, {-64, 33}, {-48, 31}, {-54, 37}, {-78, 40}, {-102, 37}}, t), hex(0xf0cf7c)); p.tex = palha; p.volume = 2; }
  return d;
}
inline Desenho maoCaneta(V2 ponta, float trem) {   // ponta da caneta em cm locais
  Desenho d; const V3 PELE = hex(0xffffff); V2 m = ponta + V2{13, 17}; T2 g = giro(trem, ponta);
  { Peca& p = d.add(tubo({m + V2{16, -4}, m + V2{34, -12}, m + V2{70, -30}}, 7.5f, 8.5f, g), PELE); p.volume = 3; Peca& q = d.add(tubo({m + V2{38, -14}, m + V2{76, -33}}, 12, 14, g), hex(0xe2502f)); q.volume = 5; }
  { Peca& p = d.add(mancha({m + V2{-4, 6}, m + V2{6, 12}, m + V2{18, 7}, m + V2{22, -5}, m + V2{14, -13}, m + V2{2, -12}, m + V2{-4, -5}}, g), PELE); p.volume = 4; }
  { Peca& p = d.add(tubo({ponta + V2{2.6f, 3.4f}, ponta + V2{26, 34}}, 1.9f, 1.9f, g), hex(0x2f4a86)); p.volume = .9f; Peca& q = d.add(poli({ponta, ponta + V2{1.2f, 4.7f}, ponta + V2{4.2f, 2.3f}}, g), hex(0xf6bd27), 2); q.volume = 0; Peca& r = d.add(tubo({ponta + V2{24, 31.4f}, ponta + V2{29, 38}}, 2.2f, 2.2f, g), hex(0xf6bd27)); r.volume = .9f; }
  for (int i = 0; i < 3; i++) { V2 b = m + V2{10 - i * 1.2f, 6 - i * 5.2f}; Peca& p = d.add(tubo({b, b + V2{-8, 2.4f}, b + V2{-13.5f + i, -3.6f + i * .4f}}, 3.1f, 2.7f, g), PELE, 2.8f); p.volume = 1.4f; }
  return d;
}
