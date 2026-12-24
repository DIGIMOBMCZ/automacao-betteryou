// Seu Nilo: chapéu de palha, bigodão e camisa florida. Reconhecível pela silhueta.
#pragma once
#include "rosto.hpp"
struct PoseNilo { Rosto rosto; float cabeca = -4, corpo = 1.5f, respira = 0, chave = -13; V2 maoD{52, 141}, cotD{45, 104}, maoE{-27, 72}, cotE{-47, 91}, peE{-14, 0}, peD{15, 0}; bool temChave = true, chapeu = true, aponta = false; };

inline V3 floral(V2 p, V3 c) {   // folhas e flores claras
    float g = 15.5f; int ix = (int)std::floor(p.x / g), iy = (int)std::floor(p.y / g);
    for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) {
      int a = ix + i, b = iy + j; V2 q = p - V2{(a + .5f + .3f * (hash(a, b, 1) - .5f) + (b & 1) * .5f) * g, (b + .5f + .3f * (hash(a, b, 2) - .5f)) * g};
      float r = len(q), an = std::atan2(q.y, q.x) + hash(a, b, 3) * 6;
      if ((a + b * 2) & 1) { float f = 5.0f * (.62f + .38f * std::fabs(std::cos(an * 2.5f))); if (r < 1.35f) return hex(0xf6bd27); if (r < f) return hex(0xfff1dc) * (r < f * .55f ? .93f : 1.f); }
      else { float c0 = std::cos(an), s0 = std::sin(an); V2 e{q.x * c0 + q.y * s0, 0}; (void)e; float g2 = hash(a, b, 4) * PI; float u = q.x * std::cos(g2) + q.y * std::sin(g2), v = -q.x * std::sin(g2) + q.y * std::cos(g2); float w = 2.5f * (1 - (u * u) / 42); if (std::fabs(u) < 6.4f && std::fabs(v) < w) return std::fabs(v) < .32f ? hex(0x23705c) : hex(0x3aa384); }
    }
    return c * (.97f + .05f * ruido(p.x * 3, p.y * 3));
}

