// Elenco pronto. Personagem novo: copie uma função, mude o Visual e confira com make elenco (LEIAME).
#pragma once
#include "nilo.hpp"
// Dona Cida: coque grisalho, óculos e vestido de poá.
inline Visual donaCida() { Visual v; v.roupa = hex(0x7b3f8c); v.estampa = poa(hex(0xf6e3b4)); v.gola = hex(0xf6e3b4); v.sapato = hex(0x3a2a4a); v.cabelo = hex(0xb9b4bb); v.sobrancelha = hex(0x7d7782); v.corte = COQUE; v.chapeu = SEM_CHAPEU; v.camisaAberta = v.bigode = false; v.vestido = v.oculos = v.brinco = true; v.oculosCor = hex(0xc1332a); return v; }
// Jéssica: cabelo cacheado, brinco e camiseta listrada.
inline Visual jessica() { Visual v; v.roupa = hex(0xfdf6e8); v.estampa = listras(hex(0x1fa39a)); v.gola = hex(0x1fa39a); v.calca = hex(0x2f4a86); v.sapato = hex(0xe2502f); v.cabelo = hex(0x3a2016); v.corte = CACHEADO; v.chapeu = SEM_CHAPEU; v.camisaAberta = v.bigode = false; v.cilios = v.brinco = true; return v; }
// Beto: boné, barba e camisa xadrez.
inline Visual beto() { Visual v; v.roupa = hex(0x2f6fae); v.estampa = xadrezado(hex(0x16324f)); v.gola = hex(0x4a8bcb); v.calca = hex(0x6b5a45); v.barra = hex(0x8f7c62); v.sapato = hex(0x33302e); v.cabelo = hex(0x2a1a12); v.chapeu = BONE; v.chapeuCor = hex(0xe2502f); v.fita = hex(0xfdf6e8); v.bigode = false; v.barba = true; return v; }
// Lia: cabelo longo e camiseta lisa. Nada de roupa dourada: some atrás da palavra dourada da legenda.
inline Visual lia() { Visual v; v.roupa = hex(0x1fa39a); v.estampa = lisa(); v.gola = hex(0x178078); v.calca = hex(0x3a4f7a); v.sapato = hex(0xf3e6cd); v.cabelo = hex(0x6b3418); v.corte = LONGO; v.chapeu = SEM_CHAPEU; v.camisaAberta = v.bigode = false; v.cilios = true; return v; }
// Neide, feirante: cabelo curto, lenço amarrado de lado, camisa xadrez e avental.
inline Visual neide() { Visual v; v.roupa = hex(0xfdf6e8); v.estampa = xadrezado(hex(0xe2502f), 9); v.gola = hex(0xe2502f); v.calca = hex(0x3a4f7a); v.sapato = hex(0x8a5128); v.cabelo = hex(0x33201a); v.corte = CHANEL; v.chapeu = SEM_CHAPEU; v.camisaAberta = v.bigode = false; v.cilios = v.brinco = v.avental = v.lenco = true; return v; }
