// Renderiza o filme, um arquivo por plano.
// Um programa por vídeo (make VIDEO=<nome>), rodado a partir de motor-animacao/:
//   videos/<nome>/filme altura fps pastaSaida [plano] [amostras]
// Com "amostras" > 0 gera só essa quantidade de PNGs por plano (conferência rápida).
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_image_write.h>
#include <chrono>
#include "movimento/tempos.hpp"
#include "movimento/curvas.hpp"
#include <filesystem>
#include PLANOS

int main(int n, char** v) {
  if (n < 4) { fprintf(stderr, "uso: " PASTA "/filme altura fps saida [plano] [amostras]\n"); return 1; }
  std::string pasta = PASTA, out = v[3]; int H = atoi(v[1]), fps = atoi(v[2]), so = n > 4 ? atoi(v[4]) : -1, am = n > 5 ? atoi(v[5]) : 0, W = H * 9 / 16; std::filesystem::create_directories(out);
  Fonte f; if (!f.abrir("fontes/Baloo2-ExtraBold.ttf")) { fprintf(stderr, "fonte não encontrada\n"); return 1; }
  Tempos T; if (!T.abrir(pasta + "/tempos.json")) { fprintf(stderr, "tempos.json não encontrado\n"); return 1; }
  std::vector<Plano> pl = planos(T); auto t0 = std::chrono::steady_clock::now(); auto seg = [&] { return std::chrono::duration<float>(std::chrono::steady_clock::now() - t0).count(); };
  if (FILE* j = fopen((pasta + "/planos.json").c_str(), "w")) { fprintf(j, "["); for (size_t k = 0; k < pl.size(); k++) fprintf(j, "%s%.3f", k ? ", " : "", pl[k].ini); fprintf(j, "]\n"); fclose(j); }   // cortes, para qualidade.py
  for (size_t k = 0; k < pl.size(); k++) {
    if (so >= 0 && (int)k != so) continue;
    Plano& p = pl[k]; float fim = k + 1 < pl.size() ? pl[k + 1].ini : T.total; int a = (int)std::ceil(p.ini * fps - 1e-3f), b = (int)std::ceil(fim * fps - 1e-3f);
    Palco P(f, T, H); P.dur = fim - p.ini; p.montar(P); P.c.malha.construir(); P.c.frente.tris.empty() ? void() : P.c.frente.construir(); ceuOrla(P.c, H);
    FILE* ff = nullptr; char arq[600]; if (!am) { snprintf(arq, 600, "ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s %dx%d -r %d -i - -c:v libx264 -preset veryfast -crf 8 -pix_fmt yuv420p '%s/plano_%02zu.mkv'", W, H, fps, out.c_str(), k + 1); ff = popen(arq, "w"); if (!ff) return 1; }
    int q = am ? am : b - a;
    for (int i = 0; i < q; i++) {
      float t = am ? p.ini + (fim - p.ini) * (i + .5f) / am : (a + i) / (float)fps; Imagem im = P.quadro(p, t);
      std::vector<unsigned char> o(im.p.size() * 3); paralelo(H, [&](int j) { for (int x = 0; x < W; x++) { const RGBA& c = im.em(x, j); float w[3] = {c.r, c.g, c.b}; for (int z = 0; z < 3; z++) o[((size_t)j * W + x) * 3 + z] = (unsigned char)(l2s(clampf(w[z])) * 255 + .5f); } });
      if (am) { snprintf(arq, 600, "%s/p%02zu_%d.png", out.c_str(), k + 1, i); stbi_write_png(arq, W, H, 3, o.data(), W * 3); } else if (fwrite(o.data(), 1, o.size(), ff) != o.size()) return 1;
    }
    if (ff && pclose(ff)) return 1;
    printf("plano %2zu  %5.2f a %5.2f s  %3d quadros  (%.0f s)\n", k + 1, p.ini, fim, q, seg()); fflush(stdout);
  }
}
