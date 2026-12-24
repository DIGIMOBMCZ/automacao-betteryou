// Câmera, iluminação, contorno dos objetos, profundidade de campo e pós.
#pragma once
#include <chrono>
#include "malha.hpp"
#include "materiais.hpp"

struct Camera {
  V3 o; float yaw = 0, pitch = 0, fov = 55; int W, H;
  V3 d, r, u; float f;
  void pronta() {
    float a = yaw * PI / 180, b = pitch * PI / 180; d = {std::sin(a) * std::cos(b), std::sin(b), std::cos(a) * std::cos(b)};
    r = norm(cross(V3{0, 1, 0}, d)); u = cross(d, r); f = H * .5f / std::tan(fov * PI / 360);
  }
  V3 raio(float x, float y) const { return norm(d * f + r * (x - W * .5f) + u * (H * .5f - y)); }
  V3 projeta(V3 p) const { V3 v = p - o; float z = dot(v, d); return {W * .5f + f * dot(v, r) / z, H * .5f - f * dot(v, u) / z, z}; }
};
// Personagem 2D em pé no mundo: imagem na resolução da tela, com sombra pela silhueta
struct Boneco { Imagem img; V3 pe; V2 px; float ppm; float raioContato = .3f; };

// Cenário fixo + objetos que se mexem (só estes são refeitos a cada quadro)
struct Mundo {
  const Malha *fixa, *movel; size_t n;
  Mundo(const Malha& a, const Malha* b = nullptr) : fixa(&a), movel(b && !b->tris.empty() ? b : nullptr), n(a.tris.size()) {}
  const Tri& tri(int i) const { return (size_t)i < n ? fixa->tris[i] : movel->tris[i - n]; }
  template <bool S> bool raio(V3 o, V3 d, Toque& h) const {
    bool ok = fixa->raio<S>(o, d, h); if (!movel || (S && ok)) return ok;
    if (movel->raio<S>(o, d, h)) { h.tri += n; return true; } return ok;
  }
};

struct Cena {
  Malha malha, movel, frente;      // frente = primeiro plano desfocado
  std::vector<Mat> mats; std::vector<Imagem> imgs;
  Ceu ceu; V3 sol = norm({-.62f, .74f, -.46f});
  V3 corSol = V3{1.0f, .93f, .78f} * 2.55f;
  std::vector<Boneco> bonecos;
  float focoIni = 2.6f, focoFim = 5.5f, desfoque = 5, desfoqueFrente = 13;
  int material(Mat m) { mats.push_back(m); return mats.size() - 1; }
};

struct Amostra { V3 cor, n; float z; int obj; bool cont; };
static const float SUB[4][2] = {{.375f, .125f}, {.875f, .375f}, {.125f, .625f}, {.625f, .875f}};

