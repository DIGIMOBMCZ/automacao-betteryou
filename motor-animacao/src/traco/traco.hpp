// Desenho 2D vetorial: contorno externo grosso, traço interno fino, toon shading de 3 tons.
// Unidades locais em centímetros, y para cima, origem nos pés.
#pragma once
#include "../nucleo/base.hpp"
#define STBTT_STATIC
#define STB_TRUETYPE_IMPLEMENTATION
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#include <stb/stb_truetype.h>
#pragma GCC diagnostic pop

// Transformação 2D (giro em torno de um pivô, escala, deslocamento)
struct T2 {
  float c = 1, s = 0, k = 1; V2 piv{}, d{};
  V2 operator()(V2 p) const { V2 q = (p - piv) * k; return V2{q.x * c - q.y * s, q.x * s + q.y * c} + piv + d; }
  V2 inv(V2 p) const { V2 q = p - piv - d; return V2{(q.x * c + q.y * s) / k, (-q.x * s + q.y * c) / k} + piv; }
};
inline T2 giro(float graus, V2 piv, V2 d = {}, float k = 1) { T2 t; t.c = std::cos(graus * PI / 180); t.s = std::sin(graus * PI / 180); t.piv = piv; t.d = d; t.k = k; return t; }

struct Forma {
  std::vector<std::vector<V2>> cont; bool tubo = false; float r0 = 0, r1 = 0; V2 lo{1e9f, 1e9f}, hi{-1e9f, -1e9f};
  std::vector<float> arco; std::function<float(float)> perfil;
  void fechar() {
    float R = tubo ? max(r0, r1) * 1.3f : 0;
    for (auto& c : cont) for (auto p : c) { lo = {min(lo.x, p.x - R), min(lo.y, p.y - R)}; hi = {max(hi.x, p.x + R), max(hi.y, p.y + R)}; }
    if (tubo) { arco = {0}; for (size_t i = 1; i < cont[0].size(); i++) arco.push_back(arco.back() + len(cont[0][i] - cont[0][i - 1])); }
  }
  float sd(V2 p) const {
    float d = 1e18f; int w = 0;
    if (tubo) {
      float m = 1e9f; auto& c = cont[0];
      for (size_t i = 0; i + 1 < c.size(); i++) {
        V2 e = c[i + 1] - c[i], v = p - c[i]; float t = clampf(dot(v, e) / max(1e-9f, dot(e, e)));
        float u = mixf(arco[i], arco[i + 1], t) / max(1e-6f, arco.back()), r = perfil ? r0 * perfil(u) : mixf(r0, r1, u);
        m = min(m, len(v - e * t) - r);
      }
      return m;
    }
    for (auto& c : cont) for (size_t i = 0, n = c.size(), j = n - 1; i < n; j = i++) {
      V2 a = c[j], b = c[i], e = b - a, v = p - a; V2 q = v - e * clampf(dot(v, e) / max(1e-9f, dot(e, e))); d = min(d, dot(q, q));
      if (a.y <= p.y) { if (b.y > p.y && e.x * v.y - v.x * e.y > 0) w++; } else if (b.y <= p.y && e.x * v.y - v.x * e.y < 0) w--;
    }
    return w ? -std::sqrt(d) : std::sqrt(d);
  }
};
inline std::vector<V2> curvaCR(const std::vector<V2>& p, bool fechada, int sub = 10) {
  std::vector<V2> o; int n = p.size();
  auto P = [&](int i) { return fechada ? p[(i + n) % n] : p[std::clamp(i, 0, n - 1)]; };
  for (int i = 0; i < (fechada ? n : n - 1); i++) for (int k = 0; k < sub; k++) {
    float t = (float)k / sub, t2 = t * t, t3 = t2 * t; V2 a = P(i - 1), b = P(i), c = P(i + 1), d = P(i + 2);
    o.push_back((b * 2 + (c - a) * t + (a * 2 - b * 5 + c * 4 - d) * t2 + (b * 3 - a - c * 3 + d) * t3) * .5f);
  }
  if (!fechada) o.push_back(p.back());
  return o;
}
inline Forma mancha(std::vector<V2> p, const T2& t = {}) { for (auto& q : p) q = t(q); Forma f; f.cont = {curvaCR(p, true)}; f.fechar(); return f; }
inline Forma poli(std::vector<V2> p, const T2& t = {}) { for (auto& q : p) q = t(q); Forma f; f.cont = {p}; f.fechar(); return f; }
inline Forma tubo(std::vector<V2> p, float r0, float r1, const T2& t = {}, std::function<float(float)> perfil = {}) { for (auto& q : p) q = t(q); Forma f; f.tubo = true; f.r0 = r0 * t.k; f.r1 = r1 * t.k; f.perfil = perfil; f.cont = {curvaCR(p, false)}; f.fechar(); return f; }
inline Forma oval(V2 c, float rx, float ry, const T2& t = {}, float g = 0) { std::vector<V2> p; T2 q = giro(g, c); for (int i = 0; i < 48; i++) { float a = 2 * PI * i / 48; p.push_back(t(q(c + V2{rx * std::cos(a), ry * std::sin(a)}))); } Forma f; f.cont = {p}; f.fechar(); return f; }
inline Forma caixa2(V2 c, float hx, float hy, float r, const T2& t = {}, float g = 0) { std::vector<V2> p; T2 q = giro(g, c); for (int k = 0; k < 4; k++) for (int i = 0; i <= 8; i++) { float a = PI / 2 * (k + i / 8.f); V2 s{(k == 0 || k == 3) ? hx - r : r - hx, k < 2 ? hy - r : r - hy}; p.push_back(t(q(c + s + V2{r * std::cos(a), r * std::sin(a)}))); } Forma f; f.cont = {p}; f.fechar(); return f; }

