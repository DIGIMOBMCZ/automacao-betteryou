// Caramelo: o vira-lata que acompanha a mudança.
#pragma once
#include "rosto.hpp"
struct PoseCaramelo { float rabo = 0, cabeca = 6, pisca = 0; V2 olhar{-.8f, .7f}; };
inline Desenho caramelo(const PoseCaramelo& o) {
  Desenho d; const V3 P = hex(0xd8944a), C = hex(0xf6d9ab), E = hex(0xa8652c);
  auto pelo = [](V2 p, V3 c) { return c * (.86f + .28f * fbm(p.x * .9f + p.y * .25f, p.y * .18f, 2, 3)); };
  T2 tc = giro(o.cabeca, {-3, 38});
  { Peca& r = d.add(tubo({{13, 8}, {24, 9}, {30, 18 + o.rabo * .4f}, {27 + o.rabo, 29}}, 4.4f, 0, {}, [](float u) { return 1 - .45f * u; }), P); r.tex = pelo; r.volume = 1.8f; }
  Forma co = mancha({{-6, 42}, {-12, 30}, {-12.5f, 14}, {-7, 4}, {6, 2.5f}, {17, 3.5f}, {20.5f, 12}, {16, 26}, {8, 39}, {2, 43}});
  { Peca& p = d.add(co, P); p.tex = pelo; p.volume = 5; }
  { Peca& p = d.add(mancha({{-7, 38}, {-11, 27}, {-9, 14}, {-3, 13}, {0, 25}, {-1, 36}}), C, 0); p.silhueta = false; p.toon = false; p.recorte = {co}; p.tex = pelo; }
  { Peca& p = d.add(mancha({{8, 20}, {18, 16}, {21, 6}, {16, 1}, {7, 1.5f}, {4, 9}}), P); p.tex = pelo; p.volume = 3; Peca& q = d.add(mancha({{4, 0}, {3, 4}, {9, 5}, {17, 4}, {18, .6f}, {11, 0}}), C); q.volume = 1.2f; }
  for (float x : {-9.f, 0.f}) { Peca& p = d.add(tubo({{x + .5f, 22}, {x, 12}, {x - .6f, 3.5f}}, 3.9f, 3.3f), P); p.tex = pelo; p.volume = 1.6f; Peca& q = d.add(mancha({{x - 5.4f, .2f}, {x - 5.6f, 3.2f}, {x - 1, 5}, {x + 3, 3.4f}, {x + 3, .2f}}), C); q.volume = 1.2f; d.risco(tubo({{x - 3, .6f}, {x - 2.8f, 2.6f}}, .3f, .2f)); d.risco(tubo({{x - .6f, .6f}, {x - .5f, 2.6f}}, .3f, .2f)); }
  Forma ca = mancha({{-4, 67}, {-14, 64}, {-18, 55}, {-18.5f, 46}, {-12, 39.5f}, {-3, 37.5f}, {6, 39.5f}, {12.5f, 46}, {12, 55}, {7, 64}}, tc);
  { Peca& b = d.add(mancha({{-13, 41}, {-4, 37.5f}, {8, 41}, {6, 34.5f}, {-3, 25}, {-10, 34}}), hex(0x1f8f86)); b.volume = 1.8f; b.projeta = {ca}; b.desl = {1, -3}; }
  { Peca& p = d.add(ca, P); p.tex = [=](V2 q, V3 k) { return pelo(tc.inv(q), k); }; p.volume = 4; }
  { Peca& p = d.add(mancha({{-4, 56}, {-13, 51}, {-15.5f, 45}, {-10, 40}, {-3, 38.5f}, {4, 40}, {9, 45}, {6, 51}}, tc), C, 0); p.silhueta = false; p.toon = false; p.recorte = {ca}; }
  for (int s = -1; s <= 1; s += 2) { float x = -3 + s * 12.5f; Peca& e = d.add(mancha({{x - s * 5, 65}, {x + s * 2, 67.5f}, {x + s * 8, 60}, {x + s * 8.5f, 50}, {x + s * 4, 48.5f}, {x + s * 0, 56}}, tc), E); e.tex = pelo; e.volume = 1.5f; }
  Rosto r; r.olho = NEUTRO; r.pisca = o.pisca; r.olhar = o.olhar; T2 to = tc; Desenho aux; olhos(aux, r, giro(0, {0, 0}, {-3, 0}, 1), 6.6f, 56); for (auto& p : aux.pecas) { for (auto& c : p.f.cont) for (auto& q : c) q = to(q); p.f.lo = {1e9f, 1e9f}; p.f.hi = {-1e9f, -1e9f}; p.f.fechar(); d.pecas.push_back(p); }
  for (int s = -1; s <= 1; s += 2) d.risco(tubo({{-3 + s * 4.6f, 65.2f}, {-3 + s * 8.2f, 64.4f}}, 1.1f, .8f, tc), hex(0x4a2a12));
  Forma bo = mancha({{-9, 45.6f}, {-3, 44.6f}, {3, 45.6f}, {1.5f, 40.6f}, {-3, 38.8f}, {-7.5f, 40.6f}}, tc); { Peca& p = d.add(bo, hex(0x5a1420), 2.6f); p.toon = false; p.silhueta = false; }
  { Peca& p = d.add(mancha({{-6, 42.5f}, {-.5f, 42.5f}, {.2f, 36}, {-2.8f, 33}, {-6, 36}}, tc), hex(0xf07c86), 2.6f); p.silhueta = false; p.volume = 1; d.risco(tubo({{-3, 42}, {-2.9f, 36.5f}}, .3f, .2f, tc), hex(0xb84a56)); }
  d.risco(tubo({{-11, 47.4f}, {-7, 45.2f}, {-3, 46.8f}, {1, 45.2f}, {5, 47.4f}}, .55f, .55f, tc)); d.risco(tubo({{-3, 50}, {-3, 46.8f}}, .5f, .5f, tc));
  d.risco(mancha({{-6.4f, 52}, {-3, 53.2f}, {.4f, 52}, {-1, 49.4f}, {-3, 48.4f}, {-5, 49.4f}}, tc)); d.risco(oval({-4.4f, 51.8f}, .9f, .5f, tc), {1, 1, 1});
  return d;
}
