// Materiais procedurais: toda textura nasce da posição/uv do objeto, em 3 escalas de detalhe.
#pragma once
#include "base.hpp"
#include "ceu.hpp"

enum Tipo { LISO, PINTURA, CALCADA, AREIA, MAR, PAPELAO, MADEIRA, REBOCO, VIDRO, FOLHA, TRONCO, METAL, GOMOS, IMAGEM, ASFALTO, GRAMA, COCO, AZULEJO, TECIDO, VELA, SERRA, PALHA, LADRILHO, PIZZA, XADREZ, NOTA };
struct Mat { Tipo t = LISO; V3 a{.5f, .5f, .5f}, b{}; float esc = 1; bool contorno = false; int img = -1; };
struct Sup { V3 alb, n; float spec = 0, brilho = 20, trans = 0, refl = 0; };

inline V3 variar(V3 c, float k) { return c * k; }
// Perturba a normal pelo gradiente de uma altura h(p)
template <class F> V3 relevo(V3 n, V3 p, float e, float forca, F h) {
  float c = h(p); V3 g{h(p + V3{e, 0, 0}) - c, h(p + V3{0, e, 0}) - c, h(p + V3{0, 0, e}) - c};
  g = g * (forca / e); g = g - n * dot(g, n);
  return norm(n - g);
}
inline float linhaPraia(float z) { return -3.3f - .5f * std::sin(z * .13f) - .012f * z; }

