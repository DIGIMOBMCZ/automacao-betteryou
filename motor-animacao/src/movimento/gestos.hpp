// Poses e atalhos usados em quase todo plano.
#pragma once
#include "palco.hpp"
// mãos e cotovelos com os braços soltos (D = direita da tela)
const V2 PEND_D{37, 63}, COT_D{41, 90}, PEND_E{-37, 63}, COT_E{-41, 90};
inline PoseNilo parado(Emocao e) { PoseNilo p; p.temChave = false; p.rosto = rosto(e); p.maoD = PEND_D; p.cotD = COT_D; p.maoE = PEND_E; p.cotE = COT_E; p.cabeca = 0; p.corpo = 0; return p; }
inline float ate(float t, float a, float b) { return suave(a, b, t); }
inline M34 escala(float x, float y, float z) { return M34{{x, 0, 0}, {0, y, 0}, {0, 0, z}, {}}; }
inline void notaNaMao(Desenho& d, V2 c, float g) {
  T2 t = giro(g, c); Peca& p = d.add(caixa2(c + V2{0, 9}, 7, 13, 1, t), hex(0x8fc49a), 2.6f); p.volume = 1; d.risco(caixa2(c + V2{0, 9}, 5.2f, 11, .6f, t), hex(0xeaf2df)); d.risco(caixa2(c + V2{0, 9}, 4.4f, 10.2f, .5f, t), hex(0x7fb98c)); d.risco(oval(c + V2{0, 10}, 2.9f, 4, t), hex(0xd9ead0)); d.risco(caixa2(c + V2{0, 10}, .5f, 2.4f, .2f, t), hex(0x2f6b4a));
}
inline void mesaPosta(Palco& P, float hx = .78f) { Lugar l(P.c.malha, mover(0, 0, 2.5f)); mesa(P.c.malha, P.M, hx, .42f, .78f); }
inline void mundoCozinha(Palco& P, bool lustre = true) { cozinha(P.c.malha, P.M, P.N, 0, lustre); }
