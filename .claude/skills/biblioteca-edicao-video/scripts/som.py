"""Trilha + efeitos sintetizados e sincronizados. uso: python som.py eventos.json saida.wav
eventos.json: {dur, bpm, virada, silencios:[[ini,fim]], sfx:[[tipo, tempo, ganho_db]], [parar]}"""
import json, sys, numpy as np
from scipy.signal import butter, sosfilt
from scipy.io import wavfile
SR = 48000; rng = np.random.default_rng(7)
cfg = json.load(open(sys.argv[1])); N = int(cfg['dur'] * SR); beat = 60 / cfg['bpm']; V = cfg['virada']
db = lambda x: 10 ** (x / 20)
def t_(d): return np.arange(int(d * SR)) / SR
def filt(x, f, k): return sosfilt(butter(2, np.array(f) / (SR / 2), k, output='sos'), x)
def poe(b, x, t, g=0.0):
    i = int(t * SR)
    if i < 0: x = x[-i:]; i = 0
    n = min(len(x), len(b) - i)
    if n > 0: b[i:i + n] += x[:n] * db(g)
def env(n, a, d): t = np.arange(n) / SR; return np.minimum(1, t / a) * np.exp(-np.maximum(0, t - a) / d)
# ---- efeitos. O pico de cada um cai no tempo pedido (deslocamento em PICO).
def whoosh(d=.42):
    n = int(d * SR); x = rng.standard_normal(n); u = np.linspace(0, 1, n); a, b = filt(x, [300, 1400], 'band'), filt(x, [1500, 7000], 'band')
    return (a * (1 - u) + b * u) * np.exp(-((u - .55) / .19) ** 2) * .9
def pop(): t = t_(.09); return np.sin(2 * np.pi * (420 * t + 900 * .02 * (1 - np.exp(-t / .02)))) * env(len(t), .002, .022) * .8
def clique(): t = t_(.05); return filt(rng.standard_normal(len(t)), [1800, 9000], 'band') * env(len(t), .0006, .006) * 1.6
def tecla(): t = t_(.05); return (filt(rng.standard_normal(len(t)), [1200 + 900 * rng.random(), 6500], 'band') * env(len(t), .0006, .005) + .3 * np.sin(2 * np.pi * 190 * t) * env(len(t), .001, .01)) * 1.1
def lamina():
    t = t_(.2); return filt(rng.standard_normal(len(t)), [4500, 14000], 'band') * env(len(t), .012, .03) * 1.1 + .22 * np.sin(2 * np.pi * 3900 * t) * env(len(t), .002, .045)
def baque(): t = t_(.35); return np.sin(2 * np.pi * (58 * t + 90 * .03 * (1 - np.exp(-t / .03)))) * env(len(t), .002, .09) + .25 * filt(rng.standard_normal(len(t)), 900, 'low') * env(len(t), .001, .03)
def risco(): t = t_(.16); return filt(rng.standard_normal(len(t)), [1500, 5200], 'band') * np.sin(np.pi * t / .16) ** .6 * (.7 + .3 * np.sin(2 * np.pi * 55 * t)) * .8
def subida(d=.5): t = t_(d); return filt(rng.standard_normal(len(t)), [900, 9000], 'band') * (t / d) ** 3 * .7
PICO = {'whoosh': .55 * .42, 'subida': .5}
SFX = dict(whoosh=whoosh, pop=pop, clique=clique, tecla=tecla, lamina=lamina, baque=baque, risco=risco, subida=subida)
sfx = np.zeros(N)
for tipo, t, g in cfg['sfx']: poe(sfx, SFX[tipo](), t - PICO.get(tipo, 0), g)
# ---- música: antes da virada = leve e sem sub; depois = 808 a cada compasso, bumbo e chimbal
mus = np.zeros(N); acordes = [[57, 60, 64, 67], [53, 57, 60, 64], [48, 55, 60, 64], [55, 59, 62, 67]]; hz = lambda m: 440 * 2 ** ((m - 69) / 12)
def pluck(m, d=.5): t = t_(d); return sum(np.sin(2 * np.pi * hz(m) * k * t) / k ** 1.7 for k in (1, 2, 3)) * env(len(t), .003, .16)
def b808(m, d): t = t_(d); return np.tanh(1.8 * np.sin(2 * np.pi * (hz(m) * t + 2.2 * (1 - np.exp(-t / .025))))) * np.minimum(1, t / .003) * np.exp(-t / (d * .55)) * np.minimum(1, (d - t) / .03)
def chim(): t = t_(.05); return filt(rng.standard_normal(len(t)), 8000, 'high') * env(len(t), .0008, .012)
off = V % (4 * beat); comp0 = off - 4 * beat; k = 0; t = comp0
while t < cfg['dur']:
    ac = acordes[k % 4]; dep = t >= V - .01
    for i in range(8): poe(mus, pluck(ac[[0, 2, 1, 3, 2, 1, 3, 2][i]] + 12), t + i * beat / 2, -17 if dep else -14)
    pad = sum(np.sin(2 * np.pi * hz(m) * t_(4 * beat) + p) for p, m in enumerate(ac)); poe(mus, pad * np.sin(np.pi * np.linspace(0, 1, len(pad))) ** .4, t, -31)
    if dep:
        poe(mus, b808(ac[0] - 24 if ac[0] > 50 else ac[0] - 12, 4 * beat * .92), t, -7); poe(mus, baque(), t, -7); poe(mus, baque(), t + 2.5 * beat, -10)
        for i in range(8): poe(mus, chim(), t + i * beat / 2, -15 if i % 2 else -19)
        poe(mus, clique(), t + 2 * beat, -9)
    t += 4 * beat; k += 1
g = np.ones(N); tt = np.arange(N) / SR
for a, b in cfg.get('silencios', []): g *= 1 - np.clip((tt - a) / .03, 0, 1) * np.clip((b - tt) / .004, 0, 1)
corte = cfg.get('fim_musica', cfg['dur'] - .5); g *= np.clip(1 - (tt - corte) / .5, 0, 1)
mus *= g; mix = mus + sfx
for nome, x in (('mix', mix), ('musica', mus), ('sfx', sfx)):
    y = np.tanh(x * 1.15) * .84; saida = sys.argv[2] if nome == 'mix' else sys.argv[2].replace('.wav', f'_{nome}.wav')
    wavfile.write(saida, SR, (np.stack([y, y], 1) * 32767).astype(np.int16))
print('ok', cfg['dur'], 's')
