// Matemática, ruído e paralelismo.
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <string>
#include <thread>
#include <vector>
using std::max; using std::min;
constexpr float PI = 3.14159265f;

struct V2 { float x = 0, y = 0; };
inline V2 operator+(V2 a, V2 b) { return {a.x + b.x, a.y + b.y}; }
inline V2 operator-(V2 a, V2 b) { return {a.x - b.x, a.y - b.y}; }
inline V2 operator*(V2 a, float s) { return {a.x * s, a.y * s}; }
inline float dot(V2 a, V2 b) { return a.x * b.x + a.y * b.y; }
inline float len(V2 a) { return std::sqrt(dot(a, a)); }

struct V3 { float x = 0, y = 0, z = 0; };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator-(V3 a) { return {-a.x, -a.y, -a.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline V3 operator*(V3 a, V3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline V3& operator+=(V3& a, V3 b) { a = a + b; return a; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float len(V3 a) { return std::sqrt(dot(a, a)); }
inline V3 norm(V3 a) { float l = len(a); return l > 1e-12f ? a * (1 / l) : V3{0, 1, 0}; }

inline float clampf(float x, float a = 0, float b = 1) { return x < a ? a : x > b ? b : x; }
inline float mixf(float a, float b, float t) { return a + (b - a) * t; }
inline V3 mix(V3 a, V3 b, float t) { return a + (b - a) * t; }
inline V2 mix(V2 a, V2 b, float t) { return a + (b - a) * t; }
inline float suave(float a, float b, float x) { x = clampf((x - a) / (b - a)); return x * x * (3 - 2 * x); }
inline float fractf(float x) { return x - std::floor(x); }

// Cor: entra em sRGB (hex), trabalha em linear.
inline float s2l(float c) { return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f); }
inline float l2s(float c) { return c <= 0.0031308f ? c * 12.92f : 1.055f * std::pow(c, 1 / 2.4f) - 0.055f; }
inline V3 hex(uint32_t h) { return {s2l((h >> 16 & 255) / 255.f), s2l((h >> 8 & 255) / 255.f), s2l((h & 255) / 255.f)}; }

// Ruído preso à posição no mundo: nunca depende do número do quadro.
inline uint32_t mistura(uint32_t h) { h ^= h >> 16; h *= 0x7feb352dU; h ^= h >> 15; h *= 0x846ca68bU; h ^= h >> 16; return h; }
inline float hash(int x, int y = 0, int z = 0) { return (mistura(x * 73856093U ^ mistura(y * 19349663U ^ mistura(z * 83492791U + 17U))) & 0xffffff) / 16777216.f; }
inline float ruido(float x, float y, float z = 0) {
  int ix = (int)std::floor(x), iy = (int)std::floor(y), iz = (int)std::floor(z);
  float fx = x - ix, fy = y - iy, fz = z - iz;
  fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy); fz = fz * fz * (3 - 2 * fz);
  auto L = [&](int k) {
    return mixf(mixf(hash(ix, iy, iz + k), hash(ix + 1, iy, iz + k), fx), mixf(hash(ix, iy + 1, iz + k), hash(ix + 1, iy + 1, iz + k), fx), fy);
  };
  return mixf(L(0), L(1), fz);
}
inline float fbm(float x, float y, float z = 0, int o = 4) {
  float s = 0, a = .5f, n = 0;
  for (int i = 0; i < o; i++) { s += a * ruido(x, y, z); n += a; a *= .5f; x = x * 2.03f + 7.1f; y = y * 2.03f + 3.7f; z = z * 2.03f + 1.3f; }
  return s / n;
}
struct Celula { float f1, f2; V2 centro; float id; };
inline Celula voronoi(float x, float y, float jit = .8f) {
  int ix = (int)std::floor(x), iy = (int)std::floor(y);
  Celula c{9, 9, {}, 0};
  for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) {
    float px = ix + i + .5f + jit * (hash(ix + i, iy + j, 1) - .5f), py = iy + j + .5f + jit * (hash(ix + i, iy + j, 2) - .5f);
    float d = std::sqrt((px - x) * (px - x) + (py - y) * (py - y));
    if (d < c.f1) { c.f2 = c.f1; c.f1 = d; c.centro = {px, py}; c.id = hash(ix + i, iy + j, 3); } else if (d < c.f2) c.f2 = d;
  }
  return c;
}

// Usa todos os núcleos, linha a linha.
inline void paralelo(int n, const std::function<void(int)>& f) {
  int nt = max(1u, std::thread::hardware_concurrency());
  std::atomic<int> i{0};
  std::vector<std::thread> v;
  for (int k = 0; k < nt; k++) v.emplace_back([&] { for (int j; (j = i++) < n;) f(j); });
  for (auto& t : v) t.join();
}

struct RGBA { float r = 0, g = 0, b = 0, a = 0; };  // alfa pré-multiplicado
struct Imagem {
  int w = 0, h = 0;
  std::vector<RGBA> p;
  Imagem() = default;
  Imagem(int w, int h) : w(w), h(h), p((size_t)w * h) {}
  RGBA& em(int x, int y) { return p[(size_t)y * w + x]; }
  const RGBA& em(int x, int y) const { return p[(size_t)y * w + x]; }
};
inline void sobre(RGBA& d, V3 c, float a) {
  float k = 1 - a;
  d = {c.x * a + d.r * k, c.y * a + d.g * k, c.z * a + d.b * k, a + d.a * k};
}
