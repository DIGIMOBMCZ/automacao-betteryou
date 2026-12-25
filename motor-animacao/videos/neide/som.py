"""Efeitos e música, presos a tempos.json. Uso: python3 videos/neide/som.py"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../ferramentas"))
from sons import *
S = Som(__file__); poe, ini, pal = S.poe, S.ini, S.pal
S.cortes()
poe("caixote no chão", papel(.14), .06, -20, .4)
poe("20 ANOS", pop(420), ini(2) + .06, -16); poe("manga erguida", mola(.35, 230), ini(2) + .10, -20, .3)
tV = pal(3, 4)                                                       # o prédio brota em "virou"
poe("prédio brota", norma(fade(varre(.40, 80, 360) * np.linspace(.4, 1, int(.40 * SR)) + .25 * banda(ruido(.40), 200, 1500), .01, .10)), tV, -18, .3); poe("chão treme", batida(), tV + .10, -11, .2)
poe("ideia", sino([(1319, 1), (1976, .7), (2637, .4)], .6, 6), pal(4, 2), -16, -.3)
tM = pal(4, 5)
poe("sopro da câmera", whoosh(.30, 500, 2900), tM - .135, -21, .3)
for k in range(4): poe("corda", papel(.12), tM + .10 + .22 * k, -24, .5)
for k in range(4): poe("corda", papel(.12), ini(5) + .08 + .24 * k, -23, .4)
poe("manga sobe", mola(.45, 170), ini(5) + .06, -17, .4); poe("chegou", sino([(1568, 1), (2093, .8), (3136, .4)], .7, 5), pal(5, 3) + .28, -17, .3)
S.musica(vira=pal(4, 2)); S.mixa()                                   # menor até a ideia, maior depois