struct Render {
  Cena& c; Camera& cam; Mundo mundo; V3 aod[16], sols[4];
  Render(Cena& c, Camera& cam) : c(c), cam(cam), mundo(c.malha, &c.movel) {
    for (int i = 0; i < 16; i++) { float r = std::sqrt((i + .5f) / 16), a = i * 2.399963f; aod[i] = {r * std::cos(a), r * std::sin(a), std::sqrt(1 - r * r)}; }
    V3 t = norm(cross(c.sol, V3{0, 1, 0})), b = cross(c.sol, t);
    float k = .012f, q[4][2] = {{-.6f, -.8f}, {.8f, -.5f}, {.5f, .8f}, {-.8f, .5f}};
    for (int i = 0; i < 4; i++) sols[i] = norm(c.sol + t * (k * q[i][0]) + b * (k * q[i][1]));
  }
  float sombraBonecos(V3 p, V3 L) const {
    float s = 1;
    for (auto& b : c.bonecos) {   // plano do próprio personagem, passando pelos pés
      V3 nh{0, 0, -1}, lado{1, 0, 0};
      float t = dot(b.pe - p, nh) / dot(L, nh); if (t < .002f) continue;
      V3 q = p + L * t - b.pe; float x = b.px.x + dot(q, lado) * b.ppm, y = b.px.y - q.y * b.ppm;
      if (x < 0 || y < 0 || x >= b.img.w || y >= b.img.h) continue;
      s *= 1 - b.img.em((int)x, (int)y).a;
    }
    return s;
  }
  float visSol(const Mundo& M, V3 pe, V3 L, float dist) const { Toque q; q.t = 90; float sh = M.raio<true>(pe, L, q) ? 0 : 1; if (sh > 0 && dist < 9) sh *= sombraBonecos(pe, L); return sh; }
  // Oclusão com direções fixas: sem ruído, sem fervura entre quadros
  float oclusao(const Mundo& M, V3 p, V3 pe, V3 n, float dist, int ini, int passo, int qt) const {
    V3 tg = norm(std::fabs(n.y) > .9f ? cross(n, V3{1, 0, 0}) : cross(n, V3{0, 1, 0})), bt = cross(n, tg); float alc = .35f + .09f * dist, soma = 0;
    for (int k = 0; k < qt; k++) { V3 a = aod[k * passo + ini]; Toque q; q.t = alc; if (M.raio<false>(pe, norm(tg * a.x + bt * a.y + n * a.z), q)) soma += 1 - .75f * q.t / alc; }
    float oc = 1 - soma / qt * .92f;
    for (auto& b : c.bonecos) { V3 v = p - b.pe; float r = std::sqrt(v.x * v.x + v.z * v.z * 3.f) / b.raioContato; oc *= 1 - .72f * std::exp(-r * r * 1.5f) * suave(.35f, 0, std::fabs(p.y - b.pe.y)); }
    return oc;
  }
  V3 sombrear(const Mundo& M, const Toque& h, V3 o, V3 d, int sub, bool ao, Amostra& am, float shP = -1, float ocP = -1) const {
    const Tri& t = M.tri(h.tri); float w = 1 - h.u - h.v; V3 p = o + d * h.t;
    V3 n = norm(t.v[0].n * w + t.v[1].n * h.u + t.v[2].n * h.v); V2 uv = t.v[0].uv * w + t.v[1].uv * h.u + t.v[2].uv * h.v;
    if (dot(n, d) > 0) n = -n;
    const Mat& m = c.mats[t.mat]; float dist = h.t; Sup s = material(m, p, n, uv, dist, c.imgs, t.obj);
    am.n = n; am.obj = t.obj; am.cont = m.contorno;
    V3 L = sols[sub], pe = p + n * (.0015f + dist * 2e-4f); float ndl = dot(s.n, L), sh = 0;
    float difu = max(0.f, ndl); if (s.trans > 0) difu = mixf(difu, .30f + .55f * std::fabs(ndl), s.trans);
    if (difu > 0) { sh = shP >= 0 ? shP : visSol(M, pe, L, dist); if (s.trans > 0) sh = max(sh, .22f); }
    float oc = 1;
    if (ocP >= 0) oc = ocP;
    else if (ao) oc = oclusao(M, p, pe, n, dist, sub, 4, 4);
    float ch = .5f + .5f * s.n.y; V3 amb = mix(V3{.40f, .34f, .27f}, V3{.40f, .55f, .82f}, ch) * .78f;
    V3 cor = s.alb * (c.corSol * (difu * sh * .62f) + amb * oc);
    V3 H = norm(L - d); float fr = std::pow(1 - clampf(-dot(s.n, d)), 5.f);
    if (s.spec > 0 && ndl > 0) cor += c.corSol * (s.spec * std::pow(max(0.f, dot(s.n, H)), s.brilho) * .55f * sh);
    if (s.refl > 0) { V3 R = d - s.n * (2 * dot(d, s.n)); if (R.y < 0) R.y = -R.y * .3f; cor = mix(cor, c.ceu.cor(R), clampf(s.refl + (1 - s.refl) * fr * .7f) * mixf(.45f, 1, oc)); }
    float nev = 1 - std::exp(-max(0.f, dist - 8) / 270); return mix(cor, c.ceu.horizonte * .96f, nev);
  }

