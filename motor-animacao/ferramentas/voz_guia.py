"""Voz-guia provisória (Piper, grátis): uma fala por cena -> voz.wav + tempos.json.
Uso: python3 ferramentas/voz_guia.py videos/<nome> modelo.onnx   (ou "mudo" no lugar do modelo: só estima os tempos)"""
import json, re, sys, wave
import numpy as np

pasta, modelo = sys.argv[1:3]
falas = [l.split("|")[3].strip() for l in open(f"{pasta}/cenas.md") if re.match(r"\|\s*\d", l)]
if modelo == "mudo": sr = 22050; fala = lambda f: .02 * np.sin(np.arange(int(sr * (.25 + .068 * len(f)))) * .05)
else:
    from piper_tts import PiperVoice, SynthesisConfig
    v = PiperVoice.load(modelo); sr = v.config.sample_rate; cfg = SynthesisConfig(length_scale=1.02); fala = lambda f: np.concatenate([c.audio_int16_array for c in v.synthesize(f, cfg)]).astype(float) / 32768
saida, cenas, t = [np.zeros(int(sr * .08))], [], .08
for i, f in enumerate(falas):
    a = fala(f)
    on = np.where(np.abs(a) > .012)[0]; a = a[max(0, on[0] - 200): on[-1] + 900]
    pausa = .13 if f[-1] in ".!" else .06
    d = len(a) / sr; ws = f.split(); peso = [len(re.sub(r"\W", "", w)) + 1.6 + (3 if w[-1] in ".,:?!" else 0) for w in ws]
    k = d / sum(peso); x = t; palavras = []
    for w, p in zip(ws, peso): palavras.append({"p": w, "i": round(x, 3), "f": round(x + p * k, 3)}); x += p * k
    cenas.append({"cena": i + 1, "i": round(t if i else 0, 3), "palavras": palavras}); saida += [a * (modelo != "mudo"), np.zeros(int(sr * pausa))]; t += d + pausa
total = t + .55; saida.append(np.zeros(int(sr * .55)))
for a, b in zip(cenas, cenas[1:] + [{"i": total}]): a["f"] = round(b["i"], 3)
json.dump({"fonte": "voz-guia provisória", "total": round(total, 3), "cenas": cenas}, open(f"{pasta}/tempos.json", "w"), ensure_ascii=False, indent=1)
w = wave.open(f"{pasta}/voz.wav", "wb"); w.setnchannels(1); w.setsampwidth(2); w.setframerate(sr); w.writeframes((np.clip(np.concatenate(saida), -1, 1) * 32767).astype("<i2").tobytes()); w.close()
for c in cenas: print(c["cena"], c["i"], c["f"], " ".join(p["p"] for p in c["palavras"]))
