// Ficha de personagem: as 6 expressões e 2 poses, sobre fundo claro. make elenco QUEM='donaCida()' && ./elenco saida.png
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_image_write.h>
#include <filesystem>
#include "../biblioteca/personagens/elenco.hpp"
int main(int n, char** a) {
  const int L = 470, A = 800; Imagem im(L * 4, A * 2); for (auto& p : im.p) p = {.80f, .88f, .90f, 1}; Visual v = QUEM;
  for (int k = 0; k < 8; k++) {
    PoseNilo p; p.temChave = k == 7; p.rosto = rosto(k < 6 ? (Emocao)k : FELIZ); p.maoD = {37, 63}; p.cotD = {41, 90}; p.maoE = {-37, 63}; p.cotE = {-41, 90}; p.cabeca = p.corpo = 0;
    if (k == 6) { p.aponta = true; p.maoE = {-49, 134}; p.cotE = {-46, 98}; } if (k == 7) { p.maoD = {52, 141}; p.cotD = {45, 104}; p.maoE = {-27, 72}; p.cotE = {-47, 91}; p.cabeca = -4; }
    Desenho d = pessoa(v, p); d.escLinha = .9f; d.pintar(im, {L * (k % 4 + .5f) - (k == 7 ? 45 : 0), A * (k / 4 + 1) - 30.f}, 3.5f);
  }
  std::vector<unsigned char> o(im.p.size() * 3); for (size_t i = 0; i < im.p.size(); i++) { float w[3] = {im.p[i].r, im.p[i].g, im.p[i].b}; for (int z = 0; z < 3; z++) o[i * 3 + z] = (unsigned char)(l2s(clampf(w[z])) * 255 + .5f); }
  std::string arq = n > 1 ? a[1] : "elenco.png"; if (auto d = std::filesystem::path(arq).parent_path(); !d.empty()) std::filesystem::create_directories(d);
  return !stbi_write_png(arq.c_str(), im.w, im.h, 3, o.data(), im.w * 3);
}
