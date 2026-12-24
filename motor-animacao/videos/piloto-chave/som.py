"""Efeitos e música do piloto, 100% sintetizados (nenhum som de terceiros), presos a tempos.json.
Uso: python3 videos/piloto-chave/som.py  -> efeitos.wav, musica.wav e mix.wav nesta pasta"""
import json, os, subprocess, sys
import numpy as np
from scipy.signal import butter, sosfilt, resample_poly, lfilter
from scipy.io import wavfile
AQ = os.path.dirname(os.path.abspath(__file__)); SR = 48000; rng = np.random.default_rng(7)
T = json.load(open(f"{AQ}/tempos.json")); C = T["cenas"]; N = int(T["total"] * SR); ini = lambda c: C[c - 1]["i"]; pal = lambda c, p: C[c - 1]["palavras"][p - 1]["i"]
tt = lambda d: np.arange(int(d * SR)) / SR
def banda(x, lo, hi): return sosfilt(butter(2, [lo, min(hi, 20000)], "band", fs=SR, output="sos"), x)
def grave(x, f): return sosfilt(butter(2, f, "low", fs=SR, output="sos"), x)
def ruido(d): return rng.standard_normal(int(d * SR))
def fade(x, a=.003, b=.01): n, m = int(a * SR), int(b * SR); x = x.copy(); x[:n] *= np.linspace(0, 1, n); x[-m:] *= np.linspace(1, 0, m); return x
def norma(x): return x / (np.abs(x).max() + 1e-9)
def varre(d, f0, f1): t = tt(d); f = f0 * (f1 / f0) ** (t / d); return np.sin(2 * np.pi * np.cumsum(f) / SR)
def whoosh(d=.32, f0=500, f1=3000, pico=.45):
    x = ruido(d); t = tt(d) / d; y = np.zeros_like(x); K = 14
    for k in range(K):
        f = f0 * (f1 / f0) ** (k / (K - 1)); y += banda(x, f * .75, f * 1.35) * np.exp(-((t - (k + .5) / K) * K / 2.2) ** 2)
    return norma(fade(y * np.exp(-((t - pico) / .24) ** 2)))
