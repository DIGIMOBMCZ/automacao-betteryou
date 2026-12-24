// "Do aluguel à chave na mão": os planos, na ordem, presos ao tempo das palavras.
#pragma once
#include "../../src/movimento/palco.hpp"

namespace piloto {
const V2 PEND_D{37, 63}, COT_D{41, 90}, PEND_E{-37, 63}, COT_E{-41, 90};
inline PoseNilo parado(Emocao e) { PoseNilo p; p.temChave = false; p.rosto = rosto(e); p.maoD = PEND_D; p.cotD = COT_D; p.maoE = PEND_E; p.cotE = COT_E; p.cabeca = 0; p.corpo = 0; return p; }
inline float ate(float t, float a, float b) { return suave(a, b, t); }
inline M34 escala(float x, float y, float z) { return M34{{x, 0, 0}, {0, y, 0}, {0, 0, z}, {}}; }
inline void notaNaMao(Desenho& d, V2 c, float g) {
  T2 t = giro(g, c); Peca& p = d.add(caixa2(c + V2{0, 9}, 7, 13, 1, t), hex(0x8fc49a), 2.6f); p.volume = 1; d.risco(caixa2(c + V2{0, 9}, 5.2f, 11, .6f, t), hex(0xeaf2df)); d.risco(caixa2(c + V2{0, 9}, 4.4f, 10.2f, .5f, t), hex(0x7fb98c)); d.risco(oval(c + V2{0, 10}, 2.9f, 4, t), hex(0xd9ead0)); d.risco(caixa2(c + V2{0, 10}, .5f, 2.4f, .2f, t), hex(0x2f6b4a));
}
inline void mesaPosta(Palco& P, float hx = .78f) { Lugar l(P.c.malha, mover(0, 0, 2.5f)); mesa(P.c.malha, P.M, hx, .42f, .78f); }
inline void mundoCozinha(Palco& P) { cozinha(P.c.malha, P.M, P.N, 0); }

inline std::vector<Plano> lista(const Tempos& T) {
  std::vector<Plano> v; auto add = [&](float i, std::function<void(Palco&)> m, std::function<void(Palco&, float, float)> q) { v.push_back({i, m, q}); };

  // 1. Conta notas amassadas
  add(0, [](Palco& P) { mundoCozinha(P); mesaPosta(P); Malha& b = P.c.malha; for (int i = 0; i < 9; i++) { Lugar l(b, mover(-.55f + .135f * i, .782f + .012f * (i % 3), 2.32f + .20f * hash(i, 7)) * girarY(70 * hash(i, 3) - 35)); nota(b, P.N, .9f + hash(i, 5), i); } { Lugar l(b, mover(.60f, .78f, 2.62f)); xicara(b, P.M); } { Lugar l(b, mover(-.60f, .78f, 2.66f)); pilha(b, P.N, 5, .05f, 2); } },
      [](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D); P.cam = misto({{-.10f, 1.72f, 1.15f}, 2, -15, 55}, {{0, 1.60f, .42f}, 0, -9.5f, 55}, u);
        PoseNilo p = parado(DESCONFIADO); P.vida(p); float c = fractf(t * 2.6f), s = std::sin(PI * c); p.cabeca = -5 + 2 * std::sin(t * 5); p.rosto.olhar = {-1.0f + 1.6f * s, -1.7f}; p.maoE = {-13, 112}; p.cotE = {-40, 92}; p.maoD = {-2 + 24 * suave(0, .7f, c), 114 + 9 * s}; p.cotD = {41, 92};
        Desenho d = nilo(p); std::vector<Peca> salvo; for (int i = 0; i < 3; i++) notaNaMao(d, p.maoE + V2{-1, 3}, 24 - i * 17); if (c < .75f) notaNaMao(d, p.maoD + V2{-1, 3}, -14); P.ator(d, {0, 0, 3.12f});
        Malha& b = P.c.movel; float q = t * 1.5f; if (q < 1.2f) { float y = q < .45f ? 1.75f - 4.79f * q * q : .80f + .16f * std::fabs(std::sin((q - .45f) * 9)) * std::exp(-(q - .45f) * 4); Lugar l(b, mover(.30f + .05f * q, y, 2.24f) * girarY(q * 300) * girarX(q < .9f ? q * 700 : 0)); moeda(b, P.N, .055f); } else { Lugar l(b, mover(.36f, .782f, 2.24f)); moeda(b, P.N, .055f); }
      });

