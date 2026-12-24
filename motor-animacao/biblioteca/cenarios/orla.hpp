// Orla de Maceió em dia de mudança: calçadão, coqueiros, mar, jangada, Kombi, carrinho de coco e prédio.
#pragma once
#include "../objetos/objetos.hpp"
#include "../../src/traco/traco.hpp"

inline Mats criarMats(Cena& c, const Fonte& f) {
  Mats M; auto m = [&](Tipo t, uint32_t a, uint32_t b = 0, float e = 1, bool k = false, int im = -1) { return c.material({t, hex(a), hex(b), e, k, im}); };
  auto txt = [&](const char* s, int w, int h) { c.imgs.push_back(f.carimbo(s, w, h)); return (int)c.imgs.size() - 1; };
  M.papelao = m(PAPELAO, 0, 0, 1, true); M.fita = m(LISO, 0xe9cf98, 0, 1); M.madeira = m(MADEIRA, 0xc98a4b, 0x7a4622, 1, true); M.madeiraEsc = m(MADEIRA, 0x8a5a34, 0x4e2e1a, 1, true);
  M.branco = m(LISO, 0xf7f3ea, 0, 1, true); M.creme = m(LISO, 0xf3e6cd, 0, 1, true); M.turq = m(PINTURA, 0x1fa39a, 0, 1, true); M.coral = m(LISO, 0xe2502f, 0, 1, true); M.ouro = m(METAL, 0xf6bd27, 0, 1, true); M.navy = m(PINTURA, 0x2f4a86, 0, 1, true);
  M.folha = m(FOLHA, 0x5fae45, 0x24713a, 1, true); M.folhaEsc = m(FOLHA, 0x3f8f3c, 0x1d5a30); M.folhaPalma = m(FOLHA, 0x86bf45, 0x2f7d38); M.tronco = m(TRONCO, 0); M.vidro = m(VIDRO, 0xffffff); M.metal = m(METAL, 0xcfd6dc, 0, 1, true); M.preto = m(LISO, 0x222428);
  M.reboco = m(REBOCO, 0xfdf6e8); M.rebocoEsc = m(REBOCO, 0xf2dcb8); M.azul = m(AZULEJO, 0x1fa39a, 0x5fc9c0, 2); M.guarda = m(VIDRO, 0xa8f0ea); M.sol = m(GOMOS, 0xe2502f, 0xfff6e4, 1, true); M.coco = m(COCO, 0x8cc152, 0x4f8f35, 1, true); M.terra = m(ASFALTO, 0); M.borracha = m(LISO, 0x26272c, 0, 1, true);
  M.tecido = m(TECIDO, 0xf4efe4, 0, 1, true); M.vela = m(VELA, 0xfff6e4, 0xf6bd27); M.areia = m(AREIA, 0); M.mar = m(MAR, 0); M.calcada = m(CALCADA, 0); M.asfalto = m(ASFALTO, 0); M.grama = m(GRAMA, 0); M.meioFio = m(REBOCO, 0xe9dcc3); M.serra = m(SERRA, 0); M.luz = m(LISO, 0xfffbea, 0, 1, true);
  M.pinturaCoral = m(PINTURA, 0xe2502f, 0, 1, true); M.pinturaBranca = m(PINTURA, 0xfdf6e8, 0, 1, true); M.placa = m(IMAGEM, 0xe2502f, 0xffffff, .92f, false, txt("VENDIDO", 736, 416)); M.cozinha = m(IMAGEM, 0xfdf6e8, 0x2f4a86, .60f, false, txt("COZINHA", 512, 174)); M.etiqueta = m(IMAGEM, 0xfdf6e8, 0xe2502f, .60f, false, txt("FRÁGIL", 512, 174)); M.cocoTxt = m(IMAGEM, 0xf6bd27, 0x2f4a86, 1.0f, false, txt("COCO GELADO", 800, 304));
  return M;
}

