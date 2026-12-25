// Modelo: troque por seus planos. Um add() por plano, na ordem, preso ao tempo das palavras.
#pragma once
#include "../../src/movimento/gestos.hpp"

inline std::vector<Plano> planos(const Tempos& T) {
  std::vector<Plano> v; auto add = [&](float i, std::function<void(Palco&)> m, std::function<void(Palco&, float, float)> q) { v.push_back({i, m, q}); };
  const Visual heroi = lia();

  // 1. Já pagou aluguel hoje?
  add(0, [](Palco& P) { rua(P.c.malha, P.M, P.N); P.escreve(P.N.aluguel, "ALUGUEL"); },   // cenário parado: montado uma vez
      [=](Palco& P, float t, float D) {   // t = segundos dentro do plano; D = duração dele
        float u = disparaEDeriva(t, D); P.cam = misto({{0, 1.10f, -.55f}, 0, 1, 55}, {{.03f, 1.25f, .10f}, 0, -1.5f, 55}, .55f * u + .45f * t / D);
        Pose p = parado(DESCONFIADO); P.vida(p); p.rosto.olhar = {1.7f, .6f}; p.cabeca = -5; p.maoE = {-27, 72}; p.cotE = {-47, 91}; P.ator(pessoa(heroi, p), {-.42f, 0, 3.2f});
        Lugar l(P.c.movel, mover(.48f, 0, 3.25f) * escala(.82f, 1, 1)); placaAluguel(P.c.movel, P.M, P.N, 1.15f + .30f * mola(t - .15f), 4 * std::sin(t * 8));   // o que se mexe vai em P.c.movel
      });

  // 2. A Lia fez a conta
  add(T.c[1].i, [](Palco& P) { mundoCozinha(P, false); mesaPosta(P); P.escreveImg(P.N.telas[0], "30%"); },
      [=](Palco& P, float t, float D) {
        const float B = .22f; float q = t - B, u = disparaEDeriva(t, D); P.cam = misto({{.02f, 1.56f, -.35f}, 0, -5, 55}, {{0, 1.54f, .10f}, 0, -5.8f, 55}, .5f * u + .5f * t / D); P.cam.pitch += impacto(q, 1.6f); P.c.mats[P.N.tela].img = P.N.telas[0];
        Pose p = parado(FELIZ); P.vida(p); p.cabeca = -6; p.rosto.olhar = {1.7f, -.4f}; p.maoE = {-22, 110}; p.cotE = {-44, 94}; p.maoD = {18, 108}; p.cotD = {42, 92}; P.ator(pessoa(heroi, p), {-.44f, 0, 3.28f});
        float y = q < 0 ? .78f + 1.8f * (1 - (t / B) * (t / B)) : .78f; { Lugar l(P.c.movel, mover(.38f, y, 2.42f) * girarY(-7)); calculadora(P.c.movel, P.N); }
      });

  // 3. Me chama no direct
  add(T.c[2].i, [](Palco& P) { orla(P.c, P.M, false); },
      [=](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D), h = mola(t - .12f); P.cam = misto({{.25f, 1.10f, .30f}, -3, 1.5f, 55}, {{0, 1.18f, -.20f}, 0, 1.6f, 55}, .5f * u + .5f * t / D);
        Pose p = parado(FELIZ); p.temChave = true; P.vida(p); p.maoD = mix(V2{44, 88}, V2{52, 141}, h); p.cotD = mix(V2{47, 100}, V2{45, 104}, h); p.chave = -13 + 7 * std::sin(t * 8); P.ator(pessoa(heroi, p), {0, 0, 3.25f});
      });
  return v;
}