  Imagem quadro(bool verbo = false) {
    int W = cam.W, H = cam.H, W2 = W * 2, H2 = H * 2; auto t0 = std::chrono::steady_clock::now(); auto seg = [&] { return std::chrono::duration<float>(std::chrono::steady_clock::now() - t0).count(); };
    std::vector<Amostra> a((size_t)W2 * H2);
    paralelo(H, [&](int j) {
      for (int i = 0; i < W; i++) {   // 4 raios por pixel; em área lisa, sombra e oclusão são divididas entre eles
        Toque h[4]; V3 d[4], n[4]; bool ok[4], liso = true;
        for (int k = 0; k < 4; k++) {
          d[k] = cam.raio(i + SUB[k][0], j + SUB[k][1]); ok[k] = mundo.raio<false>(cam.o, d[k], h[k]);
          if (ok[k]) { const Tri& t = mundo.tri(h[k].tri); n[k] = norm(t.v[0].n * (1 - h[k].u - h[k].v) + t.v[1].n * h[k].u + t.v[2].n * h[k].v); if (dot(n[k], d[k]) > 0) n[k] = -n[k]; }
          liso = liso && ok[k] && mundo.tri(h[k].tri).obj == mundo.tri(h[0].tri).obj && dot(n[k], n[0]) > .97f;
        }
        float oc = -1, sh[4] = {-1, -1, -1, -1};
        if (liso) {
          auto pe = [&](int k) { return cam.o + d[k] * h[k].t + n[k] * (.0015f + h[k].t * 2e-4f); };
          oc = oclusao(mundo, cam.o + d[0] * h[0].t, pe(0), n[0], h[0].t, 0, 2, 8);
          sh[0] = visSol(mundo, pe(0), sols[0], h[0].t); sh[3] = visSol(mundo, pe(3), sols[3], h[3].t); if (sh[0] == sh[3]) sh[1] = sh[2] = sh[0];
        }
        for (int k = 0; k < 4; k++) {
          Amostra& s = a[(size_t)(j * 2 + (k >> 1)) * W2 + i * 2 + (k & 1)];
          if (k && liso && h[0].t > 15 && h[k].t > 15) {   // fundo já desfocado: um sombreamento basta
            const Amostra& p = a[(size_t)(j * 2) * W2 + i * 2]; s = p; s.n = n[k]; s.z = h[k].t * dot(d[k], cam.d); continue;
          }
          if (ok[k]) { s.cor = sombrear(mundo, h[k], cam.o, d[k], k, true, s, sh[k], oc); s.z = h[k].t * dot(d[k], cam.d); }
          else { s.cor = c.ceu.cor(d[k]); s.z = 1e6f; s.obj = -1; s.cont = false; s.n = {}; }
        }
      }
    });
    if (verbo) printf("  3D %.2f s\n", seg());
    // Contorno escuro dos objetos próximos: silhueta + quinas
    Imagem im(W, H); std::vector<float> z(W * H);
    float esc = H / 1920.f; int R = max(1, (int)std::lround(2.3f * esc)), Rq = max(1, (int)std::lround(3 * esc));
    paralelo(H, [&](int j) {
      for (int i = 0; i < W; i++) {
        V3 s{}; float zm = 1e9f, za = 0;
        for (int k = 0; k < 4; k++) {
          int x = i * 2 + (k & 1), y = j * 2 + (k >> 1); const Amostra& m = a[(size_t)y * W2 + x]; float tr = 0;
          static const int DX[8] = {1, 1, 0, -1, -1, -1, 0, 1}, DY[8] = {0, 1, 1, 1, 0, -1, -1, -1};
          auto P = [&](int dx, int dy) -> const Amostra& { return a[(size_t)std::clamp(y + dy, 0, H2 - 1) * W2 + std::clamp(x + dx, 0, W2 - 1)]; };
          for (int q = 0; q < 8; q++) { const Amostra& o = P(DX[q] * R, DY[q] * R); if (o.obj != m.obj) { const Amostra& pr = o.z < m.z ? o : m; if (pr.cont) tr = max(tr, clampf(1.25f - pr.z / 16)); } }
          if (m.cont && tr < .5f) for (int q = 0; q < 4; q++) { const Amostra &A = P(DX[q] * Rq, DY[q] * Rq), &B = P(-DX[q] * Rq, -DY[q] * Rq); if (A.obj == m.obj && B.obj == m.obj && dot(A.n, B.n) < .55f) tr = max(tr, .62f * clampf(1.1f - m.z / 9)); }
          s += mix(m.cor, hex(0x1c1512), tr); zm = min(zm, m.z); za += m.z;
        }
        (void)za; im.em(i, j) = {s.x / 4, s.y / 4, s.z / 4, 1}; z[j * W + i] = zm;
      }
    });
    if (verbo) printf("  contorno %.2f s\n", seg());
    im = desfocar(im, z, esc);
    if (verbo) printf("  foco %.2f s\n", seg());
    for (auto& p : im.p) { V3 q = curva({p.r, p.g, p.b}); p = {q.x, q.y, q.z, 1}; }
    // Personagens: nítidos, atrás apenas do que está mais perto da câmera
    std::stable_sort(c.bonecos.begin(), c.bonecos.end(), [&](const Boneco& a, const Boneco& b) { return dot(a.pe - cam.o, cam.d) > dot(b.pe - cam.o, cam.d); });
    for (auto& b : c.bonecos) {
      float zb = dot(b.pe - cam.o, cam.d);
      for (size_t i = 0; i < im.p.size(); i++) { RGBA q = b.img.p[i]; if (q.a <= 0 || z[i] < zb - .12f) continue; RGBA& d = im.p[i]; float k = 1 - q.a; d = {q.r + d.r * k, q.g + d.g * k, q.b + d.b * k, 1}; }
    }
    if (!c.frente.tris.empty()) primeiroPlano(im, esc);
    // Brilho suave e vinheta
    paralelo(H, [&](int j) { for (int i = 0; i < W; i++) { float x = (i + .5f) / W * 2 - 1, y = (j + .5f) / H * 2 - 1; float v = 1 - .10f * suave(.75f, 1.42f, std::sqrt(x * x + y * y)); RGBA& p = im.em(i, j); p.r *= v; p.g *= v; p.b *= v; } });
    return im;
  }
  static V3 curva(V3 c) {   // exposição, saturação e ombro suave
    c = c * 1.0f; float l = dot(c, V3{.2126f, .7152f, .0722f}); c = V3{l, l, l} + (c - V3{l, l, l}) * 1.14f;
    auto f = [](float x) { x = max(0.f, x); return x < .62f ? x : .62f + .38f * (1 - std::exp(-(x - .62f) / .42f)); };
    return {f(c.x), f(c.y), f(c.z)};
  }
  float coc(float z) const { if (z <= c.focoFim) return 0; return c.desfoque * suave(0, 1, (z - c.focoFim) / 26) ; }
  Imagem desfocar(const Imagem& s, const std::vector<float>& z, float esc) const {
    Imagem o(s.w, s.h); const int N = 60;
    float ox[N], oy[N], rr[N]; for (int k = 0; k < N; k++) { rr[k] = std::sqrt((k + .5f) / N); ox[k] = rr[k] * std::cos(k * 2.399963f); oy[k] = rr[k] * std::sin(k * 2.399963f); }
    float R = c.desfoque * esc;
    paralelo(s.h, [&](int j) {
      for (int i = 0; i < s.w; i++) {
        float cz = z[j * s.w + i], cc = coc(cz) * esc; V3 a{s.em(i, j).r, s.em(i, j).g, s.em(i, j).b}; float w = 1;
        if (cc > .4f) for (int k = 0; k < N; k++) {
          int x = std::clamp((int)std::lround(i + ox[k] * R), 0, s.w - 1), y = std::clamp((int)std::lround(j + oy[k] * R), 0, s.h - 1); float z2 = z[y * s.w + x], c2 = coc(z2) * esc;
          float cu = z2 > cz ? min(cc, c2) : c2; float g = clampf(cu - rr[k] * R + .7f); if (g <= 0) continue;
          const RGBA& q = s.em(x, y); a += V3{q.r, q.g, q.b} * g; w += g;
        }
        a = a * (1 / w); o.em(i, j) = {a.x, a.y, a.z, 1};
      }
    });
    return o;
  }
  void primeiroPlano(Imagem& im, float esc) const {
    Mundo fr(c.frente); int W = im.w / 2, H = im.h / 2; Imagem f(W, H), t(W, H);   // metade: vai ser desfocado
    paralelo(H, [&](int j) { for (int i = 0; i < W; i++) { RGBA q; for (int k = 0; k < 4; k++) { V3 d = cam.raio((i + SUB[k][0]) * 2, (j + SUB[k][1]) * 2); Toque h; Amostra am; if (c.frente.raio<false>(cam.o, d, h)) { V3 v = curva(sombrear(fr, h, cam.o, d, k, false, am)); q.r += v.x / 4; q.g += v.y / 4; q.b += v.z / 4; q.a += .25f; } } f.em(i, j) = q; } });
    int R = max(1, (int)(c.desfoqueFrente * esc * .5f / 2));
    for (int v = 0; v < 3; v++) {   // três caixas ~ gaussiana
      paralelo(H, [&](int j) { for (int i = 0; i < W; i++) { RGBA s; for (int k = -R; k <= R; k++) { auto& q = f.em(std::clamp(i + k, 0, W - 1), j); s.r += q.r; s.g += q.g; s.b += q.b; s.a += q.a; } float n = 1.f / (2 * R + 1); t.em(i, j) = {s.r * n, s.g * n, s.b * n, s.a * n}; } });
      paralelo(H, [&](int j) { for (int i = 0; i < W; i++) { RGBA s; for (int k = -R; k <= R; k++) { auto& q = t.em(i, std::clamp(j + k, 0, H - 1)); s.r += q.r; s.g += q.g; s.b += q.b; s.a += q.a; } float n = 1.f / (2 * R + 1); f.em(i, j) = {s.r * n, s.g * n, s.b * n, s.a * n}; } });
    }
    paralelo(im.h, [&](int j) { for (int i = 0; i < im.w; i++) {
      float x = clampf(i * .5f - .25f, 0, W - 1.001f), y = clampf(j * .5f - .25f, 0, H - 1.001f); int a = x, b = y; float fx = x - a, fy = y - b; RGBA q; auto ad = [&](const RGBA& s, float w) { q.r += s.r * w; q.g += s.g * w; q.b += s.b * w; q.a += s.a * w; };
      ad(f.em(a, b), (1 - fx) * (1 - fy)); ad(f.em(a + 1, b), fx * (1 - fy)); ad(f.em(a, b + 1), (1 - fx) * fy); ad(f.em(a + 1, b + 1), fx * fy);
      RGBA& d = im.em(i, j); float k = 1 - q.a; d = {q.r + d.r * k, q.g + d.g * k, q.b + d.b * k, 1};
    } });
  }
};