def sino(fs, d, q=5): t = tt(d); return norma(fade(sum(a * np.sin(2 * np.pi * f * t) * np.exp(-t * q * (1 + i * .5)) for i, (f, a) in enumerate(fs)), .001, .02))
def moeda(f=2600): return sino([(f, 1), (f * 1.51, .7), (f * 2.37, .45), (f * 3.3, .2)], .38, 14)
def pop(f=420): d = .11; return norma(fade(varre(d, f, f * 2.3) * np.exp(-tt(d) * 30), .001))
def clique(): d = .035; return norma(fade(banda(ruido(d), 1500, 6000) * np.exp(-tt(d) * 190), .0005) + .4 * fade(np.sin(2 * np.pi * 240 * tt(d)) * np.exp(-tt(d) * 110)))
def batida(): d = .55; t = tt(d); return norma(fade(varre(d, 130, 42) * np.exp(-t * 9) + .7 * banda(ruido(d), 200, 2600) * np.exp(-t * 55) + .25 * np.sin(2 * np.pi * 330 * t) * np.exp(-t * 30), .0005))
def papel(d=.16): t = tt(d) / d; g = grave(np.abs(rng.standard_normal(len(t))) ** 3, 160); return norma(fade(banda(ruido(d), 1800, 9000) * (.3 + norma(g)) * np.sin(np.pi * t) ** .7))
def mola(d=.42, f=190): t = tt(d); return norma(fade(np.sin(2 * np.pi * np.cumsum(f * (1 + .9 * t / d + .35 * np.sin(2 * np.pi * 17 * t) * np.exp(-t * 6))) / SR) * np.exp(-t * 6) + .3 * np.sin(2 * np.pi * 2.76 * f * t) * np.exp(-t * 14)))
def murcha(d): t = tt(d); f = 640 * (.30) ** (t / d) * (1 + .10 * np.sin(2 * np.pi * (9 + 9 * t / d) * t)); s = np.sign(np.sin(2 * np.pi * np.cumsum(f) / SR)) ; return norma(fade(banda(s, 300, 3400) * (.75 + .25 * np.sin(2 * np.pi * 31 * t)) + .5 * banda(ruido(d), 900, 5000), .01, .08))
def latido(): d = .15; t = tt(d); f = 520 * np.exp(-((t / d - .35) / .5) ** 2) + 180; s = 2 * ((np.cumsum(f) / SR) % 1) - 1; return norma(fade(banda(s, 350, 2600) * np.sin(np.pi * t / d) ** .8 + .15 * banda(ruido(d), 800, 3000) * np.sin(np.pi * t / d), .004, .03))
def lapis(d): t = tt(d); return norma(fade(banda(ruido(d), 2500, 8000) * (.25 + np.abs(np.sin(2 * np.pi * 7.5 * t)) ** 1.5) * (.8 + .2 * np.sin(2 * np.pi * 68 * t)), .02, .05))
def ronco(d=.9): t = tt(d); s = 2 * ((t * (62 + 8 * np.sin(np.pi * t / d))) % 1) - 1; return norma(fade(banda(s * (1 + .5 * grave(ruido(d), 60) * 8), 110, 900) * np.sin(np.pi * t / d) ** 2, .05, .1))
def mar(d): t = tt(d); return norma(fade(banda(ruido(d), 250, 3000) * (.45 + .55 * np.sin(np.pi * t / d) ** 2), .15, .3))
def gaivota(): d = .30; t = tt(d); f = 1500 + 700 * np.sin(np.pi * t / d); return norma(fade(np.sin(2 * np.pi * np.cumsum(f) / SR + 1.2 * np.sin(2 * np.pi * np.cumsum(f * .5) / SR)) * np.sin(np.pi * t / d), .02, .05))
def tacas(): return sino([(2093, 1), (3140, .6), (4410, .5), (5605, .3)], .9, 5)
def giro(d): t = tt(d); sv = lambda a, b: (lambda k: k * k * (3 - 2 * k))(np.clip((t - a) / (b - a), 0, 1)); w = 4 * (sv(.22, 1.12) + sv(1.38, 2.25)) * 2 * np.pi; return norma(fade(banda(ruido(d), 260, 1500) * (.35 + .65 * (.5 + .5 * np.sin(w)) ** 3), .05, .08))

fx = np.zeros((N + SR, 2)); lista = []
def poe(nome, x, t, db, pan=0):   # pan -1..1
    a = max(0, int(t * SR)); g = 10 ** (db / 20); e = min(len(x), len(fx) - a); th = (pan + 1) * np.pi / 4; fx[a:a + e, 0] += x[:e] * g * np.cos(th) * 1.41; fx[a:a + e, 1] += x[:e] * g * np.sin(th) * 1.41; lista.append((round(t, 2), nome))
# cortes: sopro curto cujo pico cai no corte
for i, c in enumerate(range(2, 15)): poe("sopro no corte", whoosh(.30, 450 + 60 * (i % 3), 2600 + 300 * (i % 4)), ini(c) - .135, -21, (-1) ** i * .35)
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
fx = fx[:N]

# música: xaxado leve, marimba + baixo + triângulo; menor no aperto, maior quando a conta fecha
BPM = 118; b = 60 / BPM; mu = np.zeros((N + 2 * SR, 2)); hz = lambda m: 440 * 2 ** ((m - 69) / 12); vira = ini(9)
def som(x, t, g, pan=0):
    a = int(t * SR); e = min(len(x), len(mu) - a)
    if e > 0: th = (pan + 1) * np.pi / 4; mu[a:a + e, 0] += x[:e] * g * np.cos(th); mu[a:a + e, 1] += x[:e] * g * np.sin(th)
