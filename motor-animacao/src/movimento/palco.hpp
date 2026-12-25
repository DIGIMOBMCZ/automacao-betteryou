// Palco: cenário do plano + câmera + atores + legenda, montados a cada quadro.
#pragma once
#include "tempos.hpp"
#include "curvas.hpp"
#include "../../biblioteca/cenarios/palco.hpp"
#include "../../biblioteca/personagens/elenco.hpp"
#include "../../biblioteca/personagens/caramelo.hpp"
#include "../../biblioteca/personagens/dono.hpp"
#include "../../biblioteca/personagens/deitados.hpp"

struct Vista { V3 o{0, 1.02f, 0}; float yaw = 0, pitch = 1.2f, fov = 55; };
inline Vista misto(const Vista& a, const Vista& b, float u) { return {mix(a.o, b.o, u), mixf(a.yaw, b.yaw, u), mixf(a.pitch, b.pitch, u), mixf(a.fov, b.fov, u)}; }
struct Palco;
struct Plano { float ini; std::function<void(Palco&)> montar; std::function<void(Palco&, float, float)> quadro; };

struct Palco {
  const Fonte& f; const Tempos& T; int H; float dur = 1, ta = 0; Cena c; Mats M; MatsCena N; Vista cam; Camera cv; Desenho ov;
  struct Ator { Desenho d; V3 pe; float raio, graus, esc; V2 defo; }; std::vector<Ator> atores;
  Palco(const Fonte& f, const Tempos& T, int H) : f(f), T(T), H(H) { M = criarMats(c, f); N = criarMatsCena(c, f); }
  void ator(const Desenho& d, V3 pe, float raio = .30f, float graus = 0, V2 defo = {1, 1}, float esc = 1) { atores.push_back({d, pe, raio, graus, esc, defo}); }
  // piscada a cada 3,3 s, no tempo do filme inteiro
  float pisca(float fase = 0) const { float x = std::fmod(ta + fase, 3.3f); return x < .16f ? std::sin(PI * x / .16f) : 0; }
  void vida(PoseNilo& p, float fase = 0) const { p.respira = std::sin((ta + fase) * 2.6f); p.cabeca += 1.3f * std::sin((ta + fase) * 1.9f); p.rosto.pisca = pisca(fase); }
  Peca& letra(const std::string& s, V2 p, float a, V3 cor, float linha = 0) { Peca& q = ov.add(f.texto(s, p, a), cor, linha); q.toon = false; return q; }
  float larg(const std::string& s, float a) const { float l; f.texto(s, {}, a, {}, &l); return l; }
  // textos do cenário: troca o que está escrito num material de imagem (ex.: escreve(N.aluguel, "VENDE-SE")) ou numa tela da calculadora
  void escreveImg(int img, const std::string& s, float margem = .08f) { Imagem& i = c.imgs[img]; i = f.carimbo(s, i.w, i.h, margem); }
  void escreve(int mat, const std::string& s, float margem = .08f) { escreveImg(c.mats[mat].img, s, margem); }
  int placa(const std::string& s, uint32_t fundo, uint32_t tinta, int w = 800, int h = 316, float margem = .08f) { c.imgs.push_back(f.carimbo(s, w, h, margem)); return c.material({IMAGEM, hex(fundo), hex(tinta), 1, true, (int)c.imgs.size() - 1}); }
  void selo(const std::string& s, V2 c, float a, V3 cor, float g, float e) {   // texto com contorno, giro e pulo
    if (e <= .25f) return;
    Peca& q = ov.add(f.texto(s, c, a, giro(g, c, {}, e)), cor, 0); q.toon = false;
  }
  // onde um ponto do mundo cai na tela (1080 de largura, Y negativo para baixo). Chame depois de definir cam; a legenda ocupa y de -1070 a -1170
  V2 naTela(V3 p) const { Camera k; k.o = cam.o; k.yaw = cam.yaw; k.pitch = cam.pitch; k.fov = cam.fov; k.W = 1080; k.H = 1920; k.pronta(); V3 q = k.projeta(p); return {q.x, -q.y}; }
  void pino(V2 c, float k) {
    if (k <= .02f) return;
    auto P = [&](float x, float y) { return c + V2{x, y} * k; };
    Peca& p = ov.add(mancha({P(0, -52), P(-18, -25), P(-26, -2), P(-18, 18), P(0, 26), P(18, 18), P(26, -2), P(18, -25)}), hex(0xe2502f), 0); p.volume = 8 * k; ov.risco(oval(c, 9.5f * k, 9.5f * k), {1, 1, 1});
  }
  static std::string limpa(std::string s) { while (!s.empty() && (s.back() == '.' || s.back() == ',' || s.back() == ':')) s.pop_back(); return s; }
  void capa(std::string s) {   // CAPA="LINHA 1|LINHA 2|...": título no lugar da legenda; linhas pares em dourado
    std::vector<std::string> l; for (size_t i; (i = s.find('|')) != std::string::npos; s = s.substr(i + 1)) l.push_back(s.substr(0, i)); l.push_back(s); float y = -1130;
    for (size_t i = 0; i < l.size(); i++) { float a = min(150.f, 100 * 880 / larg(l[i], 100)); y -= a * .62f; selo(l[i], {540, y}, a, i & 1 ? V3{1, 1, 1} : hex(0xf6bd27), -2, 1); y -= a * .62f + 14; }
  }
  void aviso() {   // faixa escura: o aviso precisa ser lido sobre qualquer fundo
    ov.risco(caixa2({540, -1220}, 292, 44, 16), hex(0x14202e)).alfa = .94f; const char* s[2] = {"Exemplo ilustrativo.", "Sujeito a análise de crédito."}; for (int i = 0; i < 2; i++) ov.risco(f.texto(s[i], {540, -1201.f - 39 * i}, 25), {1, 1, 1});
  }
  void legenda() {
    struct Bl { std::vector<Palavra> w; }; std::vector<Bl> bl;
    static const std::vector<std::string> solta{"a", "o", "e", "é", "de", "do", "da", "no", "na", "um", "uma", "que", "até", "por", "me", "seu", "tua", "Só"}, num{"dois", "três", "quatro", "cinco", "dez", "mil", "cem", "duzentos", "trezentos"};
    auto tem = [](const std::vector<std::string>& v, const std::string& p) { return std::find(v.begin(), v.end(), p) != v.end(); };
    auto frase = [&](const std::vector<Palavra>& w) {   // menor custo: não termina em palavra solta nem parte um número
      int n = w.size(); std::vector<float> c(n + 1, 1e9f); std::vector<int> de(n + 1, 0); c[0] = 0;
      for (int b = 1; b <= n; b++) for (int a = max(0, b - 4); a < b; a++) {
        size_t ch = b - a - 1; for (int k = a; k < b; k++) ch += limpa(w[k].p).size(); if (ch > 22 && b - a > 1) continue; float x = 1; std::string u = limpa(w[b - 1].p);
        if (b < n) { if (tem(solta, u)) x += 4; std::string s = limpa(w[b].p); if (tem(num, u) && (tem(num, s) || s == "e")) x += 9; if (u == "e" && tem(num, s)) x += 9; } if (b - a == 1 && n > 1) x += .8f; if (c[a] + x < c[b]) c[b] = c[a] + x, de[b] = a;
      }
      std::vector<Bl> r; for (int b = n; b > 0; b = de[b]) r.push_back({std::vector<Palavra>(w.begin() + de[b], w.begin() + b)}); bl.insert(bl.end(), r.rbegin(), r.rend());
    };
    std::vector<Palavra> at; for (auto& c : T.c) { for (auto& w : c.w) { at.push_back(w); char u = w.p.back(); if (u == '.' || u == ',' || u == ':' || u == '?' || u == '!') { frase(at); at.clear(); } } if (!at.empty()) frase(at); at.clear(); }
    for (size_t k = 0; k < bl.size(); k++) {
      float a = k ? bl[k].w[0].i : 0, b = k + 1 < bl.size() ? min(bl[k + 1].w[0].i, bl[k].w.back().f + .35f) : T.total; if (ta < a - .001f || ta >= b - .001f) continue;
      float alt = 76, esp = 22, tot = 0; std::vector<float> l; auto med = [&] { l.clear(); tot = esp * (bl[k].w.size() - 1); for (auto& w : bl[k].w) { l.push_back(larg(limpa(w.p), alt)); tot += l.back(); } }; med(); if (tot > 830) { esp *= 830 / tot; alt *= 830 / tot; med(); }
      float e = .86f + .14f * (k ? mola(ta - a + .05f) : 1), x = 540 - tot / 2; V2 cen{540, -1120};
      for (size_t i = 0; i < l.size(); i++) { bool at = ta >= bl[k].w[i].i && (i + 1 == l.size() || ta < bl[k].w[i + 1].i); Peca& q = ov.add(f.texto(limpa(bl[k].w[i].p), {x + l[i] / 2, cen.y}, alt, giro(0, cen, {}, e)), at ? hex(0xf6bd27) : V3{1, 1, 1}, 0); q.toon = false; x += l[i] + esp; }
    }
  }
  Imagem quadro(Plano& p, float t) {
    ta = t; atores.clear(); ov = Desenho(); c.bonecos.clear(); c.movel = Malha(); c.movel.proxObj = 100000; float l = t - p.ini;
    p.quadro(*this, l, dur); if (!c.movel.tris.empty()) c.movel.construir();
    int W = H * 9 / 16; cv.o = cam.o; cv.yaw = cam.yaw; cv.pitch = cam.pitch; cv.fov = cam.fov; cv.W = W; cv.H = H; cv.pronta();
    for (auto& a : atores) { V3 q = cv.projeta(a.pe); if (q.z < .2f) continue; a.d.escLinha = H / 1920.f * clampf(a.esc * 3.6f / q.z, .3f, 1.25f); float ppm = cv.f / q.z * a.esc; Boneco b{Imagem(W, H), a.pe, {q.x, q.y}, ppm, a.raio}; a.d.pintar(b.img, {q.x, q.y}, ppm / 100, a.graus, a.defo); c.bonecos.push_back(std::move(b)); }
    Render r(c, cv); Imagem im = r.quadro(); float e = H / 1920.f;
    pino({92, -320}, 1); letra("Maceió", {134 + larg("Maceió", 36) / 2, -330}, 36, {1, 1, 1}); if (const char* k = std::getenv("CAPA")) capa(k); else legenda();
    ov.escLinha = e; ov.externo = 8; ov.pintar(im, {0, 0}, e); return im;
  }
};
