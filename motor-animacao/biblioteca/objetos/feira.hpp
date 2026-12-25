// Feira de rua: banca com toldo, frutas, cesto na corda, tapume de obra e a manga na mão.
#pragma once
#include "casa.hpp"
#include "../../src/traco/traco.hpp"

struct MatsFeira { int manga, limao, tapume, nome, obra, palhaCesto; };
inline void manga(Malha& b, const MatsFeira& F, float r = .065f) { b.novoObjeto(); b.mat = F.manga; b.esfera({0, r * 1.15f, 0}, r, 10, 1.22f); }
inline void caixoteFrutas(Malha& b, const Mats& M, int fruta, float hx, float hz, int nx, int nz, float r, int sem, float longa = 1) {   // caixote ripado, cheio; base na origem
  b.novoObjeto(); b.mat = M.madeira; b.caixa({0, .075f, 0}, {hx, .075f, hz}, .008f, 1); b.novoObjeto(); b.mat = M.madeiraEsc; b.caixa({0, .075f, -hz - .004f}, {hx * .98f, .010f, .004f}, .002f, 1);
  b.mat = fruta; for (int c = 0; c < 2; c++) for (int i = 0; i < nx - c; i++) for (int k = 0; k < nz - c; k++) { b.novoObjeto(); Lugar l(b, mover((i - (nx - 1 - c) * .5f) * hx * 1.86f / nx + .012f * (hash(i, k, sem) - .5f), .15f + r * .55f + c * r * 1.25f, (k - (nz - 1 - c) * .5f) * hz * 1.86f / nz) * girarZ(longa > 1 ? 25 + 55 * hash(i, k, sem + 9) : 0)); b.esfera({}, r * (.94f + .12f * hash(i, k, sem + 3)), 9, longa); }
}
// Banca de feira: 1,70 m de largura, balcão a 0,86 m, toldo listrado a 2,30 m. Frente para -Z, centro na origem.
inline void bancaFeira(Malha& b, const Mats& M, const MatsFeira& F) {
  b.novoObjeto(); b.mat = M.turq; b.caixa({0, .42f, .05f}, {.82f, .42f, .30f}, .02f, 2); b.novoObjeto(); b.mat = M.madeira; b.caixa({0, .86f, .02f}, {.90f, .03f, .38f}, .012f, 2);
  b.novoObjeto(); b.mat = M.branco; b.caixa({0, .46f, -.262f}, {.70f, .21f, .012f}, .01f, 1); b.novoObjeto(); b.mat = F.nome; retangulo(b, 0, .46f, -.2755f, .67f, .185f, 1);
  const int fr[3] = {F.manga, F.limao, M.coral}; for (int k = 0; k < 3; k++) { Lugar l(b, mover((k - 1) * .575f, .905f, -.09f) * girarX(-14)); caixoteFrutas(b, M, fr[k], .265f, .17f, k ? 5 : 4, 3, k ? .052f : .056f, k * 7, k ? 1 : 1.38f); }
  for (int i = 0; i < 4; i++) { b.novoObjeto(); b.mat = M.madeiraEsc; float s = i & 1 ? 1.f : -1.f, z = i & 2 ? .34f : -.34f, h = i & 2 ? 1.21f : 1.08f; b.caixa({s * .86f, h, z}, {.026f, h, .026f}, .008f, 1); }
  // toldo: cai para a frente, com bico em cada listra
  auto P = [](float u, float t) { return V3{(u - .5f) * 2.06f, 2.50f - .30f * t - .05f * std::sin(PI * t), mixf(.44f, -.62f, t)}; }; b.novoObjeto(); b.mat = M.sol; const int K = 8, J = 6;
  for (int k = 0; k < K; k++) for (int j = 0; j < J; j++) { float a = k / (float)K, c = (k + 1.f) / K, t0 = j / (float)J, t1 = (j + 1.f) / J; V3 n = norm(cross(P(a, t1) - P(a, t0), P(c, t0) - P(a, t0))); if (n.y < 0) n = -n; float e = .02f / K; b.quad({P(a, t0), n, {a + e, 0}}, {P(c, t0), n, {c - e, 0}}, {P(c, t1), n, {c - e, 0}}, {P(a, t1), n, {a + e, 0}}); }
  b.novoObjeto(); for (int k = 0; k < K; k++) { V3 p = P(k / (float)K, 1), q = P((k + 1.f) / K, 1), n{0, 0, -1}; float um = (k + .5f) / K; V3 m = (p + q) * .5f + V3{0, -.12f, 0}; const int R = 8; V3 ant = p; for (int i = 1; i <= R; i++) { float g = PI * i / R; V3 at = m + V3{-(q.x - p.x) * .5f * std::cos(g), -.075f * std::sin(g), 0}; if (i == 1) ant = m - V3{(q.x - p.x) * .5f, 0, 0}; b.tri({m, n, {um, 0}}, {ant, n, {um, 0}}, {at, n, {um, 0}}); ant = at; } b.quad({p, n, {um, 0}}, {q, n, {um, 0}}, {m + V3{(q.x - p.x) * .5f, 0, 0}, n, {um, 0}}, {m - V3{(q.x - p.x) * .5f, 0, 0}, n, {um, 0}}); }
}
// Cesto pendurado; base na origem, corda até `alto` metros acima dela
inline void cestoNaCorda(Malha& b, const Mats& M, const MatsFeira& F, float alto, bool cheio) {
  b.novoObjeto(); b.mat = F.palhaCesto; b.torno({{0, 0}, {.15f, 0}, {.17f, .02f}, {.215f, .20f}, {.225f, .20f}, {.225f, .235f}, {.20f, .235f}, {.155f, .05f}, {0, .05f}}, 28); b.novoObjeto(); b.mat = M.madeiraEsc; b.torno({{.186f, .07f}, {.196f, .085f}, {.196f, .105f}}, 28); b.torno({{.203f, .13f}, {.212f, .145f}, {.212f, .165f}}, 28);
  std::vector<V3> c; for (int i = 0; i <= 12; i++) { float a = PI * i / 12; c.push_back({-.205f * std::cos(a), .22f + .27f * std::sin(a), 0}); } b.novoObjeto(); b.mat = F.palhaCesto; b.tubo(c, [](float) { return .016f; }, 8);
  b.novoObjeto(); b.mat = M.creme; b.tubo({{0, .48f, 0}, {0, (alto + .48f) / 2, 0}, {0, alto, 0}}, [](float) { return .013f; }, 6);
  if (cheio) for (int i = 0; i < 6; i++) { float a = i * 1.05f; Lugar l(b, mover(i < 5 ? .10f * std::cos(a * 1.2f) : 0, i < 5 ? .19f : .27f, i < 5 ? .10f * std::sin(a * 1.2f) : 0)); manga(b, F, .068f); }
}
inline void tapume(Malha& b, const MatsFeira& F, const Mats& M, float x0, float x1, float h) {   // folhas onduladas de obra, frente para -Z
  int n = (int)std::lround((x1 - x0) / .6f); float w = (x1 - x0) / n; for (int i = 0; i < n; i++) { b.novoObjeto(); b.mat = F.tapume; float t = h + .05f * (hash(i, 5) - .5f); for (int k = 0; k < 4; k++) b.caixa({x0 + i * w + (k + .5f) * w / 4, t / 2, k & 1 ? .012f : -.012f}, {w / 8 - .003f, t / 2, .02f}, .012f, 2); }
  b.novoObjeto(); b.mat = M.madeira; b.caixa({(x0 + x1) / 2, h * .93f, -.045f}, {(x1 - x0) / 2, .05f, .015f}, .006f, 1);
}
// Manga desenhada, na mão do personagem
inline void mangaNaMao(Desenho& d, V2 c, float g = 12, float k = 1) {
  T2 t = giro(g, c); Peca& p = d.add(mancha({c + V2{0, 11} * k, c + V2{-7.5f, 8.5f} * k, c + V2{-9.5f, 0} * k, c + V2{-5, -8} * k, c + V2{2.5f, -9.5f} * k, c + V2{8.5f, -3.5f} * k, c + V2{8, 6} * k}, t), hex(0xf39a2b)); p.volume = 3 * k; Forma f = p.f;
  Peca& r = d.risco(oval(c + V2{-6.5f, 3} * k, 5.5f * k, 8 * k, t, 20), hex(0xe2502f)); r.alfa = .55f; r.recorte = {f}; d.risco(oval(c + V2{-3.4f, 5.6f} * k, 1.5f * k, 2.4f * k, t, -25), {1, 1, 1}); d.risco(f, {}).alfa = 0;
  d.risco(tubo({c + V2{0, 10} * k, c + V2{1, 14} * k}, 1.1f * k, .9f * k, t), hex(0x5a3a1e)); Peca& l = d.add(mancha({c + V2{1, 13} * k, c + V2{6, 17.5f} * k, c + V2{14, 16.5f} * k, c + V2{8, 12} * k}, t), hex(0x4f9a3f), 2.6f); l.volume = 1;
}