using Textura = std::function<V3(V2, V3)>;
struct Peca {
  Forma f; V3 cor; float linha = 3;        // px
  bool toon = true, silhueta = true; float volume = 5;  // cm de sombra própria
  Textura tex; std::vector<Forma> recorte, projeta; V2 desl{2.5f, -4}; V3 corLinha = hex(0x111111); float alfa = 1;
};
struct Desenho {
  std::vector<Peca> pecas; V2 luz{-.66f, .75f}; float externo = 8, escLinha = 1;
  Peca& add(Forma f, V3 cor, float linha = 3) { Peca p; p.f = std::move(f); p.cor = cor; p.linha = linha; pecas.push_back(std::move(p)); return pecas.back(); }
  Peca& risco(Forma f, V3 cor = hex(0x111111)) { Peca& p = add(std::move(f), cor, 0); p.toon = false; p.silhueta = false; return p; }
  // o: pixel da origem; ppu: pixels por cm
  void pintar(Imagem& im, V2 o, float ppu, float graus = 0, V2 esc = {1, 1}) const {
    float cg = std::cos(graus * PI / 180), sg = std::sin(graus * PI / 180); bool simples = graus == 0 && esc.x == 1 && esc.y == 1; V2 ie{1 / esc.x, 1 / esc.y};
    auto varrer = [&](const Forma& f, float folga, const std::function<void(V2, RGBA&)>& fn) {
      V2 lo = f.lo, hi = f.hi;
      if (!simples) { lo = {1e9f, 1e9f}; hi = {-1e9f, -1e9f}; for (int k = 0; k < 4; k++) { V2 q{(k & 1 ? f.hi.x : f.lo.x) * esc.x, (k & 2 ? f.hi.y : f.lo.y) * esc.y}; q = {q.x * cg - q.y * sg, q.x * sg + q.y * cg}; lo = {min(lo.x, q.x), min(lo.y, q.y)}; hi = {max(hi.x, q.x), max(hi.y, q.y)}; } }
      int x0 = max(0, (int)(o.x + lo.x * ppu - folga)), x1 = min(im.w - 1, (int)(o.x + hi.x * ppu + folga) + 1), y0 = max(0, (int)(o.y - hi.y * ppu - folga)), y1 = min(im.h - 1, (int)(o.y - lo.y * ppu + folga) + 1);
      if (y1 >= y0) paralelo(y1 - y0 + 1, [&](int j) { for (int x = x0; x <= x1; x++) { V2 q{(x + .5f - o.x) / ppu, (o.y - (y0 + j) - .5f) / ppu}; if (!simples) q = {(q.x * cg + q.y * sg) * ie.x, (-q.x * sg + q.y * cg) * ie.y}; fn(q, im.em(x, y0 + j)); } });
    };
    float ex = externo * escLinha;
    for (auto& p : pecas) if (p.silhueta) { float e = ex - p.linha * escLinha * .5f; varrer(p.f, e + 2, [&](V2 q, RGBA& d) { float a = clampf(.5f - (p.f.sd(q) * ppu - e)); if (a > 0) sobre(d, hex(0x111111), a); }); }
    for (auto& p : pecas) {
      float li = p.linha * escLinha;
      varrer(p.f, li + 2, [&](V2 q, RGBA& d) {
        float s = p.f.sd(q) * ppu; if (s > li + 1) return;
        float cl = 1; for (auto& r : p.recorte) cl *= clampf(.5f - r.sd(q) * ppu); if (cl <= 0) return;
        float a = clampf(.5f - s) * cl * p.alfa;
        if (a > 0) {
          V3 c = p.cor;
          if (p.tex) { float e = .25f / ppu; c = (p.tex(q + V2{e, e}, p.cor) + p.tex(q + V2{-e, e}, p.cor) + p.tex(q + V2{e, -e}, p.cor) + p.tex(q + V2{-e, -e}, p.cor)) * .25f; }
          if (p.toon) {
            float so = clampf(.5f + p.f.sd(q - luz * p.volume) * ppu * .8f);   // lado oposto à luz
            for (auto& r : p.projeta) so = max(so, clampf(.5f - r.sd(q - p.desl) * ppu * .8f));
            float br = clampf(.5f + p.f.sd(q + luz * (p.volume * .55f)) * ppu * .8f) * (1 - so);
            c = c * mix(V3{1, 1, 1}, V3{.66f * .92f, .66f * .95f, .66f * 1.12f}, so); c = mix(c, V3{1, 1, 1}, br * .16f);
          }
          sobre(d, c, a);
        }
        if (li > 0) { float b = clampf(.5f - (std::fabs(s) - li * .5f)) * cl; if (b > 0) sobre(d, p.corLinha, b); }
      });
    }
  }
};

