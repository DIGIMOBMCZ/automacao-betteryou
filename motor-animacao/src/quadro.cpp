// Gera um quadro de estilo: ./quadro saida.png [altura] [legenda 0|1]
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_image_write.h>
#include <chrono>
#include "../biblioteca/cenarios/orla.hpp"
#include "../biblioteca/personagens/nilo.hpp"
#include "../biblioteca/personagens/caramelo.hpp"

static void salvar(const Imagem& im, const char* arq) {
  std::vector<unsigned char> o(im.p.size() * 3);
  for (size_t i = 0; i < im.p.size(); i++) { float v[3] = {im.p[i].r, im.p[i].g, im.p[i].b}; for (int k = 0; k < 3; k++) o[i * 3 + k] = (unsigned char)(l2s(clampf(v[k])) * 255 + .5f); }
  stbi_write_png(arq, im.w, im.h, 3, o.data(), im.w * 3);
}
static Boneco colocar(const Desenho& d0, Camera& cam, V3 pe, float raio) {
  V3 q = cam.projeta(pe); Desenho d = d0; d.escLinha = cam.H / 1920.f; float ppm = cam.f / q.z; Boneco b{Imagem(cam.W, cam.H), pe, {q.x, q.y}, ppm, raio}; d.pintar(b.img, {q.x, q.y}, ppm / 100); return b;
}
int main(int n, char** v) {
  auto t0 = std::chrono::steady_clock::now(); auto seg = [&] { return std::chrono::duration<float>(std::chrono::steady_clock::now() - t0).count(); };
  const char* arq = n > 1 ? v[1] : "quadro.png"; int H = n > 2 ? atoi(v[2]) : 1920; bool leg = n > 3 ? atoi(v[3]) : true; int W = H * 9 / 16;
  Fonte f; if (!f.abrir("fontes/Baloo2-ExtraBold.ttf")) { fprintf(stderr, "fonte não encontrada\n"); return 1; }
  Cena c; Mats M = criarMats(c, f); orla(c, M); c.malha.construir(); ceuOrla(c, H); Camera cam; cam.o = {0, 1.02f, 0}; cam.pitch = 1.2f; cam.fov = 55; cam.W = W; cam.H = H; cam.pronta();
  printf("cenário: %zu triângulos, %.2f s\n", c.malha.tris.size(), seg()); t0 = std::chrono::steady_clock::now();
  PoseNilo pn; c.bonecos.push_back(colocar(caramelo({}), cam, {.66f, 0, 3.55f}, .26f)); c.bonecos.push_back(colocar(nilo(pn), cam, {-.10f, 0, 3.28f}, .30f));
  Render r(c, cam); Imagem im = r.quadro(true);
  if (leg) {
    float e = H / 1920.f; Desenho d; d.escLinha = e; d.externo = 8;
    auto T = [&](const char* s, V2 p, float a, V3 cor) { Peca& q = d.add(f.texto(s, p, a), cor, 0); q.toon = false; };
    float l1, l2; f.texto("a chave é ", {}, 72, {}, &l1); f.texto("SUA!", {}, 72, {}, &l2); float x = 540 - (l1 + l2) / 2;
    T("a chave é", {x + l1 / 2 - 8, -1120}, 72, {1, 1, 1}); T("SUA!", {x + l1 + l2 / 2, -1120}, 72, hex(0xf6bd27));
    // PIN em vetor
    Peca& p = d.add(mancha({{92, -372}, {74, -345}, {66, -322}, {74, -302}, {92, -294}, {110, -302}, {118, -322}, {110, -345}}), hex(0xe2502f), 0); p.toon = true; p.volume = 8; d.risco(oval({92, -320}, 9.5f, 9.5f), {1, 1, 1});
    float lw; f.texto("Maceió", {}, 36, {}, &lw); Peca& q = d.add(f.texto("Maceió", {134 + lw / 2, -330}, 36), {1, 1, 1}, 0); q.toon = false;
    d.pintar(im, {0, 0}, e);
  }
  printf("quadro %dx%d: %.2f s\n", W, H, seg()); salvar(im, arq);
}
