"""Trilha e efeitos feitos por código: caixinha de música com "Noite Feliz" (Franz Gruber, 1818, domínio público),
mais vento, grilos, batidas na porta, fogueira, cinzel e o brilho da estrela, no tempo de plan.json."""
import json
import wave
from pathlib import Path

import numpy as np

SR = 48000
P = Path(__file__).parent
plan = json.loads((P / "plan.json").read_text())
T = sum(s["n"] for s in plan["shots"]) / 24
N = int(T * SR)
rng = np.random.default_rng(3)


def grava(nome, x):
    x = np.clip(x, -1, 1)
    with wave.open(str(P / "audio" / nome), "wb") as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR)
        w.writeframes((x * 32767).astype("<i2").tobytes())


def soma(b, x, t, g=1.0):
    i = int(t * SR)
    if 0 <= i < len(b):
        x = x[:len(b) - i]
        b[i:i + len(x)] += g * x


def hz(m):
    return 440 * 2 ** ((m - 69) / 12)


def sino(m, d=2.6):
    t = np.arange(int(d * SR)) / SR
    f = hz(m)
    return (np.sin(2 * np.pi * f * t) * np.exp(-2.4 * t) + 0.35 * np.sin(2 * np.pi * f * 3.01 * t) * np.exp(-6 * t)
            + 0.12 * np.sin(2 * np.pi * f * 5.4 * t) * np.exp(-14 * t)) * np.minimum(1, t / 0.003)


def pad(m, d):
    t = np.arange(int((d + 0.6) * SR)) / SR
    env = np.minimum(1, t / 0.7) * np.minimum(1, np.maximum(0, (d + 0.6 - t) / 0.6))
    return sum(np.sin(2 * np.pi * hz(m) * k * (1 + c) * t) / k ** 2 for k in (1, 2, 3) for c in (-0.0012, 0.0012)) * env * 0.5


C4, D4, E4, F4, G4, A4, B4, C5, D5, E5, F5 = 60, 62, 64, 65, 67, 69, 71, 72, 74, 76, 77
noite = [(G4, 1.5), (A4, .5), (G4, 1), (E4, 3)]
la = [(A4, 2), (A4, 1), (C5, 1.5), (B4, .5), (A4, 1)]
mel = noite * 2 + [(D5, 2), (D5, 1), (B4, 3), (C5, 2), (C5, 1), (G4, 3)] + (la + noite) * 2 + \
    [(D5, 2), (D5, 1), (F5, 1.5), (D5, .5), (B4, 1), (C5, 3), (E5, 3), (C5, 1.5), (G4, .5), (E4, 1), (G4, 1.5), (F4, .5), (D4, 1), (C4, 6)]
C, F, G = (48, 55, 64), (53, 60, 69), (43, 55, 62)
ac = [C, C, C, C, G, G, C, C, F, F, C, C, F, F, C, C, G, G, C, C, C, G, C, C]
bt = (T - 1.0) / 72
mus = np.zeros(N + SR * 4)
t = 0.6
for m, d in mel:
    soma(mus, sino(m + 12), t, 0.20)
    t += d * bt
for k, c in enumerate(ac):
    for q, m in enumerate(c):
        soma(mus, pad(m, 3 * bt), 0.6 + 3 * k * bt, 0.05)
        soma(mus, sino(m + 12, 1.8), 0.6 + (3 * k + q) * bt, 0.05)
grava("trilha.wav", mus[:N] * 0.55)


def ruido(d, lo, hi):
    n = int(d * SR)
    X = np.fft.rfft(rng.standard_normal(n))
    f = np.fft.rfftfreq(n, 1 / SR)
    x = np.fft.irfft(X * (1 / (1 + (lo / np.maximum(f, 1)) ** 4)) * (1 / (1 + (f / hi) ** 4)), n)
    return x / np.abs(x).max()


def batida(f, d=0.16, hi=900):
    t = np.arange(int(d * SR)) / SR
    return (np.sin(2 * np.pi * f * t) * np.exp(-32 * t) + 0.5 * ruido(d, 100, hi) * np.exp(-60 * t))


fx, ini, g = np.zeros(N + SR * 4), {}, 0
for s in plan["shots"]:
    ini[s["shot"]] = (g / 24, s["n"])
    g += s["n"]


def cama(nome, x, vol):
    a, n = ini[nome]
    d = n / 24
    x = x[:int(d * SR)].copy()
    r = int(0.15 * SR)
    x[:r] *= np.linspace(0, 1, r); x[-r:] *= np.linspace(1, 0, r)
    soma(fx, x, a, vol)


for c in ("s01", "s06a", "s07"):
    d = ini[c][1] / 24
    tt = np.arange(int(d * SR)) / SR
    cama(c, ruido(d, 120, 420) * (0.6 + 0.4 * np.sin(2 * np.pi * 0.23 * tt)), 0.10)
for c in ("s04a", "s04b", "s05", "s10"):
    d = ini[c][1] / 24
    tt = np.arange(int(d * SR)) / SR
    cama(c, np.sin(2 * np.pi * 4300 * tt) * (np.sin(2 * np.pi * 21 * tt) > 0.2) * (np.sin(2 * np.pi * 0.9 * tt) > 0.1), 0.006)
a0, n = ini["s01"]
for k in range(n):
    if k and int(k * 0.2 / np.pi) != int((k - 1) * 0.2 / np.pi):
        soma(fx, batida(150, 0.09, 500), a0 + k / 24, 0.10)
a0, n = ini["s04a"]
for k in range(1, n // 2):
    if np.sin(k * 0.62) > -0.95 >= np.sin((k + 1) * 0.62):
        soma(fx, batida(170), a0 + k / 24, 0.42)
a0, n = ini["s05"]
cr = np.zeros(int(n / 24 * SR))
for _ in range(int(n / 24 * 14)):
    soma(cr, ruido(0.012, 900, 5000) * np.linspace(1, 0, int(0.012 * SR)), rng.uniform(0, n / 24 - .05), rng.uniform(0.1, 0.6))
cama("s05", cr + 0.25 * ruido(n / 24, 80, 500), 0.16)
for q, m in enumerate((84, 88, 91, 96)):
    soma(fx, sino(m, 3), a0 + n / 24 * 0.42 + q * 0.09, 0.10)
a0, n = ini["s08"]
for k in range(1, n):
    if np.sin(k * 0.5) > -0.95 >= np.sin((k + 1) * 0.5):
        soma(fx, batida(2100, 0.1, 6000), a0 + k / 24, 0.09)
c = next(l["start"] for l in plan["lines"] if l.get("card"))
tt = np.arange(int(2.2 * SR)) / SR
soma(fx, np.sin(2 * np.pi * (58 - 11 * tt) * tt) * np.exp(-2.6 * tt), c, 0.45)
grava("efeitos.wav", fx[:N])
print(f"trilha.wav e efeitos.wav: {T:.1f} s")
