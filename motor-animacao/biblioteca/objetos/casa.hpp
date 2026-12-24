// Objetos das cenas internas e da rua.
#pragma once
#include "objetos.hpp"

struct MatsCena { int ladrilho, parede, paredeQuarto, azulejo, assoalho, geladeira, xadrez, nota, pizza, massa, calc, tecla, teclaC, tela, aluguel, banco, bilhete, calend[11], quadro, amarela, rosa, telha, cimento, contrato, lencol, papel, moeda, boleto, telas[4]; };
inline void retangulo(Malha& b, float x, float y, float z, float hx, float hy, float escUv) {   // face para -Z, uv.x em ±escUv/2
  float k = escUv * .5f / hx; b.quad({{x - hx, y - hy, z}, {0, 0, -1}, {-hx * k, -hy * k}}, {{x + hx, y - hy, z}, {0, 0, -1}, {hx * k, -hy * k}}, {{x + hx, y + hy, z}, {0, 0, -1}, {hx * k, hy * k}}, {{x - hx, y + hy, z}, {0, 0, -1}, {-hx * k, hy * k}});
}
inline void prisma(Malha& b, const std::vector<V2>& p, float z0, float z1) {   // polígono convexo extrudado
  V2 c{}; for (auto q : p) c = c + q * (1.f / p.size());
  for (size_t i = 0; i < p.size(); i++) { V2 a = p[i], q = p[(i + 1) % p.size()]; b.tri({{c.x, c.y, z0}, {0, 0, -1}, c}, {{a.x, a.y, z0}, {0, 0, -1}, a}, {{q.x, q.y, z0}, {0, 0, -1}, q}); V3 n = norm(V3{q.y - a.y, a.x - q.x, 0}); if (dot(V2{n.x, n.y}, a - c) < 0) n = -n; float l = len(q - a); b.quad({{a.x, a.y, z0}, n, {0, 0}}, {{q.x, q.y, z0}, n, {l, 0}}, {{q.x, q.y, z1}, n, {l, z1 - z0}}, {{a.x, a.y, z1}, n, {0, z1 - z0}}); }
}
inline void mesa(Malha& b, const Mats& M, float hx, float hz, float h) {
  b.novoObjeto(); b.mat = M.madeira; b.caixa({0, h - .025f, 0}, {hx, .028f, hz}, .012f, 2); b.novoObjeto(); b.mat = M.madeiraEsc; b.caixa({0, h - .10f, -hz + .05f}, {hx - .06f, .045f, .015f}, .005f, 1);
  for (int i = 0; i < 4; i++) { b.novoObjeto(); b.caixa({(i & 1 ? 1 : -1) * (hx - .06f), h / 2 - .03f, (i & 2 ? 1 : -1) * (hz - .06f)}, {.032f, h / 2 - .03f, .032f}, .008f, 1); }
}
inline void nota(Malha& b, const MatsCena& N, float torce, int sem) {   // cédula amassada, 28 x 13 cm
  b.novoObjeto(); b.mat = N.nota; const int K = 8; auto P = [&](int i, int j) { float u = i / (float)K * 2 - 1, v = j / 3.f * 2 - 1; return V3{u * .14f * (1 - .06f * torce), .012f + torce * (.030f * std::sin(u * 4.3f + sem) + .016f * ruido(u * 4 + sem, v * 3) + .02f * u * u), v * .065f + torce * .010f * std::sin(u * 5 + sem * 2)}; };
  for (int i = 0; i < K; i++) for (int j = 0; j < 3; j++) { V3 n = norm(cross(P(i, j + 1) - P(i, j), P(i + 1, j) - P(i, j))); if (n.y < 0) n = -n; auto V = [&](int a, int c) { return Vert{P(a, c), n, {a / (float)K * 2 - 1, c / 3.f * 2 - 1}}; }; b.quad(V(i, j), V(i + 1, j), V(i + 1, j + 1), V(i, j + 1)); }
}
inline void moeda(Malha& b, const MatsCena& N, float r = .05f, float e = .012f) { b.novoObjeto(); b.mat = N.moeda; b.torno({{0, 0}, {r * .96f, 0}, {r, e * .2f}, {r, e * .8f}, {r * .96f, e}, {r * .82f, e}, {r * .80f, e * .82f}, {0, e * .82f}}, 26); }
inline void pilha(Malha& b, const MatsCena& N, int n, float r, int sem, float e = .014f) { for (int i = 0; i < n; i++) { Lugar l(b, mover((hash(i, sem) - .5f) * r * .3f, i * e, (hash(i, sem, 2) - .5f) * r * .3f)); moeda(b, N, r, e * .95f); } }
inline void xicara(Malha& b, const Mats& M) { b.novoObjeto(); b.mat = M.branco; b.torno({{0, 0}, {.075f, .004f}, {.08f, .012f}, {.03f, .012f}, {.034f, .02f}, {.046f, .085f}, {.042f, .085f}, {.034f, .055f}}, 24); b.novoObjeto(); b.mat = M.terra; b.torno({{.041f, .072f}, {0, .072f}}, 20); b.novoObjeto(); b.mat = M.branco; b.tubo({{.040f, .07f, 0}, {.066f, .066f, 0}, {.066f, .04f, 0}, {.036f, .035f, 0}}, [](float) { return .006f; }, 6); }
inline void geladeira(Malha& b, const Mats& M, const MatsCena& N) {
  b.novoObjeto(); b.mat = N.geladeira; b.caixa({0, .60f, 0}, {.36f, .58f, .32f}, .07f, 4); b.novoObjeto(); b.caixa({0, 1.44f, 0}, {.36f, .24f, .32f}, .07f, 4);
  b.novoObjeto(); b.mat = M.metal; b.caixa({-.26f, 1.02f, -.35f}, {.016f, .10f, .02f}, .01f, 2); b.novoObjeto(); b.caixa({-.26f, 1.36f, -.35f}, {.016f, .07f, .02f}, .01f, 2);
  b.novoObjeto(); b.mat = N.bilhete; retangulo(b, .10f, .86f, -.324f, .13f, .16f, .6f); b.novoObjeto(); b.mat = M.coral; b.esfera({.10f, 1.0f, -.33f}, .018f, 6);
  { Lugar l(b, mover(.05f, 1.68f, 0)); vasoEspada(b, M, 9); }
}
inline void janela(Malha& b, const Mats& M, float hx, float hy) {   // moldura vazada, centro na origem
  b.mat = M.branco; b.novoObjeto(); for (int s = -1; s <= 1; s += 2) { b.caixa({s * hx, 0, 0}, {.04f, hy + .04f, .05f}, .01f, 1); b.caixa({0, s * hy, 0}, {hx + .04f, .04f, .05f}, .01f, 1); } b.caixa({0, 0, 0}, {.02f, hy, .03f}, .008f, 1); b.caixa({0, 0, 0}, {hx, .018f, .03f}, .008f, 1); b.novoObjeto(); b.mat = M.madeira; b.caixa({0, -hy - .05f, -.06f}, {hx + .10f, .022f, .10f}, .008f, 1);
}
inline void paredeComJanela(Malha& b, int mat, float x0, float x1, float y1, float z, float jx, float jy, float hx, float hy) {
  b.novoObjeto(); b.mat = mat; auto cx = [&](float a, float c, float d, float e) { b.caixa({(a + c) / 2, (d + e) / 2, z + .06f}, {(c - a) / 2, (e - d) / 2, .06f}, .002f, 1); };
  cx(x0, jx - hx, 0, y1); cx(jx + hx, x1, 0, y1); cx(jx - hx, jx + hx, 0, jy - hy); cx(jx - hx, jx + hx, jy + hy, y1);
}
inline void lustre(Malha& b, const Mats& M, float bal) { Lugar l(b, girarZ(bal)); b.novoObjeto(); b.mat = M.navy; b.tubo({{0, 0, 0}, {0, -.62f, 0}}, [](float) { return .007f; }, 6); b.novoObjeto(); b.mat = M.coral; b.torno({{.17f, -.80f}, {.165f, -.79f}, {.06f, -.64f}, {.02f, -.60f}}, 28); b.novoObjeto(); b.mat = M.luz; b.esfera({0, -.79f, 0}, .055f, 10); }
inline void quadroParede(Malha& b, const Mats& M, int img, float hx, float hy) { b.novoObjeto(); b.mat = M.madeira; b.caixa({0, 0, 0}, {hx + .035f, hy + .035f, .018f}, .01f, 1); b.novoObjeto(); b.mat = img; retangulo(b, 0, 0, -.0195f, hx, hy, .6f); }
// Cozinha alugada: aberta à esquerda para o sol entrar
inline void cozinha(Malha& b, const Mats& M, const MatsCena& N, float bal, bool comLustre = true) {
  b.novoObjeto(); b.mat = N.ladrilho; b.placa({-6, 0, -2}, {-6, 0, 5.4f}, {4, 0, 5.4f}, {4, 0, -2});
  paredeComJanela(b, N.parede, -6, 4, 6.2f, 5.2f, -1.0f, 1.80f, .48f, .50f); { Lugar l(b, mover(-1.0f, 1.80f, 5.18f)); janela(b, M, .48f, .50f); for (int s = -1; s <= 1; s += 2) { b.novoObjeto(); b.mat = M.coral; for (int k = 0; k < 6; k++) b.caixa({s * (.40f + k * .045f), .04f, -.09f - .018f * (k & 1)}, {.027f, .62f, .014f}, .012f, 2); } b.novoObjeto(); b.mat = M.madeiraEsc; b.tubo({{-.8f, .66f, -.10f}, {.8f, .66f, -.10f}}, [](float) { return .016f; }, 8); }
  b.novoObjeto(); b.mat = N.azulejo; b.quad({{-6, 0, 5.19f}, {0, 0, -1}, {-6, 0}}, {{4, 0, 5.19f}, {0, 0, -1}, {4, 0}}, {{4, 1.12f, 5.19f}, {0, 0, -1}, {4, 1.12f}}, {{-6, 1.12f, 5.19f}, {0, 0, -1}, {-6, 1.12f}}); b.novoObjeto(); b.mat = M.navy; b.caixa({-1, 1.13f, 5.18f}, {5, .022f, .02f}, .006f, 1);
  { Lugar l(b, mover(1.22f, 0, 4.72f) * girarY(6)); geladeira(b, M, N); }
  if (comLustre) { Lugar l(b, mover(.28f, 2.02f, 5.17f) * girarZ(-4)); quadroParede(b, M, N.quadro, .19f, .15f); }
  b.novoObjeto(); b.mat = M.madeira; b.caixa({.25f, 1.52f, 5.06f}, {.36f, .018f, .12f}, .006f, 1); for (int k = 0; k < 4; k++) { b.novoObjeto(); b.mat = k & 1 ? M.turq : M.ouro; b.torno({{0, 0}, {.055f, 0}, {.06f, .02f}, {.06f, .12f}, {.045f, .14f}, {.05f, .15f}, {.05f, .17f}, {0, .175f}}, 20, {.02f + k * .15f, 1.538f, 5.05f}); }
  if (comLustre) { Lugar l(b, mover(.0f, 3.15f, 3.5f)); lustre(b, M, bal); }
}
inline void cadeira(Malha& b, const Mats& M) { b.novoObjeto(); b.mat = M.madeira; b.caixa({0, .45f, 0}, {.21f, .02f, .21f}, .01f, 1); for (int i = 0; i < 4; i++) b.caixa({(i & 1 ? .17f : -.17f), .22f, (i & 2 ? .17f : -.17f)}, {.018f, .22f, .018f}, .006f, 1); for (int s = -1; s <= 1; s += 2) b.caixa({s * .18f, .70f, .19f}, {.018f, .26f, .018f}, .006f, 1); for (float y : {.62f, .76f, .90f}) b.caixa({0, y, .19f}, {.2f, .03f, .012f}, .006f, 1); }
inline void calculadora(Malha& b, const MatsCena& N) {   // em pé, 62 x 86 cm, base na origem
  b.novoObjeto(); b.mat = N.calc; b.caixa({0, .43f, 0}, {.31f, .43f, .05f}, .035f, 4); b.novoObjeto(); b.mat = N.tecla; b.caixa({0, .705f, -.045f}, {.265f, .105f, .015f}, .01f, 1); b.novoObjeto(); b.mat = N.tela; retangulo(b, 0, .705f, -.0615f, .25f, .092f, 1.f);
  for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) { b.novoObjeto(); b.mat = i == 3 ? N.teclaC : N.papel; b.caixa({-.205f + i * .137f, .10f + j * .127f, -.052f}, {.054f, .048f, .022f}, .016f, 3); }
}
inline void pizza(Malha& b, const Mats& M, const MatsCena& N, const std::function<float(int)>& sobe) {   // 10 fatias; raio 40 cm
  b.novoObjeto(); b.mat = M.madeira; b.torno({{0, -.03f}, {.49f, -.03f}, {.50f, -.02f}, {.50f, -.006f}, {.49f, 0}, {0, 0}}, 48);
  for (int f = 0; f < 10; f++) {
    float a0 = -PI / 2 + (f - 1.5f) * 2 * PI / 10, a1 = a0 + 2 * PI / 10, am = (a0 + a1) / 2, u = sobe(f), g = .012f; Lugar l(b, mover(std::cos(am) * (g + .16f * u), .30f * u, std::sin(am) * (g + .16f * u))); const int K = 8; const float R = .38f, H = .035f;
    b.novoObjeto(); for (int k = 0; k < K; k++) { float p = mixf(a0, a1, k / (float)K), q = mixf(a0, a1, (k + 1.f) / K); V3 P{R * std::cos(p), H, R * std::sin(p)}, Q{R * std::cos(q), H, R * std::sin(q)}; V3 n{0, 1, 0}; b.mat = N.pizza; b.tri({{0, H, 0}, n, {}}, {P, n, {P.x, P.z}}, {Q, n, {Q.x, Q.z}}); }
    b.mat = N.massa; for (float a : {a0, a1}) { V3 P{R * std::cos(a), 0, R * std::sin(a)}; V3 n{-std::sin(a), 0, std::cos(a)}; if (a == a0) n = -n; b.quad({{0, 0, 0}, n, {}}, {P, n, {}}, {P + V3{0, H, 0}, n, {}}, {{0, H, 0}, n, {}}); }
    std::vector<V3> c; for (int k = 0; k <= K; k++) { float p = mixf(a0, a1, k / (float)K); c.push_back({R * std::cos(p), H * .75f, R * std::sin(p)}); } b.novoObjeto(); b.tubo(c, [](float) { return .034f; }, 10); b.esfera(c.front(), .034f, 6); b.esfera(c.back(), .034f, 6);
  }
}
inline void cama(Malha& b, const Mats& M, const MatsCena& N) {   // comprimento em X, cabeceira em -X
  b.novoObjeto(); b.mat = M.madeira; b.caixa({0, .24f, 0}, {1.02f, .09f, .52f}, .02f, 2); for (int i = 0; i < 4; i++) { b.novoObjeto(); b.mat = M.madeiraEsc; b.caixa({(i & 1 ? .95f : -.95f), .08f, (i & 2 ? .45f : -.45f)}, {.04f, .08f, .04f}, .01f, 1); }
  b.novoObjeto(); b.mat = M.madeira; b.caixa({-1.05f, .55f, 0}, {.04f, .52f, .56f}, .035f, 3); b.novoObjeto(); b.mat = M.branco; b.caixa({0, .42f, 0}, {.99f, .12f, .50f}, .07f, 5);
  b.novoObjeto(); b.mat = N.lencol; b.caixa({.36f, .43f, 0}, {.65f, .125f, .515f}, .07f, 5); b.novoObjeto(); b.mat = M.tecido; b.caixa({-.72f, .59f, .03f}, {.22f, .07f, .36f}, .065f, 5);
}
inline void quarto(Malha& b, const Mats& M, const MatsCena& N) {
  b.novoObjeto(); b.mat = N.assoalho; b.quad({{-6, 0, -2}, {0, 1, 0}, {-6, -2}}, {{-6, 0, 5.4f}, {0, 1, 0}, {-6, 5.4f}}, {{4, 0, 5.4f}, {0, 1, 0}, {4, 5.4f}}, {{4, 0, -2}, {0, 1, 0}, {4, -2}});
  paredeComJanela(b, N.paredeQuarto, -6, 4, 6.2f, 5.2f, .30f, 1.72f, .62f, .55f); { Lugar l(b, mover(.30f, 1.72f, 5.18f)); janela(b, M, .62f, .55f); for (int s = -1; s <= 1; s += 2) { b.novoObjeto(); b.mat = M.tecido; for (int k = 0; k < 7; k++) b.caixa({s * (.60f + k * .05f), -.15f, -.10f - .02f * (k & 1)}, {.03f, .95f, .016f}, .014f, 2); } b.novoObjeto(); b.mat = M.ouro; b.tubo({{-1.05f, .82f, -.11f}, {1.05f, .82f, -.11f}}, [](float) { return .017f; }, 8); }
  b.novoObjeto(); b.mat = M.branco; b.caixa({-1, .06f, 5.18f}, {5, .06f, .02f}, .008f, 1);
  { Lugar l(b, mover(.05f, 0, 4.25f)); cama(b, M, N); }
  { Lugar l(b, mover(-1.36f, 0, 4.55f)); b.novoObjeto(); b.mat = M.turq; b.caixa({0, .26f, 0}, {.20f, .26f, .20f}, .02f, 2); b.novoObjeto(); b.mat = M.ouro; b.esfera({0, .34f, -.21f}, .02f, 6); Lugar k(b, mover(0, .52f, 0)); abajur(b, M); }
  { Lugar l(b, mover(1.36f, 0, 4.0f) * girarY(-14)); caixaMudanca(b, M, {.26f, .22f, .24f}, M.cozinha); } { Lugar l(b, mover(1.38f, .445f, 4.02f) * girarY(10)); caixaMudanca(b, M, {.20f, .14f, .18f}, -1); }
  b.novoObjeto(); b.mat = M.coral; b.torno({{.0f, .008f}, {.80f, .008f}, {.82f, .004f}, {.82f, 0}}, 48, {.05f, 0, 2.45f}); b.novoObjeto(); b.mat = M.creme; b.torno({{.0f, .012f}, {.62f, .012f}, {.63f, .008f}}, 48, {.05f, 0, 2.45f}); b.novoObjeto(); b.mat = M.tecido; b.caixa({-.66f, .075f, 2.50f}, {.24f, .065f, .22f}, .06f, 5);
}
inline void telhado(Malha& b, const MatsCena& N, float x0, float x1, float y, float z, float prof) { b.mat = N.telha; b.novoObjeto(); for (int j = 0; j < 12; j++) { float t = (j + .5f) / 12; b.caixa({(x0 + x1) / 2, y + prof * .5f * t - .045f, z + prof * t}, {(x1 - x0) / 2, prof * .025f, prof * .05f}, .005f, 1); } int n = (int)((x1 - x0) / .19f); for (int i = 0; i <= n; i++) for (int j = 0; j < 5; j++) { if (!(i % 6) && !j) b.novoObjeto(); float x = x0 + i * .19f, t0 = j / 5.f, t1 = t0 + .25f; b.tubo({{x, y + prof * .5f * t0 + .02f, z + prof * t0}, {x, y + prof * .5f * t1, z + prof * t1}}, [](float) { return .085f; }, 8); } }
inline void casinha(Malha& b, const Mats& M, const MatsCena& N, int parede, float larg, bool porta) {   // fachada em -Z
  b.novoObjeto(); b.mat = parede; b.caixa({larg / 2, 1.55f, 1.5f}, {larg / 2, 1.55f, 1.5f}, .01f, 1); b.novoObjeto(); b.mat = M.branco; b.caixa({larg / 2, .16f, -.01f}, {larg / 2 + .01f, .16f, .03f}, .008f, 1); b.caixa({larg / 2, 2.98f, -.03f}, {larg / 2 + .04f, .07f, .07f}, .02f, 2);
  telhado(b, N, .05f, larg - .02f, 3.08f, -.22f, 2.2f); float xp = larg * .28f, xj = larg * .72f;
  if (porta) { b.novoObjeto(); b.mat = M.branco; b.caixa({xp, 1.10f, -.01f}, {.52f, 1.12f, .04f}, .012f, 1); b.novoObjeto(); b.mat = M.turq; b.caixa({xp, 1.05f, -.045f}, {.43f, 1.04f, .02f}, .01f, 1); for (int k = 0; k < 6; k++) { b.novoObjeto(); b.caixa({xp + (k % 2 ? .20f : -.20f), .40f + (k / 2) * .62f, -.066f}, {.15f, .24f, .012f}, .01f, 1); } b.novoObjeto(); b.mat = M.ouro; b.esfera({xp + .36f, 1.02f, -.10f}, .032f, 8); }
  b.novoObjeto(); b.mat = M.branco; b.caixa({xj, 1.62f, -.01f}, {.50f, .58f, .04f}, .012f, 1); b.novoObjeto(); b.mat = M.vidro; b.caixa({xj, 1.62f, -.03f}, {.42f, .50f, .025f}, .004f, 1); b.novoObjeto(); b.mat = M.branco; b.caixa({xj, 1.62f, -.06f}, {.02f, .50f, .015f}, .004f, 1); b.caixa({xj, 1.62f, -.06f}, {.42f, .018f, .015f}, .004f, 1);
  for (int s = -1; s <= 1; s += 2) { Lugar l(b, mover(xj + s * .50f, 1.62f, -.05f) * girarY(s * 18) * mover(s * .20f, 0, 0)); b.novoObjeto(); b.mat = M.turq; b.caixa({0, 0, 0}, {.20f, .54f, .016f}, .008f, 1); for (int k = 0; k < 9; k++) b.caixa({0, -.44f + k * .11f, -.018f}, {.165f, .022f, .010f}, .005f, 1); }
  b.novoObjeto(); b.mat = M.coral; b.caixa({xj, .98f, -.16f}, {.44f, .08f, .11f}, .02f, 2); for (int k = 0; k < 4; k++) { Lugar l(b, mover(xj - .32f + k * .21f, 1.08f, -.16f)); arbusto(b, M, .15f, k + 4, 60); }
}
inline void rua(Malha& b, const Mats& M, const MatsCena& N) {
  b.novoObjeto(); b.mat = N.cimento; b.placa({-14, 0, 2.2f}, {-14, 0, 5.3f}, {14, 0, 5.3f}, {14, 0, 2.2f}); b.novoObjeto(); b.mat = M.meioFio; b.caixa({0, -.05f, 2.15f}, {14, .062f, .07f}, .015f, 2); b.novoObjeto(); b.mat = M.asfalto; b.placa({-14, -.13f, -4}, {-14, -.13f, 2.2f}, {14, -.13f, 2.2f}, {14, -.13f, -4});
  { Lugar l(b, mover(-1.75f, 0, 5.3f)); casinha(b, M, N, N.amarela, 3.4f, true); } { Lugar l(b, mover(1.68f, 0, 5.3f)); casinha(b, M, N, N.rosa, 3.4f, true); } { Lugar l(b, mover(-5.2f, 0, 5.3f)); casinha(b, M, N, M.azul, 3.4f, true); }
  { Lugar l(b, mover(1.42f, 0, 4.9f) * M34{{1.1f, 0, 0}, {0, 1.1f, 0}, {0, 0, 1.1f}, {}}); vasoEspada(b, M, 4); } { Lugar l(b, mover(-1.55f, 0, 9.5f)); coqueiro(b, M, 6.4f, .7f, 21, 22); } { Lugar l(b, mover(3.4f, 0, 11)); coqueiro(b, M, 7.2f, -.6f, 24, 20); }
}
inline void placaAluguel(Malha& b, const Mats& M, const MatsCena& N, float h, float ang) {
  b.novoObjeto(); b.mat = M.metal; b.caixa({0, .04f, 0}, {.24f, .04f, .18f}, .02f, 2); std::vector<V3> m; for (int i = 0; i <= 90; i++) { float t = i / 90.f; m.push_back({.085f * std::cos(t * 62), .08f + t * (h - .42f), .085f * std::sin(t * 62)}); } b.novoObjeto(); b.mat = M.metal; b.tubo(m, [](float) { return .014f; }, 6);
  Lugar l(b, mover(0, h, 0) * girarZ(ang)); b.novoObjeto(); b.mat = M.branco; b.caixa({0, 0, 0}, {.62f, .27f, .035f}, .03f, 3); b.novoObjeto(); b.mat = N.aluguel; retangulo(b, 0, 0, -.0365f, .57f, .225f, 1.f);
}
inline void seta(Malha& b, const Mats& M, float h) { b.novoObjeto(); b.mat = M.coral; b.caixa({0, h / 2 - .1f, 0}, {.09f, max(.02f, h / 2 - .1f), .05f}, .02f, 2); b.novoObjeto(); prisma(b, {{-.25f, h - .22f}, {.25f, h - .22f}, {0, h + .12f}}, -.05f, .05f); }
inline void balaoCasa(Malha& b, const Mats& M, float cheio) {   // centro na base; vazio = murcho, não menor
  float m = 1 - cheio; Lugar l(b, M34{{1 + .22f * m, 0, 0}, {.08f * m, .20f + .80f * cheio, 0}, {0, 0, .45f + .55f * cheio}, {}});
  b.novoObjeto(); b.mat = M.turq; b.caixa({0, .30f, 0}, {.32f, .29f, .24f}, .13f, 6);
  { Lugar r(b, mover(.10f * m, .56f, 0) * girarZ(-26 * m)); b.novoObjeto(); b.mat = M.pinturaCoral; std::vector<V2> tri{{-.33f, 0}, {.33f, 0}, {0, .27f}}; prisma(b, tri, -.20f, .20f);
    for (int s = -1; s <= 1; s += 2) { Lugar q(b, mover(s * .215f, .175f, 0) * girarZ(s * -(41 - 22 * m * (s > 0)))); b.novoObjeto(); b.caixa({0, 0, 0}, {.315f, .075f, .30f}, .073f, 6); } }
  b.novoObjeto(); b.mat = M.pinturaBranca; b.caixa({-.12f, .24f, -.225f}, {.075f, .14f, .03f}, .03f, 3); b.novoObjeto(); b.mat = M.ouro; b.caixa({.14f, .32f, -.225f}, {.08f, .08f, .03f}, .03f, 3); b.novoObjeto(); b.mat = M.turq; b.torno({{.05f, -.06f}, {.015f, 0}, {.03f, .04f}}, 12);
}
inline void fachadaBanco(Malha& b, const Mats& M, const MatsCena& N) {
  b.novoObjeto(); b.mat = N.cimento; b.placa({-14, 0, -4}, {-14, 0, 5.6f}, {14, 0, 5.6f}, {14, 0, -4}); b.novoObjeto(); b.mat = N.ladrilho; b.placa({-3, .004f, 4.3f}, {-3, .004f, 9}, {3, .004f, 9}, {3, .004f, 4.3f});
  for (int s = -1; s <= 1; s += 2) { b.novoObjeto(); b.mat = M.reboco; b.caixa({s * 3.35f, 2.6f, 5.0f}, {2.0f, 2.6f, .35f}, .03f, 1); b.novoObjeto(); b.mat = M.vidro; b.caixa({s * 2.35f, 1.35f, 4.66f}, {.72f, 1.15f, .03f}, .01f, 1); b.novoObjeto(); b.mat = M.creme; b.torno({{.26f, 0}, {.26f, .10f}, {.19f, .16f}, {.175f, 2.55f}, {.24f, 2.62f}, {.26f, 2.72f}}, 28, {s * 1.52f, 0, 4.35f}); { Lugar l(b, mover(s * 1.05f, 0, 2.95f)); vasoEspada(b, M, s + 5); } }
  b.novoObjeto(); b.mat = M.navy; b.caixa({0, 3.15f, 4.55f}, {5.4f, .42f, .55f}, .03f, 2); b.novoObjeto(); b.mat = M.creme; b.caixa({0, 2.70f, 4.45f}, {5.45f, .05f, .62f}, .02f, 2); b.novoObjeto(); b.mat = N.banco; retangulo(b, .46f, 3.15f, 3.995f, .92f, .36f, 1.f); b.novoObjeto(); b.mat = M.reboco; b.caixa({0, 5.2f, 5}, {5.4f, 1.7f, .35f}, .03f, 1); for (int k = -2; k <= 2; k++) { b.novoObjeto(); b.mat = M.vidro; b.caixa({k * 1.1f, 4.7f, 4.66f}, {.36f, .6f, .03f}, .01f, 1); }
  b.novoObjeto(); b.mat = N.parede; b.caixa({0, 1.4f, 8.6f}, {3, 1.6f, .1f}, .01f, 1);
}
inline void portaGiratoria(Malha& b, const Mats& M, float ang) {   // centro na origem, raio 1.05
  b.novoObjeto(); b.mat = M.creme; b.torno({{1.10f, 0}, {1.12f, .01f}, {1.12f, .03f}, {0, .032f}}, 56); b.novoObjeto(); b.mat = M.reboco; b.torno({{0, 2.29f}, {1.05f, 2.29f}, {1.05f, 2.31f}}, 56); b.novoObjeto(); b.mat = M.navy; b.torno({{1.06f, 2.30f}, {1.13f, 2.30f}, {1.13f, 2.52f}, {0, 2.54f}}, 56); b.novoObjeto(); b.mat = M.metal; b.tubo({{0, 0, 0}, {0, 2.32f, 0}}, [](float) { return .035f; }, 12);
  for (int s = -1; s <= 1; s += 2) for (int k = 0; k < 4; k++) { float a = (s < 0 ? PI : 0) + (k - 1.5f) * .30f; b.novoObjeto(); b.mat = M.metal; b.tubo({{1.09f * std::cos(a), 0, 1.09f * std::sin(a)}, {1.09f * std::cos(a), 2.32f, 1.09f * std::sin(a)}}, [](float) { return .022f; }, 8); }
  for (int k = 0; k < 4; k++) { Lugar l(b, girarY(ang + 90 * k)); b.novoObjeto(); b.mat = M.metal; b.caixa({1.00f, 1.17f, 0}, {.022f, 1.12f, .018f}, .006f, 1); for (float y : {.07f, 2.26f}) b.caixa({.52f, y, 0}, {.50f, .03f, .018f}, .006f, 1); b.novoObjeto(); b.mat = M.coral; b.caixa({.60f, 1.05f, 0}, {.36f, .022f, .025f}, .01f, 2); }
}
inline void terraco(Malha& b, const Mats& M, const MatsCena& N, float y) {   // parapeito da cobertura em z=0, piso para trás (-Z)
  b.novoObjeto(); b.mat = N.ladrilho; b.placa({-5, y, -5}, {-5, y, 0}, {5, y, 0}, {5, y, -5}); b.novoObjeto(); b.mat = M.reboco; b.caixa({0, y - 2, .06f}, {5, 2.0f, .06f}, .01f, 1); b.novoObjeto(); b.mat = M.creme; b.caixa({0, y + .08f, .04f}, {5, .08f, .12f}, .02f, 2); b.novoObjeto(); b.mat = M.metal; b.tubo({{-5, y + .98f, 0}, {5, y + .98f, 0}}, [](float) { return .035f; }, 12); for (int k = -6; k <= 6; k++) { b.novoObjeto(); b.caixa({k * .42f, y + .55f, 0}, {.014f, .42f, .014f}, .004f, 1); }
}
