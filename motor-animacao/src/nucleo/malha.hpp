// Malhas 3D (caixa arredondada, torno, tubo, folha) e BVH.
#pragma once
#include "base.hpp"

struct M34 {
  V3 x{1, 0, 0}, y{0, 1, 0}, z{0, 0, 1}, o{};
  V3 dir(V3 v) const { return x * v.x + y * v.y + z * v.z; }
  V3 pt(V3 v) const { return dir(v) + o; }
  M34 operator*(const M34& b) const { return {dir(b.x), dir(b.y), dir(b.z), pt(b.o)}; }
};
inline M34 mover(float x, float y, float z) { M34 m; m.o = {x, y, z}; return m; }
inline M34 girarY(float g) { float a = g * PI / 180, c = std::cos(a), s = std::sin(a); return {{c, 0, -s}, {0, 1, 0}, {s, 0, c}, {}}; }
inline M34 girarX(float g) { float a = g * PI / 180, c = std::cos(a), s = std::sin(a); return {{1, 0, 0}, {0, c, s}, {0, -s, c}, {}}; }
inline M34 girarZ(float g) { float a = g * PI / 180, c = std::cos(a), s = std::sin(a); return {{c, s, 0}, {-s, c, 0}, {0, 0, 1}, {}}; }

struct Vert { V3 p, n; V2 uv; };
struct Tri { Vert v[3]; int mat, obj; };
struct No { V3 lo; int esq; V3 hi; int n; };  // n>0: folha com triângulos [esq, esq+n)
struct Toque { float t = 1e30f; int tri = -1; float u = 0, v = 0; };

struct Malha {
  std::vector<Tri> tris;
  M34 m;            // transformação corrente
  int mat = 0, obj = 0, proxObj = 1;
  void novoObjeto() { obj = proxObj++; }

  void tri(Vert a, Vert b, Vert c) {
    Tri t; t.mat = mat; t.obj = obj;
    Vert s[3] = {a, b, c};
    for (int i = 0; i < 3; i++) { t.v[i] = s[i]; t.v[i].p = m.pt(s[i].p); t.v[i].n = norm(m.dir(s[i].n)); }
    tris.push_back(t);
  }
  void quad(Vert a, Vert b, Vert c, Vert d) { tri(a, b, c); tri(a, c, d); }
  // Quadrilátero plano com uv em metros
  void placa(V3 a, V3 b, V3 c, V3 d) {
    V3 n = norm(cross(b - a, d - a)); float w = len(b - a), h = len(d - a);
    quad({a, n, {0, 0}}, {b, n, {w, 0}}, {c, n, {w, h}}, {d, n, {0, h}});
  }
  // Caixa com quinas arredondadas; uv em metros, centrado em cada face
  void caixa(V3 c, V3 h, float r = .01f, int seg = 2) {
    r = min(r, min(h.x, min(h.y, h.z)) * .999f);
    float H[3] = {h.x, h.y, h.z}, I[3] = {h.x - r, h.y - r, h.z - r};
    for (int eixo = 0; eixo < 3; eixo++) for (int sg = -1; sg <= 1; sg += 2) {
      int a = (eixo + 1) % 3, b = (eixo + 2) % 3;
      std::vector<float> ga, gb;
      auto grade = [&](std::vector<float>& g, int e) {
        for (int i = 0; i <= seg; i++) g.push_back(-I[e] - r * std::tan(PI / 4 * (1 - (float)i / seg)));
        for (int i = 0; i <= seg; i++) g.push_back(I[e] + r * std::tan(PI / 4 * i / seg));
      };
      grade(ga, a); grade(gb, b);
      auto vert = [&](float u, float v) {
        float q[3]; q[eixo] = sg * H[eixo]; q[a] = u; q[b] = v;
        float in[3], d[3];
        for (int k = 0; k < 3; k++) { in[k] = clampf(q[k], -I[k], I[k]); d[k] = q[k] - in[k]; }
        V3 n = norm({d[0], d[1], d[2]}), p = V3{in[0], in[1], in[2]} + n * r;
        V2 uv = eixo == 0 ? V2{p.z, p.y} : eixo == 1 ? V2{p.x, p.z} : V2{p.x, p.y};
        return Vert{p + c, n, uv};
      };
      for (size_t i = 0; i + 1 < ga.size(); i++) for (size_t j = 0; j + 1 < gb.size(); j++)
        quad(vert(ga[i], gb[j]), vert(ga[i + 1], gb[j]), vert(ga[i + 1], gb[j + 1]), vert(ga[i], gb[j + 1]));
    }
  }
  // Superfície de revolução em torno de Y. perfil: (raio, altura)
  void torno(const std::vector<V2>& perfil, int seg = 24, V3 c = {}, bool liso = true) {
    int n = perfil.size();
    std::vector<V2> nn(n);
    for (int i = 0; i < n; i++) { V2 d = perfil[min(i + 1, n - 1)] - perfil[max(i - 1, 0)]; float l = max(len(d), 1e-6f); nn[i] = {d.y / l, -d.x / l}; }
    float arco = 0;
    for (int i = 0; i + 1 < n; i++) {
      V2 a = perfil[i], b = perfil[i + 1], na = nn[i], nb = nn[i + 1];
      if (!liso) { V2 d = b - a; float l = max(len(d), 1e-6f); na = nb = {d.y / l, -d.x / l}; }
      float s = len(b - a);
      for (int k = 0; k < seg; k++) {
        float t0 = 2 * PI * k / seg, t1 = 2 * PI * (k + 1) / seg;
        auto V = [&](V2 p, V2 q, float t, float v) { return Vert{c + V3{p.x * std::cos(t), p.y, p.x * std::sin(t)}, {q.x * std::cos(t), q.y, q.x * std::sin(t)}, {t / (2 * PI), v}}; };
        quad(V(a, na, t0, arco), V(b, nb, t0, arco + s), V(b, nb, t1, arco + s), V(a, na, t1, arco));
      }
      arco += s;
    }
  }
  void esfera(V3 c, float r, int seg = 16, float achat = 1) {
    std::vector<V2> p;
    for (int i = 0; i <= seg; i++) { float a = -PI / 2 + PI * i / seg; p.push_back({r * std::cos(a), r * achat * std::sin(a)}); }
    torno(p, seg * 2, c);
  }
  void tubo(const std::vector<V3>& c, const std::function<float(float)>& raio, int seg = 10) {
    int n = c.size(); V3 lado{1, 0, 0};
    std::vector<std::vector<Vert>> an(n);
    float arco = 0;
    for (int i = 0; i < n; i++) {
      V3 t = norm(c[min(i + 1, n - 1)] - c[max(i - 1, 0)]);
      V3 b = cross(t, lado); if (len(b) < .1f) b = cross(t, V3{0, 0, 1});
      b = norm(b); lado = norm(cross(b, t));
      if (i) arco += len(c[i] - c[i - 1]);
      float r = raio((float)i / (n - 1));
      for (int k = 0; k <= seg; k++) { float a = 2 * PI * k / seg; V3 d = lado * std::cos(a) + b * std::sin(a); an[i].push_back({c[i] + d * r, d, {(float)k / seg, arco}}); }
    }
    for (int i = 0; i + 1 < n; i++) for (int k = 0; k < seg; k++) quad(an[i][k], an[i + 1][k], an[i + 1][k + 1], an[i][k + 1]);
  }

