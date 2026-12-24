// Objetos 3D reutilizáveis. Cada função monta o objeto na origem local de `b.m`.
#pragma once
#include "../../src/nucleo/render.hpp"

struct Mats {  // paleta fechada: tudo sai daqui
  int papelao, fita, madeira, madeiraEsc, branco, creme, turq, coral, ouro, navy, folha, folhaEsc, folhaPalma, tronco, vidro, metal, preto, reboco, rebocoEsc, azul, guarda, sol, sol2, coco, terra, borracha, tecido, vela, areia, mar, calcada, asfalto, grama, meioFio, serra, luz, pinturaCoral, pinturaBranca, placa, etiqueta, cozinha, cocoTxt, tapete;
};
struct Lugar { Malha& b; M34 g; Lugar(Malha& b, M34 t) : b(b), g(b.m) { b.m = b.m * t; } ~Lugar() { b.m = g; } };

inline void caixaMudanca(Malha& b, const Mats& M, V3 h, int etiqueta) {
  b.novoObjeto(); b.mat = M.papelao; b.caixa({0, h.y, 0}, h, .012f, 2);
  int o = b.obj; b.mat = M.fita; b.caixa({0, h.y, 0}, {.035f, h.y + .002f, h.z + .002f}, .004f, 1); b.obj = o;
  if (etiqueta >= 0) {   // etiqueta com uv normalizado: a palavra sempre cabe
    b.novoObjeto(); b.mat = etiqueta; float w = min(h.x * .66f, .3f), x = -h.x * .10f, y = h.y * .92f, z = -h.z - .004f, a = w * .34f; V3 n{0, 0, -1};
    b.quad({{x - w, y - a, z}, n, {-.3f, -.102f}}, {{x + w, y - a, z}, n, {.3f, -.102f}}, {{x + w, y + a, z}, n, {.3f, .102f}}, {{x - w, y + a, z}, n, {-.3f, .102f}});
  }
}
inline void abajur(Malha& b, const Mats& M) {
  b.novoObjeto(); b.mat = M.turq; b.torno({{0, 0}, {.085f, 0}, {.09f, .015f}, {.05f, .04f}, {.075f, .10f}, {.07f, .16f}, {.022f, .21f}, {.018f, .27f}}, 24);
  b.novoObjeto(); b.mat = M.creme; b.torno({{.165f, .25f}, {.168f, .255f}, {.095f, .45f}, {.092f, .45f}}, 28); b.novoObjeto(); b.mat = M.coral; b.torno({{.170f, .250f}, {.171f, .268f}, {.163f, .275f}}, 28);
}
inline void vasoEspada(Malha& b, const Mats& M, int sem) {
  b.novoObjeto(); b.mat = M.coral; b.torno({{0, 0}, {.11f, 0}, {.15f, .22f}, {.165f, .22f}, {.165f, .27f}, {.14f, .27f}, {.135f, .235f}, {0, .235f}}, 28, {}, false);
  b.novoObjeto(); b.mat = M.terra; b.torno({{.137f, .236f}, {0, .245f}}, 20); b.mat = M.folha;
  for (int i = 0; i < 15; i++) {
    b.novoObjeto(); float a = i * 2.4f, r = .02f + .07f * hash(i, sem), h = .38f + .36f * hash(i, sem, 1), in = .10f + .16f * hash(i, sem, 2), g = a + 1.2f; V3 l{std::cos(g), 0, std::sin(g)}, o{r * std::cos(a), .24f, r * std::sin(a)};
    Vert e0, d0, m0; for (int k = 0; k <= 7; k++) { float t = k / 7.f, w = .030f * (.75f + t * 1.1f) * std::pow(1 - t, .45f) + .001f; V3 c = o + V3{std::cos(a) * in * t * t, h * t, std::sin(a) * in * t * t}; V3 n = norm(cross(l, V3{std::cos(a) * in * t, h, std::sin(a) * in * t}));
      Vert e{c - l * w + n * .008f, norm(n - l * .5f), {0, t * 4 + i}}, d{c + l * w + n * .008f, norm(n + l * .5f), {1, t * 4 + i}}, m{c, n, {.5f, t * 4 + i}}; if (k) { b.quad(e0, m0, m, e); b.quad(m0, d0, d, m); } e0 = e; d0 = d; m0 = m; }
  }
}
inline void coqueiro(Malha& b, const Mats& M, float alt, float incl, int sem, int nf = 22) {
  b.novoObjeto(); b.mat = M.tronco; std::vector<V3> c; for (int i = 0; i <= 18; i++) { float t = i / 18.f; c.push_back({incl * t * t + .12f * std::sin(t * 5 + sem), alt * t, .15f * std::sin(t * 3 + sem * 2)}); }
  b.tubo(c, [](float t) { return .19f * std::pow(1 - t, 3.f) + .135f - .045f * t; }, 12); V3 top = c.back();
  b.mat = M.coco; for (int i = 0; i < 8; i++) { b.novoObjeto(); float a = i * .85f; b.esfera(top + V3{.24f * std::cos(a), -.22f - .10f * (i % 3), .24f * std::sin(a)}, .125f, 8, 1.2f); }
  b.mat = M.folhaPalma; b.novoObjeto();
  for (int f = 0; f < nf; f++) {
    if (f % 4 == 0) b.novoObjeto();
    float az = f * 2.39996f + hash(sem, f) * .5f, el = mixf(1.15f, -.45f, (f + .5f) / nf) + (hash(sem, f, 1) - .5f) * .25f, L = (2.1f + .9f * hash(sem, f, 2)) * mixf(1, 1.08f, alt / 8), q = 1.25f + .5f * hash(sem, f, 3);
    V3 h{std::cos(az), 0, std::sin(az)}, lado{-h.z, 0, h.x}, p = top; const int N = 30; std::vector<V3> r{p};
    for (int k = 0; k < N; k++) { float t = (k + .5f) / N, a = el - q * t * t * 1.35f; p += (h * std::cos(a) + V3{0, 1, 0} * std::sin(a)) * (L / N); r.push_back(p); }
    for (int k = 1; k < N; k++) {
      float t = (float)k / N; V3 tg = norm(r[k + 1] - r[k - 1]), up = norm(cross(lado, tg)); if (up.y < 0) up = -up;
      V3 a = r[k], bb = r[k + 1 < N ? k + 1 : k]; float w = .014f * (1 - t * .7f); b.quad({a - lado * w, up, {.5f, 0}}, {a + lado * w, up, {.5f, 0}}, {bb + lado * w, up, {.5f, 0}}, {bb - lado * w, up, {.5f, 0}});
      float c0 = .62f * std::pow(std::sin(PI * mixf(.10f, .96f, t)), .7f) * (.85f + .3f * hash(sem, f * 64 + k, 4));
      for (int s = -1; s <= 1; s += 2) {
        V3 dl = norm(lado * (float)s + tg * (.55f + .5f * t) + up * (.12f - .25f * hash(sem, f * 64 + k, 5)) + V3{0, -.42f - .3f * t, 0}); V3 larg = norm(cross(dl, up)) * .026f, me = a + dl * (c0 * .5f), pt = a + dl * c0 + V3{0, -.14f * c0, 0}, n = norm(cross(larg, dl)); if (n.y < 0) n = -n; float vv = f + k * .11f;
        b.quad({a - larg * .5f, n, {.2f, vv}}, {a + larg * .5f, n, {.8f, vv}}, {me + larg, n, {1, vv}}, {me - larg, n, {0, vv}}); b.tri({me - larg, n, {0, vv}}, {me + larg, n, {1, vv}}, {pt, n, {.5f, vv}});
      }
    }
  }
}
inline void roda(Malha& b, const Mats& M, float r, float l) {   // eixo em X
  M34 g = b.m; b.m = b.m * girarZ(90); b.novoObjeto(); b.mat = M.borracha; b.torno({{r * .62f, -l}, {r * .92f, -l}, {r, -l * .6f}, {r, l * .6f}, {r * .92f, l}, {r * .62f, l}}, 28);
  b.novoObjeto(); b.mat = M.metal; b.torno({{0, l * 1.12f}, {r * .20f, l * 1.10f}, {r * .28f, l * .8f}, {r * .55f, l * .7f}, {r * .64f, l * 1.02f}}, 24); b.torno({{r * .64f, -l * 1.02f}, {0, -l * 1.05f}}, 24); b.m = g;
}
inline void kombi(Malha& b, const Mats& M) {   // frente para -Z
  b.novoObjeto(); b.mat = M.pinturaCoral; b.caixa({0, .78f, 0}, {.86f, .46f, 2.05f}, .22f, 6);
  b.novoObjeto(); b.mat = M.pinturaBranca; b.caixa({0, 1.45f, .04f}, {.80f, .50f, 1.93f}, .30f, 7); b.novoObjeto(); b.caixa({0, 1.10f, 0}, {.872f, .035f, 2.06f}, .03f, 3);
  b.mat = M.vidro; for (int s = -1; s <= 1; s += 2) { b.novoObjeto(); b.caixa({s * .355f, 1.52f, -1.72f}, {.315f, .225f, .19f}, .08f, 4); for (int k = 0; k < 4; k++) { b.novoObjeto(); b.caixa({s * .69f, 1.52f, -1.22f + k * .86f}, {.125f, .205f, .34f}, .07f, 3); } }
  // V da frente, faróis, para-choque, placa
  b.mat = M.pinturaBranca; for (int s = -1; s <= 1; s += 2) { b.novoObjeto(); b.tubo({{s * .80f, 1.10f, -1.98f}, {s * .45f, .92f, -2.055f}, {0, .62f, -2.06f}}, [](float) { return .028f; }, 8); }
  for (int s = -1; s <= 1; s += 2) { Lugar l(b, mover(s * .56f, .80f, -2.05f) * girarX(-90)); b.novoObjeto(); b.mat = M.metal; b.torno({{.135f, -.03f}, {.14f, .03f}, {.115f, .045f}}, 24); b.novoObjeto(); b.mat = M.luz; b.torno({{.118f, .035f}, {.08f, .065f}, {0, .08f}}, 24); }
  for (int s = -1; s <= 1; s += 2) { b.novoObjeto(); b.mat = M.ouro; b.esfera({s * .62f, 1.02f, -2.02f}, .045f, 8); }
  b.novoObjeto(); b.mat = M.metal; b.caixa({0, .42f, -2.10f}, {.88f, .075f, .06f}, .05f, 4); b.novoObjeto(); b.caixa({0, .42f, 2.10f}, {.88f, .075f, .06f}, .05f, 4);
  { Lugar l(b, mover(0, .92f, -2.06f) * girarX(-90)); b.novoObjeto(); b.mat = M.metal; b.torno({{.13f, 0}, {.135f, .02f}, {.115f, .03f}, {.112f, .012f}, {0, .012f}}, 28); }
  for (int s = -1; s <= 1; s += 2) for (float z : {-1.32f, 1.28f}) { Lugar l(b, mover(s * .74f, .33f, z)); roda(b, M, .33f, .10f); }
  for (int s = -1; s <= 1; s += 2) { b.novoObjeto(); b.mat = M.metal; b.tubo({{s * .80f, 1.18f, -1.78f}, {s * .96f, 1.26f, -1.86f}}, [](float) { return .014f; }, 6); b.caixa({s * 1.02f, 1.33f, -1.87f}, {.075f, .11f, .02f}, .02f, 2); }
  // bagageiro e mudança
  b.novoObjeto(); b.mat = M.madeira; for (int k = 0; k < 7; k++) b.caixa({0, 2.03f, -1.35f + k * .45f}, {.72f, .02f, .05f}, .006f, 1); for (int s = -1; s <= 1; s += 2) b.caixa({s * .72f, 2.08f, 0}, {.02f, .05f, 1.5f}, .008f, 1);
  { Lugar l(b, mover(.05f, 2.05f, -.35f) * girarY(4)); b.novoObjeto(); b.mat = M.tecido; b.caixa({0, .12f, 0}, {.68f, .11f, .95f}, .07f, 4); for (int k = -2; k <= 2; k++) { b.novoObjeto(); b.mat = M.navy; b.caixa({k * .26f, .12f, 0}, {.03f, .114f, .954f}, .06f, 3); } }
  { Lugar l(b, mover(-.25f, 2.27f, -.75f) * girarY(-9)); caixaMudanca(b, M, {.27f, .20f, .24f}, -1); } { Lugar l(b, mover(.34f, 2.27f, -.55f) * girarY(14)); caixaMudanca(b, M, {.22f, .16f, .22f}, -1); }
  { Lugar l(b, mover(-.20f, 2.67f, -.70f)); vasoEspada(b, M, 5); }
  { Lugar l(b, mover(.35f, 2.27f, .35f)); b.novoObjeto(); b.mat = M.madeira; b.caixa({0, .45f, 0}, {.21f, .02f, .21f}, .01f, 1); for (int i = 0; i < 4; i++) b.caixa({(i & 1 ? .17f : -.17f), .66f, (i & 2 ? .17f : -.17f)}, {.018f, .22f, .018f}, .006f, 1); b.caixa({0, .20f, .19f}, {.2f, .03f, .012f}, .006f, 1); b.caixa({0, .06f, .19f}, {.2f, .03f, .012f}, .006f, 1); for (int s = -1; s <= 1; s += 2) b.caixa({s * .18f, .22f, .19f}, {.018f, .23f, .018f}, .006f, 1); }
}
inline void carrinhoCoco(Malha& b, const Mats& M) {
  b.novoObjeto(); b.mat = M.madeira; b.caixa({0, .72f, 0}, {.62f, .28f, .36f}, .02f, 2); b.novoObjeto(); b.mat = M.turq; b.caixa({0, 1.02f, 0}, {.68f, .035f, .42f}, .02f, 2); b.novoObjeto(); b.caixa({0, .46f, 0}, {.66f, .03f, .40f}, .015f, 2);
  b.novoObjeto(); b.mat = M.cocoTxt; b.quad({{-.50f, .54f, -.366f}, {0, 0, -1}, {-.5f, -.19f}}, {{.50f, .54f, -.366f}, {0, 0, -1}, {.5f, -.19f}}, {{.50f, .92f, -.366f}, {0, 0, -1}, {.5f, .19f}}, {{-.50f, .92f, -.366f}, {0, 0, -1}, {-.5f, .19f}});
  for (int s = -1; s <= 1; s += 2) { Lugar l(b, mover(s * .70f, .32f, .05f)); roda(b, M, .32f, .035f); }
  b.mat = M.coco; for (int c = 0, n = 0; c < 3; c++) for (int i = 0; i < 5 - c; i++) for (int k = 0; k < 3 - c; k++, n++) { b.novoObjeto(); b.esfera({(i - (4 - c) * .5f) * .235f + .02f * hash(n), 1.16f + c * .17f, (k - (2 - c) * .5f) * .22f}, .118f, 10, 1.12f); }
  b.novoObjeto(); b.mat = M.metal; b.tubo({{.0f, 1.0f, .30f}, {.02f, 2.45f, .30f}}, [](float) { return .022f; }, 8);
  { Lugar l(b, mover(.02f, 2.12f, .30f) * girarZ(-5)); b.novoObjeto(); b.mat = M.sol; std::vector<V2> p; for (int i = 0; i <= 10; i++) { float t = i / 10.f; p.push_back({1.12f * std::cos(t * PI / 2), .46f * std::sin(t * PI / 2)}); } b.torno(p, 64); b.novoObjeto(); b.mat = M.sol; b.torno({{1.10f, -.12f}, {1.125f, .0f}}, 64); b.novoObjeto(); b.mat = M.ouro; b.esfera({0, .49f, 0}, .04f, 8); }
}
inline void banco(Malha& b, const Mats& M) {
  for (int s = -1; s <= 1; s += 2) { b.novoObjeto(); b.mat = M.creme; b.caixa({s * .62f, .20f, 0}, {.07f, .20f, .20f}, .03f, 3); }
  b.mat = M.madeira; for (int k = 0; k < 4; k++) { b.novoObjeto(); b.caixa({0, .425f, -.18f + k * .12f}, {.80f, .022f, .05f}, .01f, 2); } for (int k = 0; k < 2; k++) { b.novoObjeto(); b.caixa({0, .62f + k * .14f, .24f + k * .03f}, {.80f, .05f, .018f}, .01f, 2); }
}
inline void poste(Malha& b, const Mats& M) {
  b.novoObjeto(); b.mat = M.navy; b.torno({{.13f, 0}, {.13f, .12f}, {.07f, .18f}, {.05f, .6f}, {.04f, 3.4f}, {.07f, 3.45f}, {.03f, 3.5f}}, 16); b.tubo({{-.5f, 3.35f, 0}, {-.25f, 3.52f, 0}, {.25f, 3.52f, 0}, {.5f, 3.35f, 0}}, [](float) { return .022f; }, 8);
  for (int s = -1; s <= 1; s += 2) { b.novoObjeto(); b.mat = M.luz; b.esfera({s * .5f, 3.20f, 0}, .15f, 12); b.novoObjeto(); b.mat = M.navy; b.torno({{.09f, 3.32f}, {.11f, 3.34f}, {.02f, 3.42f}}, 16, {s * .5f, 0, 0}); }
}
inline void placaVendido(Malha& b, const Mats& M) {
  for (int s = -1; s <= 1; s += 2) { b.novoObjeto(); b.mat = M.madeiraEsc; b.caixa({s * .34f, .75f, .03f}, {.032f, .75f, .028f}, .008f, 1); }
  b.novoObjeto(); b.mat = M.branco; b.caixa({0, 1.22f, 0}, {.50f, .30f, .018f}, .012f, 2);
  b.novoObjeto(); b.mat = M.placa; b.quad({{-.46f, .96f, -.0195f}, {0, 0, -1}, {-.46f, -.26f}}, {{.46f, .96f, -.0195f}, {0, 0, -1}, {.46f, -.26f}}, {{.46f, 1.48f, -.0195f}, {0, 0, -1}, {.46f, .26f}}, {{-.46f, 1.48f, -.0195f}, {0, 0, -1}, {-.46f, .26f}});
}
inline void jangada(Malha& b, const Mats& M) {
  b.novoObjeto(); b.mat = M.madeira; for (int k = 0; k < 6; k++) { std::vector<V3> c; for (int i = 0; i <= 8; i++) { float t = i / 8.f * 2 - 1; c.push_back({t * 2.5f, .22f + .20f * t * t * t * t, (k - 2.5f) * .25f * (1 - .12f * t * t)}); } b.tubo(c, [](float) { return .13f; }, 8); }
  b.novoObjeto(); b.mat = M.madeiraEsc; b.tubo({{.7f, .2f, 0}, {.6f, 2.5f, 0}, {.1f, 5.2f, 0}}, [](float t) { return .06f - .03f * t; }, 8); b.caixa({-.9f, .55f, 0}, {.12f, .04f, .55f}, .02f, 1); for (int s = -1; s <= 1; s += 2) b.caixa({-.9f, .42f, s * .45f}, {.04f, .14f, .04f}, .01f, 1);
  b.novoObjeto(); b.mat = M.vela; const int N = 14; auto P = [&](float u, float v) { V3 a{.72f, .75f, 0}, t{.1f, 5.15f, 0}, r{-2.7f, 1.0f, 0}; V3 m = mix(mix(a, t, v), mix(a, r, 1.f), 0); V3 e = mix(a, t, v), q = mix(r, t, v); (void)m; V3 p = mix(e, q, u); p.z = -.55f * std::sin(PI * u) * (1 - v * .8f); return p; };
  for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) { auto V = [&](int a, int c) { float u = (float)a / N, v = (float)c / N; V3 du = P(min(1.f, u + .02f), v) - P(max(0.f, u - .02f), v), dv = P(u, min(.99f, v + .02f)) - P(u, max(0.f, v - .02f)); return Vert{P(u, v), norm(cross(du, dv)), {u, v}}; }; b.quad(V(i, j), V(i + 1, j), V(i + 1, j + 1), V(i, j + 1)); }
}
// Prédio com varandas; fachada em -Z, canto em x=0..larg, z=0..prof
inline void predio(Malha& b, const Mats& M, float larg, float prof, int and_, int sem, int rebo, int faixa, bool detalhe) {
  const float P = 3.0f, T = 3.8f; float H = T + and_ * P; int vaos = max(2, (int)std::lround(larg * .72f / 3.6f)); float lv = larg * .74f / vaos, x1 = larg * .74f;
  b.novoObjeto(); b.mat = rebo; b.caixa({larg / 2, H / 2, prof / 2 + .7f}, {larg / 2, H / 2, prof / 2 - .7f}, .05f, 1);
  b.novoObjeto(); b.mat = faixa; b.caixa({larg * .87f, H / 2 + .8f, prof / 2 + .35f}, {larg * .13f, H / 2 + .8f, prof / 2 - .3f}, .05f, 1); // torre de azulejo
  for (int a = 0; a < and_; a++) {
    float y = T + a * P; b.novoObjeto(); b.mat = M.creme; b.caixa({x1 / 2, y, .55f}, {x1 / 2 + .12f, .11f, 1.05f}, .03f, 1);
    for (int v = 0; v < vaos; v++) {
      float x = v * lv; b.novoObjeto(); b.mat = M.vidro; b.caixa({x + lv / 2, y + 1.30f, 1.36f}, {lv * .40f, 1.12f, .06f}, .01f, 1);
      if (detalhe) { b.novoObjeto(); b.mat = M.branco; for (int k = -1; k <= 1; k++) b.caixa({x + lv / 2 + k * lv * .40f, y + 1.30f, 1.31f}, {.045f, 1.15f, .05f}, .008f, 1); b.caixa({x + lv / 2, y + 2.44f, 1.31f}, {lv * .41f, .045f, .05f}, .008f, 1); }
      b.novoObjeto(); b.mat = M.guarda; b.caixa({x + lv / 2, y + .60f, -.44f}, {lv * .47f, .44f, .015f}, .006f, 1); b.novoObjeto(); b.mat = M.metal; b.caixa({x + lv / 2, y + 1.07f, -.44f}, {lv * .49f, .03f, .035f}, .01f, 1);
      b.novoObjeto(); b.mat = rebo; b.caixa({x, y + P / 2, .45f}, {.10f, P / 2, .92f}, .02f, 1);
      if (detalhe) {
        float r = hash(v, a, sem);
        if (r < .42f) { Lugar l(b, mover(x + lv * (.2f + r), y + .11f, -.05f) * M34{{1.9f, 0, 0}, {0, 1.7f, 0}, {0, 0, 1.9f}, {}}); vasoEspada(b, M, a * 7 + v); }
        else if (r < .60f) { b.novoObjeto(); b.mat = r < .5f ? M.coral : M.turq; b.caixa({x + lv * .6f, y + .72f, -.48f}, {.42f, .40f, .02f}, .01f, 1); } // toalha
        else if (r < .78f) { b.novoObjeto(); b.mat = M.branco; b.caixa({x + lv * .82f, y + .45f, .9f}, {.40f, .30f, .17f}, .03f, 1); }
      }
    }
    b.novoObjeto(); b.mat = rebo; b.caixa({x1, y + P / 2, .45f}, {.10f, P / 2, .92f}, .02f, 1);
    b.novoObjeto(); b.mat = M.vidro; b.caixa({larg * .87f, y + 1.55f, .02f}, {larg * .065f, .62f, .06f}, .01f, 1); b.novoObjeto(); b.mat = M.branco; b.caixa({larg * .87f, y + .90f, -.02f}, {larg * .078f, .05f, .10f}, .01f, 1);
    for (int k = 0; k < 3; k++) { float z = 2.4f + k * prof * .28f; if (z + .7f < prof) { b.novoObjeto(); b.mat = M.vidro; b.caixa({-.01f, y + 1.55f, z}, {.05f, .62f, .60f}, .01f, 1); b.novoObjeto(); b.mat = M.branco; b.caixa({-.04f, y + .90f, z}, {.10f, .05f, .70f}, .01f, 1); } }
  }
  b.novoObjeto(); b.mat = M.creme; b.caixa({larg / 2, H + .12f, prof / 2}, {larg / 2 + .2f, .16f, prof / 2 + .35f}, .04f, 1); b.novoObjeto(); b.mat = rebo; b.caixa({larg * .32f, H + .95f, prof * .5f}, {larg * .17f, .75f, prof * .2f}, .04f, 1);
  if (detalhe) { b.novoObjeto(); b.mat = M.vidro; b.caixa({x1 / 2, 1.6f, .72f}, {x1 / 2 - .5f, 1.35f, .06f}, .02f, 1); for (int v = 0; v <= vaos; v++) { b.novoObjeto(); b.mat = M.creme; b.caixa({v * lv, T / 2, -.1f}, {.17f, T / 2, .17f}, .03f, 1); } b.novoObjeto(); b.mat = M.madeira; b.caixa({x1 / 2, 3.05f, -1.3f}, {1.9f, .10f, 1.3f}, .03f, 1); }
}
inline void arbusto(Malha& b, const Mats& M, float r, int sem, int n = 90) {
  for (int i = 0; i < n; i++) { if (i % 9 == 0) b.novoObjeto(); b.mat = i & 1 ? M.folha : M.folhaEsc; float a = i * 2.4f, e = std::asin(1 - (i + .5f) / n); V3 d{std::cos(a) * std::cos(e), std::sin(e), std::sin(a) * std::cos(e)}; float k = r * (.55f + .45f * hash(i, sem)); V3 c = d * k, l = norm(cross(d, V3{.1f, 1, .2f})), u = norm(cross(l, d)); float s = r * .30f; V3 n = norm(d + V3{0, .5f, 0}), v = norm(d * .5f + u * .8f);
    b.quad({c, n, {.5f, (float)i}}, {c + l * (s * .4f) + v * (s * .6f), n, {1, (float)i}}, {c + v * (s * 1.5f), n, {.5f, (float)i}}, {c - l * (s * .4f) + v * (s * .6f), n, {0, (float)i}}); }
}
