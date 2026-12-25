"""Efeitos e música do piloto, presos a tempos.json. Uso: python3 videos/piloto-chave/som.py"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../ferramentas"))
from sons import *
S = Som(__file__); poe, ini, pal, C = S.poe, S.ini, S.pal, S.C; T = {"total": S.total}
S.cortes()
poe("moeda cai", moeda(), .30, -15, .3); poe("moeda quica", moeda(2900), .53, -20, .3)
for k in range(3): poe("nota", papel(.12), .05 + k * .385, -22, -.2)
d2 = (ini(3) - ini(2)) * .80 / 11
for k in range(11): poe("folha voa", papel(.13), ini(2) + k * d2, -22 + 2 * (k % 2), np.sin(k * 2.1) * .7)
poe("ANO 11", pop(300), ini(2) + 10 * d2, -17)
for k in range(6): poe("moeda empilha", moeda(2300 + 170 * k), ini(3) + .10 + k * .085, -24, .3)
poe("prédio cresce", norma(fade(varre(.55, 90, 420) * np.linspace(.3, 1, int(.55 * SR)) + .25 * banda(ruido(.55), 200, 1500), .02, .12)), ini(3) + .10, -20, .2); poe("prédio pronto", pop(300), ini(3) + .62, -17, .2)
poe("taças", tacas(), ini(4) + .16, -18, -.4); poe("Nilo pula", mola(.35, 230), ini(4) + .18, -20, .4)
poe("mar", mar(pal(5, 2) - ini(5) + .3), ini(5) - .05, -25); poe("pino cai", batida(), ini(5) + .12, -19); poe("pino", pop(520), ini(5) + .14, -17)
for k, a in enumerate((.05, .62, 1.25)): poe("aluguel sobe", mola(.42, 170 + 45 * k), pal(5, 2) + a, -16, .3)
d6 = C[5]["f"] - ini(6); poe("balão murcha", murcha(d6 * .72), ini(6) + .10, -23, .3); poe("balão no chão", grave(batida(), 500), ini(6) + d6 * .88, -19, .3)
poe("susto", batida(), ini(7) + .01, -17); t7 = pal(7, 2); poe("porta girando", giro(ini(8) - t7), t7, -20); poe("latido", latido(), t7 + .55, -18, .4); poe("latido", latido(), t7 + .75, -19, .4); poe("latido", latido(), t7 + 1.75, -19, -.3)
poe("calculadora cai", batida(), ini(8) + .30, -10, .2)
for k in range(4): poe("moedas pulam", moeda(2400 + 230 * k), ini(8) + .55 + .05 * k, -23, -.5 + .3 * k)
for k in range(3): poe("tecla", clique(), ini(9) + .02 + .12 * k, -17, .3)
poe("renda aparece", pop(380), pal(9, 1) + .02, -18); poe("tecla", clique(), pal(9, 5), -15, .3); poe("tecla", clique(), pal(9, 5) + .13, -17, .3); poe("parcela: sino", sino([(1568, 1), (2093, .8), (3136, .4)], .8, 5), pal(9, 8), -15, .1)
for k in range(3): poe("fatia salta", pop(330 + 110 * k), ini(10) + .12 + .10 * k, -15, -.3 + .3 * k)
poe("30%", sino([(1319, 1), (1976, .6)], .5, 7), ini(10) + .42, -19, .3)
d11 = C[10]["f"] - ini(11); poe("caneta", lapis(d11 * .8), ini(11) + .06, -19, .1)
poe("mar", mar(C[11]["f"] - ini(12) + .4), ini(12) - .1, -25); poe("chave ergue", whoosh(.26, 900, 4200), ini(12) + .10, -19, .3); poe("chave brilha", sino([(2637, 1), (3951, .7), (5274, .5)], .9, 4), ini(12) + .30, -17, .3); poe("gaivota", gaivota(), ini(12) + .75, -27, -.6); poe("gaivota", gaivota(), ini(12) + 1.05, -29, -.6)
poe("ronco", ronco(), ini(13) + .10, -21, -.2); poe("boleto cai", papel(.3), pal(13, 5) + .05, -20, .4); poe("boleto pousa", papel(.12), pal(13, 8), -18, .1); poe("câmera revela", whoosh(.45, 350, 1800), pal(13, 9) - .10, -18); poe("ronco", ronco(), pal(13, 9) + .55, -20, -.4)
poe("mar", mar(T["total"] - ini(14) + .2), ini(14) - .1, -26); poe("balão direct", pop(460), pal(14, 5) + .02, -13, -.2); poe("aviso direct", sino([(1760, 1), (2637, .7)], .5, 7), pal(14, 5) + .10, -17, -.2); poe("latido", latido(), pal(14, 8) + .35, -20, .4)
S.musica(vira=ini(9)); S.mixa()   # menor no aperto, maior quando a conta fecha