struct Fonte {
  std::vector<unsigned char> dados; stbtt_fontinfo f{};
  bool abrir(const std::string& arq) { FILE* h = fopen(arq.c_str(), "rb"); if (!h) return false; fseek(h, 0, SEEK_END); dados.resize(ftell(h)); rewind(h); bool ok = fread(dados.data(), 1, dados.size(), h) == dados.size(); fclose(h); return ok && stbtt_InitFont(&f, dados.data(), 0); }
  // Texto centrado em c, com altura de caixa alta `alt`
  Forma texto(const std::string& s, V2 c, float alt, const T2& t = {}, float* larg = nullptr) const {
    std::vector<int> cp; for (size_t i = 0; i < s.size();) { unsigned char b = s[i]; int n = b < 128 ? 1 : b < 224 ? 2 : 3; int v = n == 1 ? b : n == 2 ? b & 31 : b & 15; for (int k = 1; k < n; k++) v = v << 6 | (s[i + k] & 63); cp.push_back(v); i += n; }
    int x0 = 0, y0 = 0, x1 = 0, y1 = 1; stbtt_GetCodepointBox(&f, 'H', &x0, &y0, &x1, &y1); float k = alt / y1; Forma r; float x = 0;
    for (size_t i = 0; i < cp.size(); i++) {
      stbtt_vertex* v; int n = stbtt_GetCodepointShape(&f, cp[i], &v); std::vector<V2> a; V2 u{};
      auto P = [&](float px, float py) { return V2{x + px * k, py * k}; };
      for (int j = 0; j < n; j++) {
        V2 q = P(v[j].x, v[j].y);
        if (v[j].type == STBTT_vmove) { if (a.size() > 2) r.cont.push_back(a); a = {q}; }
        else if (v[j].type == STBTT_vline) a.push_back(q);
        else { V2 m = P(v[j].cx, v[j].cy); for (int z = 1; z <= 6; z++) { float w = z / 6.f; a.push_back(mix(mix(u, m, w), mix(m, q, w), w)); } }
        u = q;
      }
      if (a.size() > 2) r.cont.push_back(a);
      stbtt_FreeShape(&f, v); int adv, lsb; stbtt_GetCodepointHMetrics(&f, cp[i], &adv, &lsb); x += adv * k; if (i + 1 < cp.size()) x += stbtt_GetCodepointKernAdvance(&f, cp[i], cp[i + 1]) * k;
    }
    if (larg) *larg = x;
    for (auto& a : r.cont) for (auto& p : a) p = t(p + V2{c.x - x / 2, c.y - alt / 2});
    r.fechar(); return r;
  }
  // Imagem só com alfa, para texturas no cenário 3D
  Imagem carimbo(const std::string& s, int w, int h, float margem = .1f) const { Imagem im(w, h); float l; texto(s, {}, 100, {}, &l); float a = min(w * (1 - 2 * margem) / l * 100, h * (1 - 2 * margem)); Desenho d; d.risco(texto(s, {0, 0}, a), {1, 1, 1}); d.pintar(im, {w / 2.f, h / 2.f}, 1); return im; }
};