inline void orla(Cena& c, const Mats& M, bool primeiro = true, bool comKombi = true) {
  Malha& b = c.malha;
  auto plano = [&](int mat, float x0, float x1, float z0, float z1, float y0, float y1) { b.novoObjeto(); b.mat = mat; V3 n = norm({y0 - y1, x1 - x0, 0}); b.quad({{x0, y0, z0}, n, {}}, {{x1, y1, z0}, n, {}}, {{x1, y1, z1}, n, {}}, {{x0, y0, z1}, n, {}}); };
  plano(M.calcada, -1.9f, 1.3f, -3, 75, 0, 0); plano(M.areia, -14, -2.0f, -3, 160, -1.35f, -.12f); plano(M.mar, -400, -2.2f, -3, 1500, -.36f, -.36f); plano(M.asfalto, 1.4f, 7.6f, -3, 160, -.13f, -.13f); plano(M.grama, 7.6f, 90, -3, 260, 0, 0);
  b.novoObjeto(); b.mat = M.meioFio; b.caixa({1.36f, -.05f, 37}, {.07f, .062f, 40}, .015f, 2); b.novoObjeto(); b.caixa({-1.95f, .02f, 37}, {.10f, .13f, 40}, .03f, 2); b.novoObjeto(); b.caixa({7.6f, -.04f, 37}, {.08f, .07f, 40}, .015f, 2);
  // morros ao longe
  for (int i = 0; i < 7; i++) { b.novoObjeto(); b.mat = M.serra; b.esfera({-150.f + i * 34, -9, 420.f + 30 * hash(i)}, 30 + 16 * hash(i, 3), 14, .62f); }

  // mudança, junto do personagem
  { Lugar l(b, mover(-.76f, 0, 3.98f) * girarY(9)); caixaMudanca(b, M, {.33f, .24f, .26f}, M.cozinha); } { Lugar l(b, mover(-.72f, .485f, 3.99f) * girarY(-7)); caixaMudanca(b, M, {.27f, .18f, .23f}, M.etiqueta); } { Lugar l(b, mover(-.69f, .85f, 4.0f)); abajur(b, M); }
  { Lugar l(b, mover(-1.04f, 0, 3.36f) * girarY(24)); caixaMudanca(b, M, {.19f, .095f, .17f}, -1); }
  { Lugar l(b, mover(-1.22f, 0, 7.9f) * girarY(8)); carrinhoCoco(b, M); }
  if (comKombi) { Lugar l(b, mover(2.42f, -.13f, 12.2f) * girarY(17)); kombi(b, M); }
  { Lugar l(b, mover(-1.45f, 0, 14.5f) * girarY(75)); banco(b, M); }
  { Lugar l(b, mover(1.08f, 0, 16.5f)); poste(b, M); } { Lugar l(b, mover(1.08f, 0, 29)); poste(b, M); } { Lugar l(b, mover(1.08f, 0, 42)); poste(b, M); }
  struct Cq { float x, z, h, i; } cq[] = {{-2.5f, 12.5f, 6.6f, .9f}, {-2.9f, 20, 7.6f, -.5f}, {-3.1f, 29, 7.2f, .9f}, {-2.7f, 39, 8, -.7f}, {-3.2f, 52, 7.4f, .8f}, {-2.8f, 68, 7.8f, .5f}, {8.6f, 27, 7.8f, -1.1f}, {8.9f, 37, 8.2f, -.6f}, {8.4f, 50, 7.6f, -.9f}};
  int k = 0; for (auto& q : cq) { Lugar l(b, mover(q.x, -.15f, q.z)); coqueiro(b, M, q.h, q.i, ++k * 3, q.z < 25 ? 24 : 20); }
  { Lugar l(b, mover(-5.6f, -.42f, 25) * girarY(-28)); jangada(b, M); } { Lugar l(b, mover(-13, -.62f, 48) * girarY(20)); jangada(b, M); } { Lugar l(b, mover(-26, -.62f, 85) * girarY(-30)); jangada(b, M); }
  for (int i = 0; i < 26; i++) { Lugar l(b, mover(8.3f + .4f * hash(i), .1f, 20 + i * 1.3f)); arbusto(b, M, .75f + .25f * hash(i, 2), i, 110); }
  { Lugar l(b, mover(9.6f, 0, 47) * girarY(-9)); predio(b, M, 15, 12, 6, 1, M.reboco, M.azul, true); }
  { Lugar l(b, mover(3.6f, 0, 98)); predio(b, M, 14, 14, 9, 2, M.rebocoEsc, M.coral, false); } { Lugar l(b, mover(19, 0, 90)); predio(b, M, 15, 14, 11, 3, M.reboco, M.navy, false); } { Lugar l(b, mover(-1.0f, 0, 150)); predio(b, M, 13, 14, 12, 4, M.reboco, M.azul, false); }
  // primeiro plano desfocado
  if (primeiro) { Malha& p = c.frente; p.proxObj = 5000; { Lugar l(p, mover(.72f, 1.78f, 1.25f) * girarZ(150) * M34{{.30f, 0, 0}, {0, .30f, 0}, {0, 0, .30f}, {}}); Malha& b2 = p; M34 g = b2.m; b2.m = b2.m * mover(0, -.35f, 0); coqueiro(b2, M, .35f, 0, 11, 13); b2.m = g; } p.construir(); }

}

inline void ceuOrla(Cena& c, int H) {
  c.ceu.sol = c.sol; c.ceu.w = max(300, H * 11 / 16); c.ceu.h = max(300, H * 11 / 16); c.ceu.az0 = -.36f; c.ceu.az1 = .36f; c.ceu.el1 = .62f;
  c.ceu.nuvem(-1.15f, 1.75f, 1.45f, 1.35f, 3); c.ceu.nuvem(1.9f, 3.0f, 1.0f, .9f, 8); c.ceu.nuvem(-2.4f, .55f, 1.0f, .55f, 5); c.ceu.nuvem(.55f, .50f, 1.1f, .55f, 6); c.ceu.nuvem(-.6f, 4.35f, .8f, .5f, 9); c.ceu.nuvem(2.7f, 1.2f, .9f, .7f, 12);
  c.ceu.calcular();
}