def marimba(m): t = tt(.45); f = hz(m); return fade(np.sin(2 * np.pi * f * t) * np.exp(-t * 9) + .28 * np.sin(2 * np.pi * 3.93 * f * t) * np.exp(-t * 26), .001, .03)
def baixo(m, d): t = tt(d); f = hz(m); return fade((np.sin(2 * np.pi * f * t) + .30 * np.sin(4 * np.pi * f * t) + .12 * np.sin(6 * np.pi * f * t)) * np.exp(-t * 3.2), .004, .03)
def triang(ab): d = .22 if ab else .05; t = tt(d); return fade((np.sin(2 * np.pi * 4300 * t) + .6 * np.sin(2 * np.pi * 6900 * t)) * np.exp(-t * (14 if ab else 70)), .0005, .01)
def bumbo(): d = .22; return fade(varre(d, 105, 48) * np.exp(-tt(d) * 15), .001, .03)
MENOR = [(45, 0), (41, 1), (43, 1), (40, 1)]; MAIOR = [(48, 1), (43, 1), (45, 0), (41, 1)]
DES = [0, 7, 12, 16, 12, 7, 14, 12]; k = 0
while k * b / 4 < T["total"]:
    t = k * b / 4; s = k % 16; ac = MAIOR if t >= vira - .05 else MENOR; r, M = ac[(k // 16) % 4]
    if s in (0, 3, 6, 8, 11, 14): som(baixo(r, b * .7), t, .34 if s in (0, 8) else .22)
    if s in (0, 6, 8): som(bumbo(), t, .40)
    if s % 2 == 0 or s in (3, 11): n = DES[(s // 2) % 8]; n = 15 if n == 16 and not M else n; som(marimba(r + 12 + n), t, .17, -.35 if s % 4 else .35)
    som(triang(s % 4 == 2), t, .020 if s % 4 == 2 else .010, .5); k += 1
mu = mu[:N]; f = int(.5 * SR); mu[-f:] *= np.linspace(1, 0, f)[:, None]

sr, v = wavfile.read(f"{AQ}/voz.wav"); v = v.astype(float) / 32768; v = v if v.ndim == 1 else v.mean(1); v = resample_poly(v, SR, sr) if sr != SR else v; v = np.pad(v, (0, max(0, N - len(v))))[:N]
rms = lambda x: 20 * np.log10(np.sqrt(np.mean(x[np.abs(x) > 1e-3] ** 2)) + 1e-9)
v = sosfilt(butter(2, 80, "high", fs=SR, output="sos"), v); v *= 10 ** ((-20 - rms(v)) / 20)
env = grave(np.abs(v), 6); duck = 1 - .38 * np.clip(env / .05, 0, 1); mu *= 10 ** ((-20 - 19 - rms(mu.mean(1))) / 20); mu *= duck[:, None] / duck.mean()
fx *= 10 ** (3 / 20)
grava = lambda nome, x: wavfile.write(f"{AQ}/{nome}", SR, (np.clip(x, -1, 1) * 32767).astype(np.int16))
grava("efeitos.wav", fx); grava("musica.wav", mu); mix = v[:, None] + fx + mu; wavfile.write(f"{AQ}/pre.wav", SR, mix.astype(np.float32))
# -14 LUFS com teto de -1,5 dBTP
r = subprocess.run(["ffmpeg", "-hide_banner", "-i", f"{AQ}/pre.wav", "-af", "loudnorm=I=-14:TP=-1.5:LRA=11:print_format=json", "-f", "null", "-"], capture_output=True, text=True).stderr; j = json.loads(r[r.rindex("{"):])
subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", f"{AQ}/pre.wav", "-af", f"volume={-14 - float(j['input_i']) + .6:.2f}dB,aresample=192000,alimiter=limit=0.80:level=disabled:attack=2:release=60,aresample=48000", "-ar", "48000", f"{AQ}/mix.wav"], check=True); os.remove(f"{AQ}/pre.wav")
print(f"voz {rms(v):.1f} dB, música {rms(mu.mean(1)):.1f} dB, efeitos {rms(fx.mean(1)):.1f} dB (rms ativos); {len(lista)} efeitos")
