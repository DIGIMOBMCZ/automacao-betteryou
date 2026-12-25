"""Troca a voz-guia pela voz de verdade.
Uso: python3 ferramentas/tempos_da_voz.py videos/<nome> narracao.mp3 [modelo=modelos/whisper-small]
Acha o tempo de cada palavra do roteiro na gravação e refaz voz.wav e tempos.json."""
import difflib, json, re, subprocess, sys, unicodedata
import numpy as np
from faster_whisper import WhisperModel
pasta, audio = sys.argv[1:3]; modelo = sys.argv[3] if len(sys.argv) > 3 else "modelos/whisper-small"
falas = [l.split("|")[3].strip() for l in open(f"{pasta}/cenas.md") if re.match(r"\|\s*\d", l)]
limpa = lambda s: re.sub(r"\W", "", unicodedata.normalize("NFD", s.lower()).encode("ascii", "ignore").decode())
subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", audio, "-af", "silenceremove=start_periods=1:start_threshold=-45dB:start_silence=0.08", "-ac", "1", "-ar", "48000", f"{pasta}/voz.wav"], check=True)
dur = float(subprocess.run(["ffprobe", "-v", "error", "-show_entries", "format=duration", "-of", "csv=p=0", f"{pasta}/voz.wav"], capture_output=True, text=True).stdout)
som = np.frombuffer(subprocess.run(["ffmpeg", "-v", "error", "-i", f"{pasta}/voz.wav", "-ac", "1", "-ar", "16000", "-f", "f32le", "-"], capture_output=True, check=True).stdout, np.float32)
rot = [(c, w) for c, f in enumerate(falas) for w in f.split()]; M = WhisperModel(modelo, device="cpu", compute_type="int8"); casou = -1
for dica in (" ".join(falas), None):   # o roteiro como dica ajuda muito, mas modelo pequeno às vezes se perde com ela: fica o melhor dos dois
    seg, _ = M.transcribe(som, language="pt", word_timestamps=True, initial_prompt=dica); ouv = [(limpa(w.word), w.start, w.end) for s in seg for w in s.words if limpa(w.word)]; u = [None] * len(rot)
    for a, b, n in difflib.SequenceMatcher(None, [limpa(w) for _, w in rot], [o[0] for o in ouv], autojunk=False).get_matching_blocks():
        for k in range(n): u[a + k] = ouv[b + k][1:]
    q = sum(x is not None for x in u)
    if q > casou: t, casou = u, q
    if casou > .9 * len(rot): break
print(f"{casou} de {len(rot)} palavras do roteiro reconhecidas"); assert casou > .65 * len(rot), "a gravação não bate com o roteiro"
i = 0
while i < len(t):   # palavras não reconhecidas dividem o intervalo entre as vizinhas
    if t[i]: i += 1; continue
    j = i
    while j < len(t) and not t[j]: j += 1
    a, b = t[i - 1][1] if i else 0, t[j][0] if j < len(t) else dur; p = [len(rot[k][1]) + 1 for k in range(i, j)]; x = a
    for k in range(i, j): d = (b - a) * p[k - i] / sum(p); t[k] = (x, x + d); x += d
    i = j
# o reconhecimento costuma pôr o início da palavra dentro da pausa: encosta no som
z = np.abs(som); z = z[:len(z) // 160 * 160].reshape(-1, 160).max(1); alto = z > z.max() * .03
for k, (x, y) in enumerate(t):
    n = int(round(x * 100)); m = n
    while m < len(alto) and not alto[m]: m += 1
    if .04 < (m - n) / 100 < .9: d = m / 100 - x; y = max(y, x + d + .10); t[k] = (x + d, y)
for k in range(1, len(t)):   # sem voltar no tempo
    if t[k][0] <= t[k - 1][0]: t[k] = (t[k - 1][0] + .06, max(t[k][1], t[k - 1][0] + .12))
cenas = []
for c in range(len(falas)):
    w = [{"p": rot[k][1], "i": round(t[k][0], 3), "f": round(t[k][1], 3)} for k in range(len(rot)) if rot[k][0] == c]; cenas.append({"cena": c + 1, "i": w[0]["i"] if c else 0, "palavras": w})
total = round(max(dur, cenas[-1]["palavras"][-1]["f"] + .55), 3)
for a, b in zip(cenas, cenas[1:] + [{"i": total}]): a["f"] = b["i"]
json.dump({"fonte": audio.split("/")[-1], "total": total, "cenas": cenas}, open(f"{pasta}/tempos.json", "w"), ensure_ascii=False, indent=1); print("total", total, "s")
