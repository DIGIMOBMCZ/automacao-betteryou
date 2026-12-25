"""Efeitos e música, presos a tempos.json. Uso: python3 videos/<nome>/som.py"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../ferramentas"))
from sons import *
S = Som(__file__)
S.cortes()                                                          # sopro em cada troca de cena
S.poe("placa sobe", mola(.42, 200), S.ini(1) + .15, -17, .3)
S.poe("calculadora cai", batida(), S.ini(2) + .22, -11, .2)
S.poe("chave", sino([(2637, 1), (3951, .7)], .8, 4), S.ini(3) + .2, -18, .3)
S.musica(vira=S.ini(2))                                             # menor antes, maior depois
S.mixa()