  // 2. Onze anos voam
  add(T.c[1].i, [](Palco& P) { mundoCozinha(P); },
      [](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D), y = mixf(17, -13, .35f * u + .65f * t / D), a = y * PI / 180, R = mixf(3.5f, 3.0f, u); P.cam = {{-std::sin(a) * R, 1.25f, 3.1f - std::cos(a) * R}, y, -1.5f, 55};
        PoseNilo p = parado(TRISTE); P.vida(p); p.corpo = 2 * std::sin(t * 3); p.cabeca = 9 * std::sin(t * 4.4f); p.rosto.olhar = {2 * std::sin(t * 4.4f), .8f}; p.maoD = {38 + 3 * std::sin(t * 7), 84}; p.cotD = {44, 100}; p.maoE = {-38 + 3 * std::sin(t * 7 + 1), 84}; p.cotE = {-44, 100}; P.ator(nilo(p), {0, 0, 3.1f});
        Malha& b = P.c.movel; for (int i = 0; i < 20; i++) { float g = i * 2.399963f + t * 4.2f, r = .78f + .45f * hash(i, 2), h = fractf(i * .377f + t * .55f), k = suave(0, .22f, t - i * .012f); Lugar l(b, mover(r * std::sin(g), .15f + 2.1f * h, 3.1f - r * std::cos(g)) * girarY(18 * std::sin(t * 6 + i)) * girarX(26 * std::sin(t * 7 + i * 2)) * girarZ(40 * (hash(i, 4) - .5f) + 20 * std::sin(t * 5 + i)) * escala(k, k, k)); b.novoObjeto(); b.mat = P.N.calend[i % 6]; retangulo(b, 0, 0, 0, .15f, .18f, 1); }
      });

  // 3. O prédio cresce do dinheiro dele
  add(T.c[2].i, [](Palco& P) { mundoCozinha(P); mesaPosta(P); },
      [](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D); P.cam = misto({{.10f, 1.02f, .55f}, 0, 3, 55}, {{-.02f, 1.62f, .02f}, 0, -5, 55}, .5f * u + .5f * t / D); float h = mola(t - .12f);
        PoseNilo p = parado(FELIZ); P.vida(p); p.cabeca = -6; p.rosto.olhar = {1.6f, 1.2f * clampf(h)}; p.maoE = {-30, 122 + 6 * h}; p.cotE = {-46, 98}; p.maoD = {16, 104}; p.cotD = {43, 90}; P.ator(nilo(p), {-.40f, 0, 3.15f}, .3f, 0, {1 - .03f * (h - 1), 1 + .04f * (h - 1)});
        Malha& b = P.c.movel; for (int k = 0; k < 9; k++) { float g = k * .7f, r = .36f + .03f * (k & 1); Lugar l(b, mover(.32f + r * std::cos(g), .782f, 2.45f + .70f * r * std::sin(g))); pilha(b, P.N, 2 + (int)(min(1.f, t / .5f) * (3 + 7 * hash(k, 9))), .055f, k, .016f); }
        { Lugar l(b, mover(.32f, .785f, 2.36f) * escala(.036f, .040f * max(.04f, h), .030f) * mover(-7.5f, 0, 0)); predio(b, P.M, 15, 10, 5, 1, P.M.reboco, P.M.azul, false); }
      });

  // 4. Só que era o do dono
  add(T.c[3].i, [](Palco& P) { orla(P.c, P.M, false); terraco(P.c.malha, P.M, P.N, 5); { Lugar l(P.c.malha, mover(.95f, 5, -1.0f)); vasoEspada(P.c.malha, P.M, 3); } },
      [](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D); P.cam = misto({{-.42f, 6.35f, -3.3f}, 0, -1, 55}, {{.12f, 6.95f, -4.6f}, 0, -9.5f, 55}, u);
        PoseDono o; o.brinde = mola(t - .1f); o.cabeca = 5 + 3 * std::sin(t * 6); o.corpo = 1.5f * std::sin(t * 6); o.abre = 1 + .12f * std::sin(t * 22); P.ator(dono(o), {-.42f, 5, -.95f}, .32f, 0, {1, 1 + .012f * std::sin(t * 12)});
        PoseNilo p = parado(ASSUSTADO); P.vida(p); p.maoD = {38, 119}; p.cotD = {46, 98}; p.maoE = {-38, 119}; p.cotE = {-46, 98}; p.rosto.olhar = {-2.4f, .6f}; p.cabeca = 5 * std::sin(t * 7); P.ator(nilo(p), {.66f, 3.55f + 1.26f * mola(t - .16f), .30f}, .3f);   // pendurado do lado de fora
      });

  // 5a. Maceió vista do alto
  add(T.c[4].i, [](Palco& P) { orla(P.c, P.M, false); },
      [](Palco& P, float t, float D) { float u = disparaEDeriva(t, D); P.cam = misto({{-.2f, 11.5f, -9}, 0, -15, 55}, {{-1.0f, 7.2f, 0}, -4, -9, 55}, .55f * u + .45f * t / D); P.pino({540, -640 - 260 * (1 - min(1.f, t / .14f))}, 5.2f * (.8f + .2f * mola(t - .08f))); });

  // 5b. O aluguel sobe
  add(T.w(5, 2), [](Palco& P) { rua(P.c.malha, P.M, P.N); },
      [](Palco& P, float t, float D) {
        float s = 0; const float g[3] = {.05f, .62f, 1.25f}; for (float a : g) s += mola(t - a) / 3; float h = 1.12f + 1.28f * s, u = disparaEDeriva(t, D); P.cam = misto({{0, 1.12f, -.15f}, 0, 1, 55}, {{.06f, 1.52f, -1.05f}, 0, 1.5f, 55}, .4f * u + .6f * t / D);
        PoseNilo p = parado(BRAVO); P.vida(p); p.cabeca = -4 - 7 * s; p.rosto.olhar = {1.8f, -1 + 3.2f * s}; float pu = 0; for (float a : g) if (t > a + .1f) pu = max(pu, std::sin(PI * clampf((t - a - .1f) / .3f))); p.maoD = {40, 92 + 66 * pu}; p.cotD = {46, 98 + 8 * pu}; p.maoE = {-27, 72}; p.cotE = {-47, 91}; P.ator(nilo(p), {-.52f, .10f * pu, 3.3f}, .3f, 0, {1 - .03f * pu, 1 + .04f * pu});
        Malha& b = P.c.movel; { Lugar l(b, mover(.50f, 0, 3.25f) * escala(.82f, 1, 1)); placaAluguel(b, P.M, P.N, h, 5 * std::sin(t * 9) * std::exp(-fractf(t * 1.6f) * 2)); } { Lugar l(b, mover(.50f, 0, 3.75f) * escala(1.25f, 1, 1)); seta(b, P.M, max(.4f, h + .62f)); }
      });

  // 6. O sonho murcha
  add(T.c[5].i, [](Palco& P) { rua(P.c.malha, P.M, P.N); },
      [](Palco& P, float t, float D) {
        float q = suave(.12f, D * .92f, t), ch = 1 - .86f * q, u = disparaEDeriva(t, D); P.cam = misto({{.05f, 1.75f, -.55f}, 0, 2, 55}, {{.02f, .95f, .05f}, 0, .5f, 55}, .4f * u + .6f * t / D);
        PoseNilo p = parado(TRISTE); P.vida(p); p.cabeca = -5 - 5 * q; p.corpo = -2 * q; p.respira = -1.5f * q; p.rosto.olhar = {1.8f, 1.8f - 4 * q}; p.maoD = {33, 63 - 2 * q}; p.cotD = {37, 90}; P.ator(nilo(p), {-.46f, 0, 3.3f}, .3f, 0, {1 + .02f * q, 1 - .035f * q});
        Malha& b = P.c.movel; float y = mixf(1.62f, .03f, q * q); Lugar l(b, mover(.46f + .06f * std::sin(t * 13) * (1 - q), y, 3.2f) * girarZ(9 * std::sin(t * 11) * (1 - q)) * escala(1.05f, 1.05f, 1.05f)); balaoCasa(b, P.M, ch);
      });

  // 7a. Banco?
  add(T.c[6].i, [](Palco& P) { fachadaBanco(P.c.malha, P.M, P.N); Lugar l(P.c.malha, mover(0, 0, 4.9f)); portaGiratoria(P.c.malha, P.M, 45); },
      [](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D); P.cam = misto({{0, 1.25f, -.1f}, 0, 3, 60}, {{0, 1.15f, -2.0f}, 0, 4, 55}, u); P.cam.pitch += impacto(t, .8f);
        PoseNilo p = parado(ASSUSTADO); P.vida(p); p.maoD = {24, 116}; p.cotD = {42, 92}; p.maoE = {-24, 116}; p.cotE = {-42, 92}; p.rosto.olhar = {1.2f * std::sin(t * 20), .5f}; P.ator(nilo(p), {-.28f + .008f * std::sin(t * 60), 0, 2.4f});
        PoseCaramelo k; k.rabo = 2 * std::sin(t * 20); P.ator(caramelo(k), {.48f, 0, 2.3f}, .24f);
      });

  // 7b. Preso na porta giratória
  add(T.w(7, 2), [](Palco& P) { fachadaBanco(P.c.malha, P.M, P.N); },
      [](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D), g = 400 * t + 70 * t * t; P.cam = misto({{-.35f, 1.35f, .55f}, 5, .5f, 55}, {{.30f, 1.20f, 1.35f}, -4.5f, .5f, 55}, .35f * u + .65f * t / D); P.cam.o.y += .012f * std::sin(t * 31);
        Malha& b = P.c.movel; { Lugar l(b, mover(0, 0, 4.9f)); portaGiratoria(b, P.M, -g); }
        auto roda = [&](float fase, float r) { float a = g * PI / 180 + fase; return V3{r * std::sin(a), .032f, 4.9f - r * std::cos(a)}; }; auto vira = [&](float fase) { return .55f + .45f * std::fabs(std::cos(g * PI / 180 + fase)); };
        PoseNilo p = parado(ASSUSTADO); P.vida(p); float w = t * 22; p.maoD = {38, 146 + 10 * std::sin(w)}; p.cotD = {46, 112}; p.maoE = {-38, 146 - 10 * std::sin(w)}; p.cotE = {-46, 112}; p.peE = {-14, max(0.f, 13 * std::sin(w))}; p.peD = {15, max(0.f, -13 * std::sin(w))}; p.cabeca = 6 * std::sin(w * .5f); p.rosto.olhar = {2.2f * std::sin(w * .4f), .5f};
        P.ator(nilo(p), roda(.75f, .52f), .3f, 5 * std::sin(w * .5f), {vira(.75f), 1}); PoseCaramelo k; k.rabo = 4 * std::sin(w); k.cabeca = 8 * std::sin(w * .5f); V3 q = roda(.75f + PI, .62f); q.y += .07f * std::fabs(std::sin(w * .5f)); P.ator(caramelo(k), q, .2f, 8 * std::sin(w * .5f), {vira(.75f + PI), 1});
      });

  // 8. A calculadora cai na mesa
  add(T.c[7].i, [](Palco& P) { mundoCozinha(P); mesaPosta(P); },
      [](Palco& P, float t, float D) {
        const float B = .30f; float q = t - B, u = disparaEDeriva(t, D); P.c.mats[P.N.tela].img = P.N.telas[3]; P.cam = misto({{-.02f, 1.55f, -.35f}, 0, -3, 55}, {{-.03f, 1.52f, .35f}, 0, -4.5f, 55}, .5f * u + .5f * t / D); P.cam.pitch += impacto(q, 2.2f); P.cam.o.y += impacto(q, .05f);
        float sus = q > 0 ? std::exp(-q * 3.2f) : 0, pu = q > 0 ? std::sin(PI * clampf(q / .34f)) : 0; PoseNilo p = parado(q > 0 && q < .62f ? ASSUSTADO : DESCONFIADO); P.vida(p); p.rosto.olhar = {1.6f, q > 0 ? -1.4f : 2.2f}; p.cabeca = -3 + 9 * sus; p.maoD = {24, 108 + 38 * sus}; p.cotD = {43, 92 + 14 * sus}; p.maoE = {-30, 100 + 46 * sus}; p.cotE = {-45, 92 + 14 * sus}; P.ator(nilo(p), {-.40f - .05f * sus, .13f * pu, 3.18f}, .3f, 4 * sus, {1 - .04f * pu, 1 + .06f * pu});
        Malha& b = P.c.movel; float y = q < 0 ? .78f + 1.9f * (1 - (t / B) * (t / B)) : .78f; { Lugar l(b, mover(.30f, y, 2.45f) * girarZ(q < 0 ? 12 * (1 - t / B) : 5 * impacto(q, 1)) * girarY(-7) * escala(1.05f, 1.05f * (1 - (q > 0 ? .10f * std::exp(-q * 9) * std::cos(q * 40) : -.05f)), 1.05f)); calculadora(b, P.N); }
        for (int i = 0; i < 9; i++) { float h = q > 0 ? max(0.f, (1.7f + hash(i, 1)) * q - 4.9f * q * q) : 0, e = min(max(q, 0.f), .5f); Lugar l(b, mover(-.45f + .12f * i + (hash(i, 2) - .5f) * .5f * e, .782f + h, 2.22f + .1f * hash(i, 3)) * girarX(h > 0 ? q * 900 : 0)); moeda(b, P.N, .04f); }
      });

  // 9. Renda 4.000 vira parcela de até 1.200
  { float a = T.c[8].i; float tP = T.w(9, 5) - a, tV = T.w(9, 8) - a, tR = T.w(9, 1) - a;
  add(a, [](Palco& P) { mundoCozinha(P); mesaPosta(P); },
      [=](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D); P.cam = misto({{.30f, 1.60f, .42f}, -3, -1.5f, 55}, {{.0f, 1.58f, .10f}, 1.0f, -1.5f, 55}, .4f * u + .6f * t / D); bool par = t >= tP; P.c.mats[P.N.tela].img = P.N.telas[t < tP ? 0 : t < tV ? 1 : 2];
        PoseNilo p = parado(par ? FELIZ : NEUTRO); P.vida(p); float s = mola(t - tP); p.rosto.sobrAnt = NEUTRO; p.rosto.mist = par ? clampf(s) : 1; p.rosto.olhar = {1.7f, .2f}; p.cabeca = -7 - 3 * s; p.corpo = -1; p.maoD = {17, 111 + 2 * std::sin(t * 9)}; p.cotD = {42, 92}; p.maoE = {-20, 132 * clampf(s) + 104 * (1 - clampf(s))}; p.cotE = {-44, 100}; P.ator(nilo(p), {-.44f, .03f * std::fabs(std::sin(t * 5)) * (par ? 1 : 0), 3.12f});
        Malha& b = P.c.movel; float pu = std::exp(-max(0.f, t - tV) * 8) * (t >= tV) + std::exp(-max(0.f, t - tP) * 8) * par; Lugar l(b, mover(.38f, .78f, 2.42f) * girarY(-7) * girarZ(1.5f * std::sin(t * 5)) * escala(1.05f + .05f * pu, 1.05f + .05f * pu, 1.05f)); calculadora(b, P.N);
        V3 br{1, 1, 1}, ou = hex(0xf6bd27); float s1 = mola(t - tR), s2 = mola(t - tV + .04f);
        if (!par) { P.selo("RENDA", {540, -404}, 52, br, 0, s1); P.selo("R$ 4.000", {540, -500}, 96, br, -2, s1); }
        else { P.selo("PARCELA ATÉ", {540, -404}, 52, br, 0, mola(t - tP)); if (t >= tV - .04f) P.selo("R$ 1.200", {540, -506}, 112, ou, -2, s2); else P.selo("30% da renda", {540, -500}, 76, br, 0, mola(t - tP - .06f)); }
        P.letra("Exemplo ilustrativo. Sujeito a análise de crédito.", {540, -1214}, 27, br);
      }); }

  // 10. Trinta por cento: 3 fatias de 10
  add(T.c[9].i, [](Palco& P) { mundoCozinha(P); mesaPosta(P); Lugar l(P.c.malha, mover(0, .784f, 2.48f)); P.c.malha.novoObjeto(); P.c.malha.mat = P.N.xadrez; P.c.malha.caixa({0, 0, 0}, {.60f, .006f, .40f}, .004f, 1); },
      [](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D); P.cam = misto({{0, 1.86f, .62f}, 0, -17, 55}, {{0, 1.98f, .98f}, 0, -23, 55}, .5f * u + .5f * t / D);
        PoseNilo p = parado(FELIZ); P.vida(p); p.rosto.olhar = {0, -1.6f}; p.cabeca = 5 * std::sin(t * 6); p.maoD = {40, 132}; p.cotD = {46, 104}; p.maoE = {-40, 132}; p.cotE = {-46, 104}; P.ator(nilo(p), {0, .04f * std::fabs(std::sin(t * 6)), 3.28f});
        Lugar l(P.c.movel, mover(0, .825f, 2.42f) * girarX(-9)); pizza(P.c.movel, P.M, P.N, [&](int f) { return f < 3 ? mola(t - .12f - .10f * f) * (.85f + .06f * std::sin(t * 7 + f)) : 0.f; }); P.selo("30%", {846, -640}, 82, hex(0xf6bd27), 8, mola(t - .3f)); P.letra("Exemplo ilustrativo. Sujeito a análise de crédito.", {540, -1214}, 27, {1, 1, 1});
      });

  // 11. Assina tremendo
  add(T.c[10].i, [](Palco& P) { mundoCozinha(P); mesaPosta(P); Malha& b = P.c.malha; Lugar l(b, mover(-.02f, .786f, 2.44f) * girarY(-3) * girarX(90)); b.novoObjeto(); b.mat = P.N.contrato; retangulo(b, 0, 0, 0, .24f, .32f, 1); },
      [](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D), q = suave(.05f, D * .86f, t); P.cam = misto({{.02f, 1.78f, 1.70f}, 0, -60, 55}, {{.05f, 1.55f, 1.80f}, 0, -60, 55}, .5f * u + .5f * t / D); P.cam.o.x += .0015f * std::sin(t * 70);
        auto pt = [](float s) { float x = -.005f + .165f * s; return V3{x, .790f, 2.215f + .022f * std::sin(s * 23) * (1 - .4f * s) + .010f * std::sin(s * 51)}; }; std::vector<V3> r; int n = 2 + (int)(q * 70); for (int i = 0; i <= n; i++) r.push_back(pt(q * i / n)); Malha& b = P.c.movel; b.novoObjeto(); b.mat = P.M.navy; b.tubo(r, [](float) { return .0032f; }, 6);
        V3 f = pt(q); float tr = 2.2f * std::sin(t * 68) + 1.2f * std::sin(t * 97); P.ator(maoCaneta({0, 0}, tr), f, .05f, 0, {1, 1}, .42f); { Lugar l(b, mover(-.36f, .786f, 2.62f)); xicara(b, P.M); }
        for (int i = 0; i < 2; i++) { float k = fractf(t * 1.6f + i * .5f); V2 c{760 + i * 90.f, -560 - 240 * k * k}; Peca& g = P.ov.add(mancha({c + V2{0, 34}, c + V2{-13, 4}, c + V2{-10, -14}, c + V2{0, -20}, c + V2{10, -14}, c + V2{13, 4}}), hex(0x8fd8ee), 0); g.volume = 5; }
      });

  // 12. Hoje, a chave é dele (quadro aprovado)
  add(T.c[11].i, [](Palco& P) { orla(P.c, P.M); },
      [](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D), h = mola(t - .16f); P.cam = misto({{.16f, .86f, .55f}, -2, 4, 55}, {{-.02f, 1.03f, -.06f}, 0, 1.2f, 55}, u);
        PoseNilo p; P.vida(p); float k = 1.7f * (t - .16f), pu = max(0.f, std::sin(PI * clampf(k))); p.maoD = mix(V2{44, 88}, V2{52, 141}, h); p.cotD = mix(V2{47, 100}, V2{45, 104}, h); p.chave = -13 + 16 * impacto(t - .3f, 1) * 2; P.ator(nilo(p), {-.10f, .16f * pu, 3.28f}, .3f, 0, {1 - .04f * pu, 1 + .05f * pu});
        PoseCaramelo c; c.rabo = 4 * std::sin(t * 22); c.cabeca = 6 + 4 * std::sin(t * 8); c.pisca = P.pisca(1.2f); P.ator(caramelo(c), {.66f, .06f * std::fabs(std::sin(t * 9)), 3.55f}, .26f);
      });

  // 13. O Caramelo já escolheu o melhor quarto
  { float a = T.c[12].i, tB = T.w(13, 4) - a, tJ = T.w(13, 9) - a;
  add(a, [](Palco& P) { quarto(P.c.malha, P.M, P.N); },
      [=](Palco& P, float t, float D) {
        float r = t < tJ ? 0 : disparaEDeriva(t - tJ, D - tJ), d = t / D; Vista A{{-.16f + .20f * d, 1.30f, 1.78f + .17f * min(1.f, t / tJ)}, 0, -15.5f, 48}, B{{.02f + .10f * d, 1.66f, -.72f}, 0, -11, 55}; P.cam = misto(A, B, r);
        float s = std::sin(P.ta * 3.4f); P.ator(carameloDeitado(s, 2 * std::sin(t * 9) * (t > tB && t < tB + .8f)), {.0f, .565f, 3.84f}, .35f, 0, {1, 1}, 1.0f); P.ator(niloDormindo(std::sin(P.ta * 3.1f + 1)), {.05f, .014f, 2.98f}, .5f, 0, {1, 1}, .92f);
        Malha& b = P.c.movel; float q = t - tB + .15f; if (q > 0) { float k = min(q / 1.1f, 1.f); V3 o = mix(V3{.75f, 2.1f, 3.6f}, V3{.40f, .88f, 3.76f}, k); o.x += .16f * std::sin(k * 9) * (1 - k); Lugar l(b, mover(o.x, o.y, o.z) * girarZ(18 * std::sin(k * 9 + .6f) * (1 - .6f * k)) * girarX(-14)); b.novoObjeto(); b.mat = P.N.boleto; retangulo(b, 0, 0, 0, .19f, .108f, 1); }
        V3 z = V3{-.55f, 1.08f, 4.0f}; (void)z; for (int i = 0; i < 3; i++) { float k = fractf(P.ta * .55f + i / 3.f); P.selo("z", {mixf(300, 210, k) + 26 * std::sin(k * 7 + i), mixf(-840, -560, k)}, 44 + 30 * k, {1, 1, 1}, 14 * std::sin(k * 6), (k > .1f && k < .92f) * min(1.f, 4 * k) * min(1.f, 6 * (1 - k))); }
      }); }

  // 14. Me chama no direct
  { float a = T.c[13].i, tM = T.w(14, 5) - a;
  add(a, [](Palco& P) { orla(P.c, P.M, false); },
      [=](Palco& P, float t, float D) {
        float u = disparaEDeriva(t, D), s = mola(t - tM); P.cam = misto({{.28f, 1.12f, -.75f}, -3, 1.5f, 55}, {{-.10f, 1.20f, .02f}, 1.0f, 3, 55}, .45f * u + .55f * t / D);
        PoseNilo p; p.temChave = true; P.vida(p); p.maoD = {47 + 2 * std::sin(t * 7), 128 + 3 * std::sin(t * 7)}; p.cotD = {46, 98}; p.chave = -13 + 12 * std::sin(t * 7); p.maoE = mix(V2{-27, 72}, V2{-44, 134}, clampf(s)); p.cotE = mix(V2{-47, 91}, V2{-46, 100}, clampf(s)); float pu = std::sin(PI * clampf((t - tM) / .3f)); P.ator(nilo(p), {.02f, .05f * pu, 3.2f}, .3f, 0, {1 - .03f * pu, 1 + .03f * pu});
        PoseCaramelo c; c.rabo = 4 * std::sin(t * 18); c.pisca = P.pisca(1.2f); c.cabeca = 6 + 5 * std::sin(t * 3); P.ator(caramelo(c), {.70f, 0, 3.6f}, .26f);
        if (s > .02f) { V2 o{372, -455}; T2 g = giro(-5 + 2 * std::sin(t * 5), o, {}, s); { Peca& q = P.ov.add(poli({o + V2{20, -60}, o + V2{100, -60}, o + V2{112, -132}}, g), {1, 1, 1}, 0); q.volume = 4; } { Peca& q = P.ov.add(caixa2(o, 222, 78, 44, g), {1, 1, 1}, 0); q.volume = 9; } P.ov.risco(P.f.texto("DIRECT", o + V2{50, 0}, 58, g), hex(0xe2502f)); { V2 k = o + V2{-152, 0}; P.ov.risco(poli({k + V2{-34, 6}, k + V2{36, 34}, k + V2{10, -36}, k + V2{-4, -8}}, g), hex(0x2f4a86)); P.ov.risco(tubo({k + V2{-3, -7}, k + V2{34, 32}}, 2.5f, 2.5f, g), {1, 1, 1}); } }
      }); }
  return v;
}
}  // namespace piloto
inline std::vector<Plano> planos(const Tempos& T) { return piloto::lista(T); }
