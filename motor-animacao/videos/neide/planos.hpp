// "Cadê a banca da Neide?": 6 planos presos ao tempo das palavras.
#pragma once
#include <memory>
#include "../../src/movimento/gestos.hpp"
#include "../../biblioteca/cenarios/feira.hpp"

inline std::vector<Plano> planos(const Tempos& T) {
  std::vector<Plano> v; auto add = [&](float i, std::function<void(Palco&)> m, std::function<void(Palco&, float, float)> q) { v.push_back({i, m, q}); };
  const Visual eu = neide(); auto F = std::make_shared<MatsFeira>();
  auto monta = [F](Epoca e, bool banca = true) { return [F, e, banca](Palco& P) { *F = criarMatsFeira(P.c, P.f); esquina(P.c.malha, P.M, P.N, *F, e); if (e == PREDIO && banca) { Lugar l(P.c.malha, mover(-.78f, 0, 3.95f)); bancaFeira(P.c.malha, P.M, *F); } }; };

  // 1. Cadê a banca da Neide? (ela procura; o tapume está bem atrás)
  add(0, [=](Palco& P) { monta(OBRA)(P); Lugar l(P.c.malha, mover(.62f, 0, 3.15f) * girarY(-12)); caixoteFrutas(P.c.malha, P.M, F->manga, .26f, .19f, 4, 3, .056f, 3, 1.38f); },
      [=](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D); P.cam = misto({{.10f, 1.05f, -.90f}, 1, .5f, 55}, {{.06f, 1.24f, .02f}, 1, -.5f, 55}, .55f * u + .45f * t / D);
        float s = std::sin(t * 5.2f + .6f); Pose p = parado(TRISTE); P.vida(p, .6f); p.rosto.olhar = {2.4f * s, .2f}; p.cabeca = -5 * s; p.corpo = -1.5f * s; p.maoD = {30, 163}; p.cotD = {55, 131}; p.maoE = {-27, 72}; p.cotE = {-47, 91};
        P.ator(pessoa(eu, p), {-.30f, 0, 3.2f});
      });

  // 2. Vinte anos no mesmo ponto (lembrança da banca cheia)
  add(T.c[1].i, [=](Palco& P) { monta(FEIRA)(P); Lugar l(P.c.malha, mover(0, 0, 3.15f)); bancaFeira(P.c.malha, P.M, *F); },
      [=](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D); P.cam = misto({{-.75f, 1.35f, .10f}, 12, .5f, 55}, {{.30f, 1.42f, -1.25f}, -3.5f, 1.5f, 55}, .55f * u + .45f * t / D);
        float h = mola(t - .10f); Pose p = parado(FELIZ); P.vida(p); p.cabeca = 4 * std::sin(t * 6); p.rosto.olhar = {1.2f, .8f}; p.maoD = mix(V2{40, 110}, V2{50, 154}, h); p.cotD = mix(V2{47, 100}, V2{48, 112}, h); p.maoE = {-34, 100}; p.cotE = {-48, 100};
        Desenho d = pessoa(eu, p); mangaNaMao(d, p.maoD + V2{0, 13}, 10 * std::sin(t * 7), 1.15f); P.ator(d, {0, .04f * std::fabs(std::sin(t * 6)), 3.72f});
        P.selo("20 ANOS", {610, -448}, 92, hex(0xf6bd27), -3, mola(t - .06f));
      });

  // 3. e o ponto virou prédio!
  const float tV = T.w(3, 4) - T.c[2].i;
  add(T.c[2].i, [=](Palco& P) { monta(OBRA)(P); },
      [=](Palco& P, float t, float D) {
        float q = t - tV, u = disparaEDeriva(t, D), h = mola(q); P.cam = misto({{.10f, .62f, .45f}, 0, 12, 55}, {{.02f, .50f, .10f}, 0, 16.5f, 55}, .4f * u + .6f * t / D); P.cam.pitch += impacto(q - .10f, 1.8f); P.cam.o.x += impacto(q - .10f, .03f);
        float su = q > 0 ? std::exp(-q * 3.f) : 0, pu = q > 0 ? std::sin(PI * clampf(q / .32f)) : 0; Pose p = parado(q > 0 ? ASSUSTADO : DESCONFIADO); if (q <= 0) p.rosto.boca = TRISTE; P.vida(p, 1.5f); p.rosto.olhar = q > 0 ? V2{2.3f, 2.4f} : V2{1.6f, .3f}; p.cabeca = q > 0 ? -7 - 4 * su : -3 + 3 * std::sin(t * 6);
        float k = suave(0, .12f, q); p.maoD = mix(PEND_D, V2{38, 158}, k); p.cotD = mix(COT_D, V2{57, 126}, k); p.maoE = mix(PEND_E, V2{-40, 158}, k); p.cotE = mix(COT_E, V2{-58, 126}, k); P.ator(pessoa(eu, p), {-.22f, .12f * pu, 3.0f}, .3f, 0, {1 - .04f * pu, 1 + .06f * pu});
        if (h > .02f) { Malha& b = P.c.movel; { Lugar l(b, mover(-1.5f, 0, 10.6f) * escala(.62f, .62f * h, .62f)); predio(b, P.M, 8.6f, 8, 3, 1, P.M.reboco, P.M.azul, false); } }
      });

  // 4a. Oxe! Agora a freguesia (rosto: a ideia chega)
  const float tA = T.w(4, 2) - T.c[3].i;
  add(T.c[3].i, [=](Palco& P) { *F = criarMatsFeira(P.c, P.f); esquina(P.c.malha, P.M, P.N, *F, OBRA, false); Lugar l(P.c.malha, mover(-1.5f, 0, 10.6f) * escala(.62f, .62f, .62f)); predio(P.c.malha, P.M, 8.6f, 8, 3, 1, P.M.reboco, P.M.azul, false); },
      [=](Palco& P, float t, float D) {
        float q = t - tA, u = disparaEDeriva(t, D), h = mola(q); P.cam = misto({{-.06f, 1.38f, .90f}, 1, -3.6f, 55}, {{.02f, 1.36f, 1.36f}, 0, -4.6f, 55}, .5f * u + .5f * t / D);
        Pose p = parado(q > 0 ? FELIZ : BRAVO); P.vida(p); p.rosto.sobrAnt = BRAVO; p.rosto.mist = suave(0, .15f, q); p.rosto.olhar = q > 0 ? V2{-1.2f, 1.6f} : V2{1.6f, 2.0f}; p.cabeca = q > 0 ? 5 * h : -6 + 2 * std::sin(t * 9); float k = clampf(q / .12f);
        p.aponta = q > 0; p.maoE = mix(V2{-27, 72}, V2{-49, 134}, max(k, 0.f) * (.9f + .1f * h)); p.cotE = mix(V2{-47, 91}, V2{-46, 98}, k); p.maoD = {27, 72}; p.cotD = {47, 91}; float pu = q > 0 ? std::sin(PI * clampf(q / .3f)) : 0; P.ator(pessoa(eu, p), {.09f, .05f * pu, 3.05f}, .3f, 0, {1 - .02f * pu, 1 + .03f * pu});
      });

  // 4b. mora em cima (a freguesa desce o cesto da varanda)
  add(T.w(4, 5), monta(PREDIO),
      [=](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D); P.cam = misto({{0, 1.10f, -.7f}, 0, 14, 55}, {{.10f, 1.35f, -1.7f}, 0, 12.5f, 55}, .6f * u + .4f * t / D);
        Pose c = parado(FELIZ); P.vida(c, 1.2f); c.cabeca = 5; c.rosto.olhar = {-1.2f, -2.2f}; float r = std::sin(t * 11); c.maoD = {14, 108 + 5 * r}; c.cotD = {42, 92}; c.maoE = {-20, 106 - 5 * r}; c.cotE = {-44, 92}; P.ator(pessoa(donaCida(), c), {1.22f, 4.24f, 5.65f});
        Pose p = parado(FELIZ); P.vida(p); p.rosto.olhar = {2.0f, 2.2f}; p.cabeca = -6; p.maoD = {60, 112 + 5 * std::sin(t * 10)}; p.cotD = {44, 84}; p.maoE = {-27, 72}; p.cotE = {-47, 91}; Desenho d = pessoa(eu, p); mangaNaMao(d, p.maoD + V2{0, 13}, 8 * std::sin(t * 7), 1.1f); P.ator(d, {.14f, 0, 3.15f});
        float y = mixf(3.3f, 1.75f, suave(0, D, t)); Lugar l(P.c.movel, mover(1.17f, 5.04f, 5.08f) * girarZ(3 * std::sin(t * 6)) * mover(0, y - 5.04f, 0)); cestoNaCorda(P.c.movel, P.M, *F, 5.04f - y, false);
      });

  // 5. Sobe a manga!
  add(T.c[4].i, monta(PREDIO),
      [=](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D), s = suave(.05f, D, t); P.cam = misto({{.20f, 1.00f, .55f}, 0, 21.2f, 55}, {{.14f, 1.10f, .10f}, 0, 22, 55}, .25f * u + .75f * s);
        Pose c = parado(FELIZ); P.vida(c, 1.2f); c.cabeca = 5; c.rosto.olhar = {-1.4f, -2.2f}; float r = std::sin(t * 13); c.maoD = {14, 108 + 6 * r}; c.cotD = {42, 92}; c.maoE = {-20, 106 - 6 * r}; c.cotE = {-44, 92}; P.ator(pessoa(donaCida(), c), {.88f, 4.64f, 6.0f});
        float w = std::sin(t * 13), pu = std::fabs(std::sin(t * 6.5f)); Pose p = parado(FELIZ); P.vida(p, 1.4f); p.cabeca = -7; p.rosto.olhar = {2.2f, mixf(.2f, 2.3f, s)}; p.maoD = {52, 158 + 7 * w}; p.cotD = {54, 114}; p.maoE = {-52, 158 - 7 * w}; p.cotE = {-54, 114}; p.rosto.abre = 1 + .12f * std::sin(t * 20); P.ator(pessoa(eu, p), {-.20f, .07f * pu, 3.2f}, .3f, 0, {1 - .02f * pu, 1 + .03f * pu});
        float y = mixf(1.25f, 3.75f, s); Lugar l(P.c.movel, mover(.80f, 5.04f, 5.08f) * girarX(16 * (1 - s)) * girarZ(3 * std::sin(t * 8)) * mover(0, y - 5.04f, 0)); cestoNaCorda(P.c.movel, P.M, *F, 5.04f - y, true);
      });
  return v;
}
