// Curvas de movimento nomeadas (item 9 do prompt).
#pragma once
#include "../nucleo/base.hpp"
inline float disparaEDeriva(float t, float T) { float x = t / .35f; return .85f * (x < 1 ? 1 - std::pow(2.f, -10 * x) : 1) + .15f * t / T; }
inline float mola(float t) { return t <= 0 ? 0 : 1 - std::exp(-8.1f * t) * (std::cos(16.1f * t) + .504f * std::sin(16.1f * t)); }
inline float impacto(float t, float A) { return t < 0 ? 0 : A * std::exp(-9 * t) * std::sin(2 * PI * 8 * t); }