inline Sup material(const Mat& m, V3 p, V3 n, V2 uv, float dist, const std::vector<Imagem>& imgs, int obj) {
  Sup s; s.alb = m.a; s.n = n; float ho = hash(obj, 77);
  switch (m.t) {
    case LISO: s.spec = .12f; s.brilho = 24; s.alb = m.a * (.94f + .10f * fbm(p.x * 9, p.y * 9, p.z * 9)); break;
    case PINTURA: {
      s.alb = m.a * (.96f + .07f * fbm(p.x * 6, p.y * 6, p.z * 6)); s.spec = .7f; s.brilho = 90; s.refl = .10f;
      float suj = suave(.75f, .25f, p.y) * fbm(p.x * 5, p.y * 7, p.z * 5); s.alb = mix(s.alb, hex(0x9a7b5c), suj * .35f); break;
    }
    case CALCADA: {   // pedra portuguesa em ondas
      const float t = .062f; Celula c = voronoi(p.x / t, p.z / t, .55f);
      V2 q{c.centro.x * t, c.centro.y * t};
      auto onda = [](float x, float z) { return fractf((x + .24f * std::sin(z * 3.3f)) / .95f) < .46f ? 1.f : 0.f; };
      float lod = suave(5, 11, dist), pr = mixf(onda(q.x, q.y), onda(p.x, p.z), lod);
      V3 cl = mix(hex(0xe9dcc3), hex(0xcdbb9d), c.id), es = mix(hex(0x4a4a55), hex(0x30313b), c.id);
      V3 base = mix(cl, es, pr);
      float borda = c.f2 - c.f1, rejunte = suave(.05f, .17f, borda);
      base = base * (.88f + .24f * fbm(p.x * 60, p.z * 60, 0, 3));
      base = mix(hex(0x8d7a62), base, mixf(rejunte, .9f, lod));
      base = base * (.86f + .22f * fbm(p.x * 1.6f, p.z * 1.6f, 4)); // manchas grandes
      float ar = suave(.66f, .85f, fbm(p.x * 2.3f, p.z * 1.4f, 9)) * .25f; base = mix(base, hex(0xe2c594), ar * .55f); // areia soprada
      s.alb = base; s.spec = .22f * rejunte * (1 - ar); s.brilho = 38;
      s.n = norm(n + V3{(hash((int)(c.id * 9999), 1) - .5f) * .16f, 0, (hash((int)(c.id * 9999), 2) - .5f) * .16f} * (1 - lod)); break;
    }
    case AREIA: {
      float g = fbm(p.x * 1.2f, p.z * 1.2f, 0), f = hash((int)std::floor(p.x * 130), (int)std::floor(p.z * 130));
      s.alb = mix(hex(0xf3d9a4), hex(0xdcb67c), g) * (.93f + .12f * f * suave(14, 4, dist));
      float mol = suave(.95f, .0f, p.x - linhaPraia(p.z)); s.alb = mix(s.alb, hex(0xa98654), mol * .75f); s.spec = mol * .25f;
      s.n = relevo(n, p, .04f, .10f, [](V3 q) { return fbm(q.x * 3.2f, q.z * 3.2f, 1, 3); }); break;
    }
    case MAR: {
      float d = linhaPraia(p.z) - p.x;                // distância da praia
      float r = fbm(p.x * .16f, p.z * .07f, 3); float k = d + r * 5 - 2.5f;
      V3 c = mix(hex(0x9fead9), hex(0x2fc7c4), suave(0, 2.2f, k)); c = mix(c, hex(0x159bbd), suave(3, 14, k)); c = mix(c, hex(0x0f6fae), suave(14, 60, k));
      c = mix(c, hex(0x1f8f9a), suave(.55f, .72f, fbm(p.x * .5f, p.z * .22f, 8)) * .45f); // recifes
      float esp = 0; for (int i = 0; i < 3; i++) { float o = .22f + i * 1.7f + .45f * (fbm(p.x * .3f, p.z * .55f, i * 5.f) - .5f) * 2; float w = .16f + i * .05f; esp = max(esp, suave(w, .02f, std::fabs(d - o)) * suave(.30f, .52f, fbm(p.x * 5, p.z * 3, i * 3.f)) * (1 - i * .22f)); }
      esp = max(esp, suave(.72f, .80f, fbm(p.x * .9f, p.z * .45f, 21)) * .55f * suave(70, 20, dist));
      s.alb = mix(c, V3{1, 1, 1}, clampf(esp)); s.refl = .22f * (1 - esp); s.spec = .5f * (1 - esp); s.brilho = 60;
      float a = 1 / (1 + dist * .03f);
      s.n = relevo(n, p, .06f, .16f * a, [](V3 q) { return fbm(q.x * 1.3f, q.z * 2.6f, 2, 3); }); break;
    }
    case PAPELAO: {
      float fibra = fbm(uv.x * 8, uv.y * 130, ho * 50, 3), mancha = fbm(uv.x * 5, uv.y * 5, ho * 90);
      s.alb = mix(hex(0xd9a066), hex(0xb9793f), mancha * .8f) * (.86f + .26f * fibra) * (.92f + .16f * ho);
      s.alb = s.alb * (.93f + .07f * std::sin(uv.x * 700 * suave(6, 3, dist))); s.spec = .05f; break;
    }
    case MADEIRA: {   // uv.x ao longo da tábua
      float u = uv.x * m.esc, v = uv.y * m.esc; float tb = std::floor(v / .11f), f = fractf(v / .11f), id = hash((int)tb, obj, 5);
      float veio = fbm(u * 2.2f + id * 40, v * 46 + 1.2f * fbm(u * 3, v * 7, id * 9), 0, 4);
      float anel = .5f + .5f * std::sin((v * 60 + 6 * fbm(u * 1.6f + id * 30, v * 5, 2)) * 3);
      s.alb = mix(m.a, m.b, clampf(veio * .85f + anel * .22f)) * (.82f + .34f * id);
      float vao = min(f, 1 - f) * .11f; s.alb = s.alb * mixf(.28f, 1, suave(.0015f, .006f, vao)); s.spec = .16f; s.brilho = 26; break;
    }
    case REBOCO: {
      float su = fbm(p.x * .7f, p.y * .35f, p.z * .7f), g = fbm(p.x * 14, p.y * 14, p.z * 14, 3), esc = fbm(p.x * 4.5f, p.y * .5f, p.z * 4.5f);
      s.alb = m.a * (.87f + .10f * su + .10f * g) * mixf(1, .86f, suave(.55f, .75f, esc)); s.spec = .03f; break;
    }
    case AZULEJO: {
      float t = .30f * m.esc, a = fractf(uv.x / t), b = fractf(uv.y / t), id = hash((int)std::floor(uv.x / t), (int)std::floor(uv.y / t), obj);
      float j = min(min(a, 1 - a), min(b, 1 - b)); s.alb = mix(m.a, m.b, id * .8f); s.alb = mix(m.a * .35f, s.alb, suave(.015f, .05f, j)); s.spec = .4f; s.brilho = 70; s.refl = .08f; break;
    }
    case VIDRO: {
      float cort = hash((int)std::floor(p.x * .8f), (int)std::floor(p.y / 2.9f), obj); // cortina em parte das janelas
      V3 in = hex(0x1c3b52); if (cort > .5f) { float dob = .75f + .25f * std::sin(p.x * 30 + p.z * 30); in = mix(hex(0xe6dcc8), hex(0xc9b594), cort) * (.55f * dob); }
      s.alb = in * m.a; s.refl = .40f; s.spec = 1; s.brilho = 160; break;
    }
    case FOLHA: {
      float v = fbm(p.x * 3, p.y * 3, p.z * 3), lv = hash(obj, (int)(uv.y * 3), 6);
      s.alb = mix(m.a, m.b, clampf(v * .8f + lv * .3f)) * (.80f + .32f * suave(.0f, .6f, std::fabs(uv.x - .5f) * 2));
      s.trans = .55f; s.spec = .22f; s.brilho = 22; break;
    }
    case TRONCO: {
      float an = fractf(uv.y / .16f + .10f * fbm(uv.x * 9, uv.y * 3, ho * 9)), fi = fbm(uv.x * 26, uv.y * 5, ho * 40);
      s.alb = mix(hex(0xb79a78), hex(0x6f5137), fi) * mixf(.48f, 1.08f, suave(.0f, .28f, an)); s.spec = .04f; break;
    }
    case METAL: s.alb = m.a * (.9f + .15f * fbm(p.x * 20, p.y * 20, p.z * 20)); s.spec = 1; s.brilho = 60; s.refl = .28f; break;
    case GOMOS: { // guarda-sol
      int g = (int)std::floor(uv.x * 8 + .001f); s.alb = (g & 1 ? m.a : m.b) * (.92f + .12f * fbm(p.x * 30, p.y * 30, p.z * 30)); s.trans = .35f; break;
    }
    case IMAGEM: {
      const Imagem& im = imgs[m.img]; float x = (uv.x / m.esc + .5f) * im.w, y = (.5f - uv.y / m.esc * im.w / im.h) * im.h; s.alb = m.a * (.94f + .1f * fbm(p.x * 14, p.y * 14, p.z * 14));
      if (x > 1 && y > 1 && x < im.w - 2 && y < im.h - 2) { int i = x, j = y; float fx = x - i, fy = y - j; auto A = [&](int a, int b) { return im.em(a, b).a; }; float a = mixf(mixf(A(i, j), A(i + 1, j), fx), mixf(A(i, j + 1), A(i + 1, j + 1), fx), fy); s.alb = mix(s.alb, m.b, a); } s.spec = .1f; break;
    }
    case ASFALTO: s.alb = mix(hex(0x5d5f68), hex(0x45464f), fbm(p.x * 2, p.z * 2)) * (.85f + .3f * hash((int)std::floor(p.x * 60), (int)std::floor(p.z * 60)) * suave(16, 5, dist)); s.spec = .08f; break;
    case GRAMA: s.alb = mix(hex(0x7fb040), hex(0x3f7d2a), fbm(p.x * 5, p.z * 5, p.y * 5)) * (.8f + .4f * fbm(p.x * 40, p.z * 40, p.y * 40, 2)); break;
    case COCO: s.alb = mix(m.a, m.b, fbm(p.x * 12, p.y * 5, p.z * 12) * .9f); s.spec = .35f; s.brilho = 34; break;
    case TECIDO: s.alb = m.a * (.88f + .12f * std::sin(uv.x * 900) * std::sin(uv.y * 900) * suave(6, 3, dist) + .12f * fbm(p.x * 8, p.y * 8, p.z * 8)); s.trans = .2f; break;
    case VELA: { float k = fractf(uv.y * 3); s.alb = (k < .5f ? m.a : m.b) * (.92f + .1f * fbm(p.x * 7, p.y * 7, p.z * 7)); s.trans = .4f; break; }
    case SERRA: s.alb = mix(hex(0x4f8f5a), hex(0x2f6d57), fbm(p.x * .2f, p.y * .5f, p.z * .2f)); break;
    case LADRILHO: {   // ladrilho hidráulico
      float t = .28f * m.esc, a = fractf(p.x / t), b2 = fractf(p.z / t), u = std::fabs(a - .5f), v = std::fabs(b2 - .5f); float r = std::sqrt(u * u + v * v), an = std::atan2(b2 - .5f, a - .5f);
      float flor = r < .30f * (.6f + .4f * std::fabs(std::cos(an * 2))) ? 1.f : 0.f, canto = std::sqrt((.5f - u) * (.5f - u) + (.5f - v) * (.5f - v)) < .20f ? 1.f : 0.f; int par = ((int)std::floor(p.x / t) + (int)std::floor(p.z / t)) & 1;
      s.alb = par ? hex(0xf3e6cd) : hex(0xe9d3ac); s.alb = mix(s.alb, m.a, flor); s.alb = mix(s.alb, m.b, canto); if (r < .06f) s.alb = m.b;
      s.alb = s.alb * mixf(.55f, 1, suave(.485f, .47f, max(u, v))) * (.84f + .24f * fbm(p.x * 3, p.z * 3, 1)) * (.95f + .1f * fbm(p.x * 50, p.z * 50)); s.spec = .3f; s.brilho = 50; s.refl = .05f; break;
    }
    case PIZZA: {
      float r = std::sqrt(uv.x * uv.x + uv.y * uv.y), q = fbm(uv.x * 14, uv.y * 14, 1); s.alb = mix(hex(0xffcf57), hex(0xf0a030), q); s.alb = mix(s.alb, hex(0xc8381c), suave(.60f, .68f, fbm(uv.x * 9, uv.y * 9, 5)) * .8f);
      Celula c = voronoi(uv.x * 7.5f, uv.y * 7.5f, .5f); if (c.f1 < .30f && r < .36f && c.id > .25f) s.alb = mix(hex(0xb42a1c), hex(0xd9503a), fbm(uv.x * 60, uv.y * 60)) * mixf(1, .6f, suave(.22f, .30f, c.f1)); else if (c.id < .2f && c.f1 < .2f) s.alb = hex(0x3a8f3c);
      s.spec = .4f; s.brilho = 30; break;
    }
    case XADREZ: { int a = (int)std::floor(p.x / .11f) & 1, b2 = (int)std::floor(p.z / .11f) & 1; s.alb = a && b2 ? m.a : a || b2 ? mix(m.a, m.b, .5f) : m.b; s.alb = s.alb * (.9f + .1f * fbm(p.x * 90, p.z * 90)); break; }
    case NOTA: { float u = std::fabs(uv.x), v = std::fabs(uv.y); s.alb = mix(m.a, m.b, fbm(uv.x * 60, uv.y * 60)); if (u > .86f || v > .80f) s.alb = hex(0xeaf2df); float r = std::sqrt(uv.x * uv.x * 4 + uv.y * uv.y); if (r < .55f) s.alb = r < .45f ? hex(0xd9ead0) : hex(0x2f6b4a); if (std::fabs(uv.x * 2) < .07f && r < .32f) s.alb = hex(0x2f6b4a); break; }
    case PALHA: s.alb = mix(m.a, m.b, fbm(uv.x * 120, uv.y * 9, ho)); break;
  }
  return s;
}
