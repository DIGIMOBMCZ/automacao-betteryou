"""Sons 100% sintetizados (nenhum som de terceiros), música e mixagem. Cada vídeo tem o seu som.py, que chama:
  from sons import *
  S = Som(__file__)                        # lê tempos.json da pasta do vídeo
  S.cortes()                               # sopro em cada corte de cena
  S.poe("moeda cai", moeda(), t, -15, .3)  # nome, som, segundo, volume em dB, lado (-1 a 1)
  S.musica(vira=S.ini(9)); S.mixa()        # efeitos.wav, musica.wav e mix.wav
S.ini(cena) e S.pal(cena, palavra) dão o segundo em que a cena ou a palavra começa (1 = primeira)."""
import json, os, subprocess
import numpy as np
from scipy.signal import butter, sosfilt, resample_poly
from scipy.io import wavfile
SR = 48000; rng = np.random.default_rng(7)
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
hz = lambda m: 440 * 2 ** ((m - 69) / 12)
def marimba(m): t = tt(.45); f = hz(m); return fade(np.sin(2 * np.pi * f * t) * np.exp(-t * 9) + .28 * np.sin(2 * np.pi * 3.93 * f * t) * np.exp(-t * 26), .001, .03)
def baixo(m, d): t = tt(d); f = hz(m); return fade((np.sin(2 * np.pi * f * t) + .30 * np.sin(4 * np.pi * f * t) + .12 * np.sin(6 * np.pi * f * t)) * np.exp(-t * 3.2), .004, .03)
def triang(ab): d = .22 if ab else .05; t = tt(d); return fade((np.sin(2 * np.pi * 4300 * t) + .6 * np.sin(2 * np.pi * 6900 * t)) * np.exp(-t * (14 if ab else 70)), .0005, .01)
def bumbo(): d = .22; return fade(varre(d, 105, 48) * np.exp(-tt(d) * 15), .001, .03)
def rms(x): a = x[np.abs(x) > 1e-3]; return 20 * np.log10(np.sqrt(np.mean(a ** 2)) + 1e-9) if len(a) else -99.
# progressões: (nota do baixo em MIDI, 1 = maior, 0 = menor), um acorde por compasso
MENOR = [(45, 0), (41, 1), (43, 1), (40, 1)]; MAIOR = [(48, 1), (43, 1), (45, 0), (41, 1)]

class Som:
    def __init__(s, arquivo):
        s.pasta = os.path.dirname(os.path.abspath(arquivo)); T = json.load(open(f"{s.pasta}/tempos.json")); s.C = T["cenas"]; s.total = T["total"]; s.N = int(s.total * SR); s.fx = np.zeros((s.N + SR, 2)); s.mu = np.zeros((s.N, 2)); s.lista = []
    def ini(s, c): return s.C[c - 1]["i"]
    def fim(s, c): return s.C[c - 1]["f"]
    def pal(s, c, p): return s.C[c - 1]["palavras"][p - 1]["i"]
    def poe(s, nome, x, t, db, pan=0):
        a = max(0, int(t * SR)); g = 10 ** (db / 20); e = min(len(x), len(s.fx) - a); th = (pan + 1) * np.pi / 4
        if e <= 0: print("fora do vídeo:", nome, round(t, 2)); return
        s.fx[a:a + e, 0] += x[:e] * g * np.cos(th) * 1.41; s.fx[a:a + e, 1] += x[:e] * g * np.sin(th) * 1.41; s.lista.append((round(t, 2), nome))
    def cortes(s, db=-21):   # sopro curto, sempre diferente, cujo pico cai no corte
        for i, c in enumerate(range(2, len(s.C) + 1)): s.poe("sopro no corte", whoosh(.30, 450 + 60 * (i % 3), 2600 + 300 * (i % 4)), s.ini(c) - .135, db, (-1) ** i * .35)
    def musica(s, vira=0, bpm=118, menor=MENOR, maior=MAIOR):
        """Xaxado leve: marimba, baixo e triângulo. Tensão (menor) até `vira`, resolução (maior) depois."""
        b = 60 / bpm; mu = np.zeros((s.N + 2 * SR, 2)); des = [0, 7, 12, 16, 12, 7, 14, 12]; k = 0
        def som(x, t, g, pan=0):
            a = int(t * SR); e = min(len(x), len(mu) - a)
            if e > 0: th = (pan + 1) * np.pi / 4; mu[a:a + e, 0] += x[:e] * g * np.cos(th); mu[a:a + e, 1] += x[:e] * g * np.sin(th)
        while k * b / 4 < s.total:
            t = k * b / 4; p = k % 16; ac = maior if t >= vira - .05 else menor; r, M = ac[(k // 16) % len(ac)]
            if p in (0, 3, 6, 8, 11, 14): som(baixo(r, b * .7), t, .34 if p in (0, 8) else .22)
            if p in (0, 6, 8): som(bumbo(), t, .40)
            if p % 2 == 0 or p in (3, 11): n = des[(p // 2) % 8]; n = 15 if n == 16 and not M else n; som(marimba(r + 12 + n), t, .17, -.35 if p % 4 else .35)
            som(triang(p % 4 == 2), t, .020 if p % 4 == 2 else .010, .5); k += 1
        mu = mu[:s.N]; f = int(.5 * SR); mu[-f:] *= np.linspace(1, 0, f)[:, None]; s.mu = mu
    def mixa(s):
        """Voz na frente, música 19 dB abaixo e cedendo à fala, -14 LUFS com teto de -1,5 dBTP."""
        P, N, fx, mu = s.pasta, s.N, s.fx[:s.N], s.mu
        sr, v = wavfile.read(f"{P}/voz.wav"); v = v.astype(float) / 32768; v = v if v.ndim == 1 else v.mean(1); v = resample_poly(v, SR, sr) if sr != SR else v; v = np.pad(v, (0, max(0, N - len(v))))[:N]
        v = sosfilt(butter(2, 80, "high", fs=SR, output="sos"), v); v *= 10 ** ((-20 - rms(v)) / 20)
        env = grave(np.abs(v), 6); duck = 1 - .38 * np.clip(env / .05, 0, 1); 
        if mu.any(): mu = mu * 10 ** ((-20 - 19 - rms(mu.mean(1))) / 20) * duck[:, None] / duck.mean()
        fx = fx * 10 ** (3 / 20)
        grava = lambda nome, x: wavfile.write(f"{P}/{nome}", SR, (np.clip(x, -1, 1) * 32767).astype(np.int16))
        grava("efeitos.wav", fx); grava("musica.wav", mu); mix = v[:, None] + fx + mu; wavfile.write(f"{P}/pre.wav", SR, mix.astype(np.float32))
        # -14 LUFS com teto de -1,5 dBTP
        r = subprocess.run(["ffmpeg", "-hide_banner", "-i", f"{P}/pre.wav", "-af", "loudnorm=I=-14:TP=-1.5:LRA=11:print_format=json", "-f", "null", "-"], capture_output=True, text=True).stderr; j = json.loads(r[r.rindex("{"):])
        subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", f"{P}/pre.wav", "-af", f"volume={-14 - float(j['input_i']) + .6:.2f}dB,aresample=192000,alimiter=limit=0.80:level=disabled:attack=2:release=60,aresample=48000", "-ar", "48000", f"{P}/mix.wav"], check=True); os.remove(f"{P}/pre.wav")
        print(f"voz {rms(v):.1f} dB, música {rms(mu.mean(1)):.1f} dB, efeitos {rms(fx.mean(1)):.1f} dB (rms ativos); {len(s.lista)} efeitos")