  // ---- BVH ----
  std::vector<No> nos; std::vector<int> ord;
  struct TR { V3 v0, e1, e2; };
  std::vector<TR> rap;
  void construir() {
    int n = tris.size(); ord.resize(n); std::vector<V3> lo(n), hi(n), ce(n);
    for (int i = 0; i < n; i++) {
      ord[i] = i; V3 a = tris[i].v[0].p, b = tris[i].v[1].p, c = tris[i].v[2].p;
      lo[i] = {min(a.x, min(b.x, c.x)), min(a.y, min(b.y, c.y)), min(a.z, min(b.z, c.z))};
      hi[i] = {max(a.x, max(b.x, c.x)), max(a.y, max(b.y, c.y)), max(a.z, max(b.z, c.z))};
      ce[i] = (lo[i] + hi[i]) * .5f;
    }
    auto cresce = [](V3& l, V3& h, V3 a, V3 b) { l = {min(l.x, a.x), min(l.y, a.y), min(l.z, a.z)}; h = {max(h.x, b.x), max(h.y, b.y), max(h.z, b.z)}; };
    auto area = [](V3 l, V3 h) { V3 d = h - l; return d.x < 0 ? 0.f : d.x * d.y + d.y * d.z + d.z * d.x; };
    auto comp = [](V3 v, int e) { return e == 0 ? v.x : e == 1 ? v.y : v.z; };
    nos.clear(); nos.reserve(2 * n); nos.push_back({});
    std::function<void(int, int, int)> rec = [&](int id, int a, int b) {
      V3 l{1e30f, 1e30f, 1e30f}, h = -l, cl = l, ch = h;
      for (int i = a; i < b; i++) { cresce(l, h, lo[ord[i]], hi[ord[i]]); cresce(cl, ch, ce[ord[i]], ce[ord[i]]); }
      nos[id] = {l, a, h, b - a};
      if (b - a <= 3) return;
      const int B = 16; float melhor = area(l, h) * (b - a); int me = -1, mb = 0;
      for (int e = 0; e < 3; e++) {
        float c0 = comp(cl, e), c1 = comp(ch, e); if (c1 - c0 < 1e-7f) continue;
        struct Cx { V3 l{1e30f, 1e30f, 1e30f}, h{-1e30f, -1e30f, -1e30f}; int n = 0; } bx[B];
        for (int i = a; i < b; i++) { int k = min(B - 1, (int)((comp(ce[ord[i]], e) - c0) / (c1 - c0) * B)); cresce(bx[k].l, bx[k].h, lo[ord[i]], hi[ord[i]]); bx[k].n++; }
        float cd[B]; Cx r; for (int k = B - 1; k > 0; k--) { cresce(r.l, r.h, bx[k].l, bx[k].h); r.n += bx[k].n; cd[k] = area(r.l, r.h) * r.n; }
        Cx q; for (int k = 0; k < B - 1; k++) { cresce(q.l, q.h, bx[k].l, bx[k].h); q.n += bx[k].n; float c = area(q.l, q.h) * q.n + cd[k + 1] + area(l, h) * .5f; if (q.n && q.n < b - a && c < melhor) melhor = c, me = e, mb = k; }
      }
      if (me < 0) { if (b - a <= 12) return; me = 0; }
      float c0 = comp(cl, me), c1 = comp(ch, me);
      int mid = std::partition(ord.begin() + a, ord.begin() + b, [&](int i) { return min(B - 1, (int)((comp(ce[i], me) - c0) / max(1e-9f, c1 - c0) * B)) <= mb; }) - ord.begin();
      if (mid == a || mid == b) mid = (a + b) / 2;
      int e = nos.size(); nos.push_back({}); nos.push_back({}); nos[id].esq = e; nos[id].n = 0;
      rec(e, a, mid); rec(e + 1, mid, b);
    };
    if (n) rec(0, 0, n);
    rap.resize(n);
    for (int i = 0; i < n; i++) { auto& t = tris[ord[i]]; rap[i] = {t.v[0].p, t.v[1].p - t.v[0].p, t.v[2].p - t.v[0].p}; }
  }
  template <bool SOMBRA> bool raio(V3 o, V3 d, Toque& h) const {
    if (tris.empty()) return false;
    V3 inv{1 / (std::fabs(d.x) < 1e-9f ? 1e-9f : d.x), 1 / (std::fabs(d.y) < 1e-9f ? 1e-9f : d.y), 1 / (std::fabs(d.z) < 1e-9f ? 1e-9f : d.z)};
    auto cx = [&](const No& n) {
      float ax = (n.lo.x - o.x) * inv.x, bx = (n.hi.x - o.x) * inv.x, ay = (n.lo.y - o.y) * inv.y, by = (n.hi.y - o.y) * inv.y, az = (n.lo.z - o.z) * inv.z, bz = (n.hi.z - o.z) * inv.z;
      float t0 = max(max(min(ax, bx), min(ay, by)), max(min(az, bz), 0.f)), t1 = min(min(max(ax, bx), max(ay, by)), min(max(az, bz), h.t));
      return t0 <= t1 ? t0 : 1e30f;
    };
    int pilha[64], sp = 0, id = 0; bool ok = false;
    if (cx(nos[0]) > 1e29f) return false;
    for (;;) {
      const No& n = nos[id];
      if (n.n) {
        for (int i = n.esq; i < n.esq + n.n; i++) {
          const TR& t = rap[i]; V3 p = cross(d, t.e2); float det = dot(t.e1, p);
          if (std::fabs(det) < 1e-12f) continue;
          float id_ = 1 / det; V3 s = o - t.v0; float u = dot(s, p) * id_; if (u < 0 || u > 1) continue;
          V3 q = cross(s, t.e1); float v = dot(d, q) * id_; if (v < 0 || u + v > 1) continue;
          float tt = dot(t.e2, q) * id_;
          if (tt > 1e-4f && tt < h.t) { h = {tt, ord[i], u, v}; ok = true; if (SOMBRA) return true; }
        }
      } else {
        float a = cx(nos[n.esq]), b = cx(nos[n.esq + 1]); int p = n.esq, q = n.esq + 1;
        if (b < a) std::swap(a, b), std::swap(p, q);
        if (a < 1e29f) { if (b < 1e29f) pilha[sp++] = q; id = p; continue; }
      }
      if (!sp) break;
      id = pilha[--sp];
    }
    return ok;
  }
};
