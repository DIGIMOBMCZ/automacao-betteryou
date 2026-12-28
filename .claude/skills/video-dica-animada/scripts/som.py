"""Efeitos e trilha feitos por código, presos às palavras. python3 som.py <pasta>  ->  saida/mix.wav e saida/efeitos.wav"""
import json, re, subprocess, sys, wave
import numpy as np
from scipy.signal import butter, sosfilt
SR = 48000; pasta = sys.argv[1]; R = json.load(open(f"{pasta}/cenas.json")); T = json.load(open(f"{pasta}/tempos.json")); N = int(T["total"] * SR); rng = np.random.default_rng(7)
tt = lambda d: np.arange(int(d * SR)) / SR
banda = lambda x, a, b: sosfilt(butter(2, [a, b], "band", fs=SR, output="sos"), x)
db = lambda x: 10 ** (x / 20)
def sopro(d=.42):   # pico no meio: cai em cima do corte
    t = tt(d); r = rng.standard_normal(len(t)); e = np.sin(np.pi * t / d) ** 3; return (banda(r, 300, 1400) * (1 - t / d) + banda(r, 1200, 6000) * t / d) * e * 1.6
def pop(f=520): t = tt(.12); return np.sin(2 * np.pi * (f * t + 260 * t ** 2 * 6)) * np.exp(-t * 38)
def batida(): t = tt(.5); return np.sin(2 * np.pi * (48 * t + 9 * (1 - np.exp(-t * 26)))) * np.exp(-t * 9) + banda(rng.standard_normal(len(t)), 1500, 7000) * np.exp(-t * 60) * .5
def clique(): t = tt(.03); return banda(rng.standard_normal(len(t)), 1800, 7000) * np.exp(-t * 190) * 2
def sino(f=880): t = tt(1.1); return sum(np.sin(2 * np.pi * f * m * t) * a * np.exp(-t * q) for m, a, q in [(1, .6, 4), (2, .3, 6), (3.01, .15, 9)])
fx = np.zeros((N, 2))
def poe(s, em, vol, lado=0):
    i = max(0, int(em * SR)); s = s[:max(0, N - i)] * db(vol); fx[i:i + len(s), 0] += s * (1 - max(0, lado)); fx[i:i + len(s), 1] += s * (1 + min(0, lado))
for n, (c, k) in enumerate(zip(R["cenas"], T["cenas"])):
    if n: poe(sopro(), k["i"] - .24, -15, .25 * (-1) ** n)
    if c.get("vira"): poe(sopro(.26), k["palavras"][c["vira"]["em"] - 1]["i"] - .15, -17, -.2)
    for w, p in zip(c["fala"].replace("/", " ").split(), k["palavras"]):
        if re.match(r"^!.+!", w): poe(batida(), p["i"] - .02, -11)
        elif w[0] == "_": poe(sino(), p["i"], -25, .3)
    for o in ([c["obj"]] if isinstance(c.get("obj"), dict) else c.get("obj", [])):
        a = k["palavras"][min(o.get("em", 1), len(k["palavras"])) - 1]["i"]; poe(pop(), a - .05, -17, .2)
        if o["tipo"] == "janela":
            q = len(o["texto"].replace("**", "")); cps = o.get("cps", 38)
            for j in range(0, q, 2):
                if a + .1 + j / cps < k["f"]: poe(clique(), a + .1 + j / cps, -29 + 4 * rng.random(), .3)
        if o["tipo"] == "numero":
            for j in range(16): poe(clique(), a + 1.1 * (j / 16) ** 1.8, -23)
        if o["tipo"] == "lista":
            for j, w in enumerate(o.get("passos", [])): poe(pop(440 + 110 * j), k["palavras"][w - 1]["i"], -14)
# trilha: baixo + acorde pulsando, 104 bpm, menor até a última cena e abre no final
bpm = R.get("bpm", 104); b = 60 / bpm; mus = np.zeros(N); ac = [(55, 220, 261.6, 329.6), (43.65, 174.6, 220, 261.6), (65.4, 196, 261.6, 329.6), (49, 196, 246.9, 293.7)]
for j in range(int(T["total"] / (b / 2)) + 1):
    f = ac[(j // 16) % 4]; t = tt(b * .48); i = int(j * b / 2 * SR); s = sum(np.sin(2 * np.pi * x * t) + .3 * np.sin(4 * np.pi * x * t) for x in f[1:]) * np.exp(-t * 7) * (.13 if j % 2 else .08)
    if j % 4 in (0, 3): s = s + np.sin(2 * np.pi * f[0] * t) * np.exp(-t * 5) * .5
    if j % 2: s = s + banda(rng.standard_normal(len(t)), 6000, 12000) * np.exp(-t * 70) * .12
    s = s[:max(0, N - i)]; mus[i:i + len(s)] += s
mus[-int(.5 * SR):] *= np.linspace(1, 0, int(.5 * SR))
w = wave.open(f"{pasta}/voz.wav"); voz = np.frombuffer(w.readframes(w.getnframes()), "<i2").astype(float) / 32768; voz = np.pad(voz, (0, max(0, N - len(voz))))[:N]
voz *= .16 / np.sqrt(np.mean(voz[np.abs(voz) > .01] ** 2)); j = int(.06 * SR); env = np.sqrt(np.convolve(voz ** 2, np.ones(j) / j, "same")); fala = np.clip(env / .04, 0, 1); fala = np.convolve(fala, np.ones(j * 2) / (j * 2), "same")
mus = mus / np.sqrt(np.mean(mus ** 2)) * .16 * (db(-7) * (1 - fala) + db(-20) * fala); fx *= (1 - .35 * fala)[:, None]
def grava(x, arq):
    w = wave.open(arq, "wb"); w.setnchannels(2); w.setsampwidth(2); w.setframerate(SR); w.writeframes((np.clip(x, -1, 1) * 32767).astype("<i2").tobytes()); w.close()
subprocess.run(["mkdir", "-p", f"{pasta}/saida"]); grava(fx, f"{pasta}/saida/efeitos.wav"); m = fx + (voz + mus)[:, None]; grava(m / max(1, np.abs(m).max() / .98), f"{pasta}/saida/cru.wav")
def med(af): return subprocess.run(["ffmpeg", "-hide_banner", "-i", f"{pasta}/saida/cru.wav", "-af", af, "-f", "null", "-"], capture_output=True, text=True).stderr
d = json.loads("{" + med("loudnorm=I=-14:TP=-1.5:LRA=9:print_format=json").rsplit("{", 1)[1].split("}")[0] + "}")
af = f"loudnorm=I=-14:TP=-1.5:LRA=9:measured_I={d['input_i']}:measured_TP={d['input_tp']}:measured_LRA={d['input_lra']}:measured_thresh={d['input_thresh']}:offset={d['target_offset']}"
subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", f"{pasta}/saida/cru.wav", "-af", af, "-ar", "48000", f"{pasta}/saida/mix.wav"], check=True); print("som pronto")
