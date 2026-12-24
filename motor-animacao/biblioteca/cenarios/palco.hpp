// Materiais das cenas internas e textos do cenário.
#pragma once
#include "orla.hpp"
#include "../objetos/casa.hpp"
inline MatsCena criarMatsCena(Cena& c, const Fonte& f) {
  MatsCena N; auto m = [&](Tipo t, uint32_t a, uint32_t b = 0, float e = 1, bool k = false, int im = -1) { return c.material({t, hex(a), hex(b), e, k, im}); };
  auto txt = [&](const char* s, int w, int h, float mg = .1f) { c.imgs.push_back(f.carimbo(s, w, h, mg)); return (int)c.imgs.size() - 1; };
  N.ladrilho = m(LADRILHO, 0xd0563a, 0x2f7f8c); N.parede = m(REBOCO, 0xf6dfae); N.paredeQuarto = m(REBOCO, 0xbfe0d6); N.azulejo = m(AZULEJO, 0xeaf3ee, 0x8cc9c4, 2); N.assoalho = m(MADEIRA, 0xc58a50, 0x8a5730, 1);
  N.geladeira = m(PINTURA, 0x5fbfb4, 0, 1, true); N.xadrez = m(XADREZ, 0xd8452c, 0xfdf6e8); N.nota = m(NOTA, 0x8fc49a, 0x5fa377, 1, true); N.pizza = m(PIZZA, 0, 0, 1, true); N.massa = m(LISO, 0xd9984a, 0, 1, true);
  N.calc = m(PINTURA, 0x2f4a86, 0, 1, true); N.tecla = m(LISO, 0x1b2740, 0, 1, true); N.teclaC = m(LISO, 0xe2502f, 0, 1, true); N.papel = m(LISO, 0xfbf6ea, 0, 1, true); N.moeda = m(METAL, 0xf6bd27, 0, 1, true);
  const char* v[4] = {"4.000", "30%", "1.200", "0"}; for (int i = 0; i < 4; i++) N.telas[i] = txt(v[i], 800, 294, .07f); N.tela = m(IMAGEM, 0xbfe3b4, 0x1d3a24, 1, false, N.telas[0]);
  N.aluguel = m(IMAGEM, 0xf6bd27, 0x2b1a12, 1, true, txt("ALUGUEL", 800, 316, .08f)); N.banco = m(IMAGEM, 0x2f4a86, 0xf6bd27, 1, false, txt("BANCO", 800, 313)); N.bilhete = m(IMAGEM, 0xfff2a8, 0xc3341c, .6f, true, txt("VENCEU", 390, 480)); N.boleto = m(IMAGEM, 0xfffdf4, 0xc3341c, 1, true, txt("BOLETO", 600, 340));
  for (int i = 0; i < 6; i++) { char s[12]; snprintf(s, 12, "ANO %d", i * 2 + 1); N.calend[i] = m(IMAGEM, i & 1 ? 0xfffdf4 : 0xffe9c2, i & 1 ? 0xc3341c : 0x2f4a86, 1, true, txt(s, 500, 600)); }
  N.quadro = m(IMAGEM, 0xfdf6e8, 0x2f8f86, .6f, false, txt("LAR", 500, 395)); N.amarela = m(REBOCO, 0xf8cf66); N.rosa = m(REBOCO, 0xf0a08c); N.telha = m(LISO, 0xcf6a3c); N.cimento = m(REBOCO, 0xdccdb2); N.lencol = m(TECIDO, 0x4fb3aa, 0, 1, true);
  { Imagem im(600, 800); Desenho d; auto L = [&](float x0, float x1, float y, float r) { d.risco(tubo({{x0, y}, {x1, y}}, r, r), {1, 1, 1}); }; d.risco(f.texto("CONTRATO", {70, 322}, 38), {1, 1, 1}); for (int k = 0; k < 11; k++) L(-230, k % 4 == 3 ? 60 : 230, 240 - k * 36, 4.5f); L(-60, 240, -300, 3); d.risco(f.texto("x", {-90, -285}, 30), {1, 1, 1}); d.pintar(im, {300, 400}, 1); c.imgs.push_back(im); N.contrato = m(IMAGEM, 0xfffdf4, 0x4a5570, 1, true, c.imgs.size() - 1); }
  return N;
}
