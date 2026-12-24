// Céu com cúmulos volumétricos, calculado uma vez por cenário em um painel (azimute x elevação).
#pragma once
#include "base.hpp"

struct Ceu {
  int w = 900, h = 900;
  float az0 = -.75f, az1 = .75f, el0 = -.03f, el1 = 1.1f;
  V3 sol; std::vector<V3> px;
  V3 zenite = hex(0x1f6fd0), meio = hex(0x4f9fe8), horizonte = hex(0xcfe9f5);

  V3 fundo(float el) const {
    float e = clampf(el, 0, 1.2f);
    V3 c = mix(horizonte, meio, suave(0, .22f, e));
    return mix(c, zenite, suave(.15f, .75f, e));
  }
  struct Puff { V3 c; float r; };
  struct Nuvem { std::vector<Puff> p; V3 lo, hi; float base; int sem; };
  std::vector<Nuvem> nuvens;
  // x,y em décimos de radiano; larg/alt = tamanho
  void nuvem(float x, float y, float larg, float alt, int sem) {
    Nuvem n; n.base = y; n.sem = sem; n.lo = {1e9f, 1e9f, 1e9f}; n.hi = -n.lo;
    int q = 16 + int(larg * 12);
    for (int i = 0; i < q; i++) {
      float u = hash(i, sem, 1) * 2 - 1, perfil = std::pow(1 - std::fabs(u), .65f) * (.65f + .5f * hash(int((u + 1) * 3), sem, 5));
      float r = (.16f + .24f * hash(i, sem, 2)) * alt * (.55f + .6f * perfil);
      V3 c{x + u * larg, y + r * .35f + perfil * alt * hash(i, sem, 3), (hash(i, sem, 4) - .5f) * larg * .7f};
      n.p.push_back({c, r});
      n.lo = {min(n.lo.x, c.x - r * 1.5f), min(n.lo.y, c.y - r * 1.5f), min(n.lo.z, c.z - r * 1.5f)};
      n.hi = {max(n.hi.x, c.x + r * 1.5f), max(n.hi.y, c.y + r * 1.5f), max(n.hi.z, c.z + r * 1.5f)};
    }
    nuvens.push_back(n);
  }
  float dens(const Nuvem& n, V3 p, int oit) const {
    float d = -1; for (auto& q : n.p) { V3 v = p - q.c; float k = 1 - len(v) / q.r; if (k > d) d = k; }
    if (d < -.55f) return 0;
    float e = 0, a = .62f, f = 3.2f;   // erosão em "couve-flor"
    for (int i = 0; i < oit; i++) { e += a * (std::fabs(ruido(p.x * f, p.y * f, p.z * f + n.sem) * 2 - 1)); a *= .52f; f *= 2.15f; }
    d = d + .30f - e * .72f;
    d *= suave(n.base - .06f, n.base + .10f, p.y + .05f * ruido(p.x * 5, p.z * 5, 3));
    return clampf(d * 5.5f);
  }
  void calcular() {
    px.assign(w * h, {});
    V3 L = norm({sol.x, sol.y, sol.z * .8f});
    paralelo(h, [&](int j) {
      for (int i = 0; i < w; i++) {
        float az = mixf(az0, az1, (i + .5f) / w), el = mixf(el0, el1, (j + .5f) / h);
        V3 c = fundo(el); float X = az * 10, Y = el * 10, T = 1; V3 S{};
        for (auto& n : nuvens) {
          if (X < n.lo.x || X > n.hi.x || Y < n.lo.y || Y > n.hi.y) continue;
          float dz = (n.hi.z - n.lo.z) / 56, z = n.lo.z + dz * .5f;
          for (; z < n.hi.z && T > .015f; z += dz) {
            V3 p{X, Y, z}; float d = dens(n, p, 5); if (d <= .002f) continue;
            float tau = 0, st = .075f; V3 q = p; for (int k = 0; k < 6; k++) { q += L * st; tau += dens(n, q, 2) * st; st *= 1.45f; }
            float luz = .72f * std::exp(-tau * 7.5f) + .28f * std::exp(-tau * 1.6f);
            float alt = clampf((Y - n.base) / max(.3f, n.hi.y - n.base));
            V3 amb = mix(hex(0x8fb0d8), hex(0xcfe2f6), alt);
            V3 cor = amb * .74f + V3{1.05f, .99f, .90f} * (luz * .95f);
            float a = 1 - std::exp(-d * dz * 26);
            S += cor * (a * T); T *= 1 - a;
          }
        }
        V3 nv = S; float hz = suave(.16f, .0f, el);   // névoa junto ao horizonte
        px[j * w + i] = mix(nv + c * T, horizonte, hz * .55f);
      }
    });
  }
  V3 cor(V3 d) const {
    float az = std::atan2(d.x, d.z), el = std::asin(clampf(d.y, -1, 1));
    if (az < az0 || az > az1 || el < el0 || el > el1) return fundo(std::fabs(el));
    float x = clampf((az - az0) / (az1 - az0) * w - .5f, 0, w - 1.001f), y = clampf((el - el0) / (el1 - el0) * h - .5f, 0, h - 1.001f);
    int i = x, j = y; float fx = x - i, fy = y - j;
    return mix(mix(px[j * w + i], px[j * w + i + 1], fx), mix(px[(j + 1) * w + i], px[(j + 1) * w + i + 1], fx), fy);
  }
};