inline Desenho nilo(const PoseNilo& o) {
  Desenho d; const V3 PELE = hex(0xffffff), CAMISA = hex(0xe2502f), CALCA = hex(0x2f4a86), PALHA_ = hex(0xf0cf7c), BIG = hex(0x5b3a22), OURO = hex(0xf6bd27), COURO = hex(0x8a5128);
  T2 tb = giro(o.corpo, {0, 60}), tc = giro(o.cabeca + o.corpo, {0, 122}, {1.5f, o.respira * 1.5f});
  Textura camisaTex = floral;
  auto fio = [](float dx, float dy, float f, float k) { return Textura([=](V2 p, V3 c) { float n = fbm((p.x * dy - p.y * dx) * f, (p.x * dx + p.y * dy) * .12f, 3, 3); return c * (1 - k + 2 * k * n); }); };
  auto couro = [](V2 p, V3 c) { return c * (.88f + .24f * fbm(p.x * .8f, p.y * .8f)); };
  auto jeans = [](V2 p, V3 c) { return c * (.90f + .20f * fbm(p.x * .5f, p.y * .25f) + .05f * std::sin((p.x + p.y) * 5)); };
  auto palha = [](V2 p, V3 c) { float a = std::sin((p.x * .9f + p.y * 1.5f) * 2.5f), b = std::sin((p.x * .9f - p.y * 1.5f) * 2.5f); return mix(c, hex(0xc9943f), clampf(.30f * (a * b) + .16f + .25f * (ruido(p.x, p.y * 2) - .5f))); };

  // textura acompanha a peça quando ela se mexe
  auto preso = [](Textura f, T2 t) { return Textura([=](V2 p, V3 c) { return f(t.inv(p), c); }); };
  auto manga = [&](V2 om, V2 cot, float dir) { V2 e = cot - om; T2 t = giro(std::atan2(e.y, e.x) * 180 / PI - dir, om); return preso(camisaTex, t); };

  // pernas e sapatos
  for (int s = -1; s <= 1; s += 2) {
    V2 fp = s < 0 ? o.peE : o.peD; float fx = fp.x; T2 tp = giro(0, {}, {0, fp.y});
    Peca& sp = d.add(mancha({{fx - s * 5.5f, 1.2f}, {fx - s * 5.8f, 7}, {fx, 9.4f}, {fx + s * 6.5f, 7.4f}, {fx + s * 13.5f, 5}, {fx + s * 15.5f, 1.8f}, {fx + s * 10, .2f}, {fx, 0}}, tp), COURO); sp.tex = couro; sp.volume = 2.2f;
    d.risco(tubo({{fx - s * 5.4f, 1.3f}, {fx + s * 14.5f, 1.5f}}, .9f, .9f, tp), hex(0x3a2113));
    Peca& pe = d.add(tubo({{s * 11.f, 66}, {(s * 11.f + fx) / 2 + (fp.y > 1 ? s * 5.f : 0), 38 + fp.y * .6f}, {fx, 16 + fp.y}}, 6.6f, 6.0f), CALCA); pe.tex = jeans; pe.volume = 3;
    Peca& ba = d.add(caixa2({fx, 11.5f + fp.y}, 7.3f, 3.2f, 1.6f, {}, 0), hex(0x5f7dbd)); ba.tex = jeans; ba.volume = 2;
    if (fp.y < 1) { d.risco(tubo({{s * 12.5f - 3, 40}, {s * 12.5f + 1, 38.6f}, {s * 12.5f + 4, 39.4f}}, .4f, .3f)); d.risco(tubo({{s * 12.5f - 2, 36.5f}, {s * 12.5f + 2, 35.8f}}, .35f, .25f)); }
  }
  // braço da cintura (atrás do tronco)
  { V2 om = tb({-19, 113}); Peca& a = d.add(tubo({om, o.cotE, o.maoE}, 5.2f, 4.6f), PELE); a.volume = 2.2f;
    Peca& m = d.add(tubo({om, mix(om, o.cotE, .55f), mix(om, o.cotE, .93f)}, 8.6f, 10.2f), CAMISA); m.tex = manga(om, o.cotE, -142); m.volume = 4; }
  // tronco
  Forma tr = mancha({{-20, 119}, {-24.5f, 105}, {-25.5f, 80}, {-26.5f, 58}, {-14, 54.5f}, {0, 53.8f}, {14, 54.5f}, {26.5f, 58}, {25.5f, 80}, {24.5f, 105}, {20, 119}, {8, 124}, {-8, 124}}, tb);
  Forma cab = mancha({{0, 173}, {-15, 170}, {-23.5f, 158}, {-24.5f, 143}, {-20, 128}, {-10, 121}, {0, 119.5f}, {10, 121}, {20, 128}, {24.5f, 143}, {23.5f, 158}, {15, 170}}, tc);
  { Peca& p = d.add(tr, CAMISA); p.tex = preso(camisaTex, tb); p.volume = 9; p.projeta = {cab}; p.desl = {4, -7}; }
  { Peca& p = d.add(poli({{-9, 125}, {9, 125}, {1.5f, 99}}, tb), {1, 1, 1}, 0); p.silhueta = false; p.projeta = {cab}; p.desl = {4, -7}; p.recorte = {tr}; }
  for (int s = -1; s <= 1; s += 2) { Peca& g = d.add(poli({{s * 6.f, 126}, {s * 17.f, 121}, {s * 15.f, 108}, {s * 7.f, 111.5f}, {s < 0 ? .2f : 2.6f, 99}}, tb), hex(0xf0693f)); g.silhueta = false; g.volume = 2; g.projeta = {cab}; g.desl = {4, -7}; }
  d.risco(tubo({{1.5f, 99}, {1.8f, 78}, {1, 54}}, .5f, .5f, tb));
  for (float y : {92.f, 80.f, 68.f}) { Peca& b = d.add(oval({5, y}, 1.7f, 1.7f, tb), hex(0xfff1dc), 2); b.silhueta = false; b.volume = .6f; }
  { Peca& p = d.add(poli({{-19, 100}, {-7.5f, 100}, {-7.5f, 89}, {-13.2f, 86}, {-19, 89}}, tb), CAMISA, 2.4f); p.tex = preso(camisaTex, tb); p.silhueta = false; p.volume = 1.5f; }
  d.risco(tubo({{-24, 66}, {-16, 63}, {-11, 64}}, .4f, .25f, tb)); d.risco(tubo({{23, 72}, {15, 67.5f}}, .4f, .25f, tb));
  // mão na cintura
  { V2 m = o.maoE; Peca& p = d.add(mancha({m + V2{-5, 2}, m + V2{-2, 6}, m + V2{5, 4}, m + V2{8, -1}, m + V2{5, -5}, m + V2{-2, -5}}), PELE); p.volume = 1.6f; Forma mf = p.f; for (int i = 0; i < 3; i++) d.risco(tubo({m + V2{8.4f - i * .5f, 1.4f - i * 2.1f}, m + V2{3.5f, 1.2f - i * 1.9f}}, .38f, .25f)).recorte = {mf}; }

  // cabeça
  for (int s = -1; s <= 1; s += 2) { Peca& c = d.add(mancha({{s * 18.f, 168}, {s * 26.f, 166}, {s * 27.f, 153}, {s * 24.5f, 143}, {s * 21.f, 148}, {s * 19.f, 158}}, tc), BIG); c.tex = preso(fio(0, 1, 1.5f, .30f), tc); c.volume = 1.5f; }
  T2 tch = tc; tch.d = tch.d + V2{0, 2.6f};
  Forma crab = mancha({{-46, 163}, {-34, 163.5f}, {-18, 165.5f}, {0, 166.5f}, {18, 165.5f}, {34, 163.5f}, {46, 163}, {41, 170.5f}, {24, 175.5f}, {0, 177.5f}, {-24, 175.5f}, {-41, 170.5f}}, tch);
  { Peca& p = d.add(cab, PELE); p.volume = 5; if (o.chapeu) p.projeta = {crab}; p.desl = {2, -5}; }
  for (int s = -1; s <= 1; s += 2) { Peca& c = d.risco(oval({s * 16.2f, 143}, 4.6f, 3.1f, tc), hex(0xf2a08e)); c.alfa = .75f; }
  olhos(d, o.rosto, tc, 9.2f, 151.5f); sobrancelhas(d, o.rosto, tc, 10.2f, 158.6f, hex(0x2c1a10));
  boca(d, o.rosto, tc, {0, 135.2f});
  { Peca& b = d.add(mancha({{0, 146}, {-6, 147}, {-13, 142.5f}, {-19.5f, 138}, {-24, 139.8f}, {-20.5f, 133}, {-12, 131.8f}, {-5, 134.5f}, {0, 137.2f}, {5, 134.5f}, {12, 131.8f}, {20.5f, 133}, {24, 139.8f}, {19.5f, 138}, {13, 142.5f}, {6, 147}}, tc), BIG); b.volume = 1.8f; b.silhueta = false;
    b.tex = [=](V2 p, V3 c) { V2 q = tc.inv(p) - V2{0, 141}; float s = q.x < 0 ? -1.f : 1.f; float n = fbm((q.y * 1.0f + s * q.x * .42f) * 1.7f, q.x * .10f, 5, 3); return c * (.62f + .85f * n); };
    d.risco(tubo({{0, 145.5f}, {0, 138}}, .4f, .3f, tc)); }
  if (!o.chapeu) { Peca& p = d.add(mancha({{-24.5f, 158}, {-25, 168}, {-17, 177.5f}, {-3, 179.5f}, {12, 179}, {23, 171}, {24.5f, 158}, {17, 165}, {4, 168}, {-10, 166.5f}}, tc), BIG); p.tex = preso(fio(.3f, 1, 1.3f, .30f), tc); p.volume = 3; }
  else {
  // chapéu
  Forma copa = mancha({{-22, 170}, {-22.5f, 182}, {-19.5f, 195}, {-11, 199.5f}, {-1, 196.2f}, {9, 200}, {18.5f, 196}, {22.5f, 183}, {22, 170}, {0, 172}}, tch);
  { Peca& p = d.add(copa, PALHA_); p.tex = preso(palha, tch); p.volume = 6; d.risco(tubo({{-3, 196}, {-1, 190}, {-4, 185}}, .5f, .3f, tch)); }
  { Peca& p = d.add(poli({{-26, 172}, {26, 172}, {26, 182.5f}, {0, 184.5f}, {-26, 182.5f}}, tch), hex(0x1f8f86), 3); p.recorte = {copa}; p.silhueta = false; p.toon = true; p.volume = 0; p.projeta = {mancha({{6, 200}, {40, 200}, {40, 165}, {9, 165}}, tch)}; p.desl = {0, 0}; }
  { Peca& p = d.add(crab, PALHA_); p.tex = preso(palha, tch); p.volume = 2.2f; d.risco(tubo({{-41, 166.3f}, {-20, 169.3f}, {0, 170.3f}, {20, 169.3f}, {41, 166.3f}}, .3f, .3f, tch), hex(0xa9752e)); }
  }

  // braço erguido com a chave (na frente de tudo)
  { V2 om = tb({20, 113}), m = o.maoD; T2 tk = giro(o.chave, m, m);   // chave em torno da mão; origem local = mão
    auto K = [&](V2 p) { return p + m; }; T2 g = giro(o.chave, m); (void)tk;
    auto ouro = [=](V2 p, V3 c) { return c * (.92f + .14f * fbm(p.x * .5f, p.y * .5f)); };
    if (o.temChave) {
    Forma an; { std::vector<V2> e, i; for (int k = 0; k < 60; k++) { float a = 2 * PI * k / 60, r = 13.5f + 1.7f * std::cos(3 * a + PI / 2 * 3); V2 u{std::cos(a), std::sin(a)}; e.push_back(g(K(u * r + V2{0, 45}))); } for (int k = 59; k >= 0; k--) { float a = 2 * PI * k / 60; i.push_back(g(K(V2{std::cos(a), std::sin(a)} * 6.8f + V2{0, 45}))); } an.cont = {e, i}; an.fechar(); }
    for (V2 q : {V2{6.2f, -14.5f}, V2{5, -8.5f}}) { Peca& t = d.add(caixa2(K(q), 5, 2.1f, .7f, g), OURO); t.tex = ouro; t.volume = 1; }
    { Peca& p = d.add(tubo({K({0, -19}), K({0, 8}), K({0, 34})}, 2.9f, 2.9f, g), OURO); p.tex = ouro; p.volume = 1.4f; }
    { Peca& p = d.add(an, OURO); p.tex = ouro; p.volume = 2.4f; }
    for (float y : {27.5f, 32.f}) { Peca& p = d.add(caixa2(K({0, y}), 5.2f, 1.7f, 1.6f, g), OURO); p.volume = 1; }
    { V2 c = g(K({-9.6f, 49})); d.risco(oval(c, 1.4f, 3.4f, {}, 20), {1, 1, 1}); } }
    Peca& a = d.add(tubo({om, o.cotD, m + V2{-.5f, -4}}, 5.3f, 4.7f), PELE); a.volume = 2.2f;
    Peca& mg = d.add(tubo({om, mix(om, o.cotD, .5f) + V2{0, .5f}, mix(om, o.cotD, .92f)}, 8.8f, 10.4f), CAMISA); mg.tex = manga(om, o.cotD, -20); mg.volume = 4; mg.projeta = o.chapeu ? std::vector<Forma>{cab, crab} : std::vector<Forma>{cab}; mg.desl = {4, -9};
    // cotovelo bem dobrado: o antebraço passa na frente da manga, com um punho de tecido na dobra
    { V2 u = om - o.cotD, v = m - o.cotD; float lu = std::hypot(u.x, u.y), lv = std::hypot(v.x, v.y);
      if ((u.x * v.x + u.y * v.y) / (lu * lv + .001f) > .35f) {
        Peca& f = d.add(tubo({mix(o.cotD, m, .10f), mix(o.cotD, m, .55f), m + V2{0, -2}}, 5.2f, 4.7f), PELE); f.volume = 2.2f;
        Peca& c = d.add(tubo({mix(o.cotD, om, .10f), o.cotD + V2{1, -1}, mix(o.cotD, m, .30f)}, 10.2f, 9.2f), CAMISA); c.tex = manga(om, o.cotD, -20); c.volume = 4; } }
    Peca& pa = d.add(mancha({m + V2{-6, 4}, m + V2{0, 6.5f}, m + V2{6, 4.5f}, m + V2{6.6f, -2}, m + V2{3, -6.5f}, m + V2{-4, -6.5f}, m + V2{-6.8f, -2}}), PELE); pa.volume = 2;
    for (int i = 0; i < 3; i++) { V2 b = m + V2{-5.4f, 3.2f - i * 3.1f}; Peca& f = d.add(tubo({b, b + V2{4.5f, .8f}, b + V2{8.6f, .1f}}, 1.75f, 1.65f), PELE, 2.6f); f.volume = .8f; }
    Peca& po = d.add(tubo({m + V2{5.8f, -3.5f}, m + V2{5.2f, 1.5f}, m + V2{1.5f, 5.6f}}, 1.95f, 1.8f), PELE, 2.6f); po.volume = .8f; }
  if (o.aponta) {   // punho com o indicador esticado para cima
    V2 m = o.maoE; { Peca& p = d.add(tubo({m + V2{-3.2f, 2}, m + V2{-4.4f, 12}, m + V2{-5.4f, 21}}, 2.9f, 2.5f), PELE); p.volume = 1.2f; }
    { Peca& p = d.add(mancha({m + V2{-7, 5}, m + V2{0, 7.2f}, m + V2{6.8f, 5}, m + V2{7.2f, -2}, m + V2{3.4f, -7}, m + V2{-4, -7}, m + V2{-7.4f, -2}}), PELE); p.volume = 2; }
    for (int k = 0; k < 3; k++) { V2 b = m + V2{5.6f, 3.6f - k * 3.3f}; Peca& p = d.add(tubo({b, b + V2{-4, .7f}, b + V2{-7.4f, .1f}}, 1.85f, 1.75f), PELE, 2.6f); p.volume = .8f; }
    { Peca& p = d.add(tubo({m + V2{-6.4f, -3.4f}, m + V2{-4.2f, 1.6f}, m + V2{.6f, 3.4f}}, 2, 1.85f), PELE, 2.6f); p.volume = .8f; } }
  return d;
}
