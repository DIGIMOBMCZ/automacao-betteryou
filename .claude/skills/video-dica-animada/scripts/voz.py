"""Cria voz.wav e tempos.json (o segundo de cada palavra) a partir do cenas.json.
  python3 voz.py <pasta> texto               mostra o texto que vai para a voz e o número de letras (custo)
  python3 voz.py <pasta> guia [modelo.onnx]  voz provisória grátis (Piper)
  python3 voz.py <pasta> real voz.wav        depois do "guia": troca a estimativa pelo tempo medido
  python3 voz.py <pasta> real narracao.mp3   voz de verdade: acha cada palavra com Whisper"""
import difflib, json, os, re, subprocess, sys, unicodedata, wave
os.environ.setdefault("HF_HUB_DISABLE_XET", "1")   # baixa o Whisper pelo caminho comum do Hugging Face
import numpy as np
SR = 48000
pasta, modo = sys.argv[1:3]
R = json.load(open(f"{pasta}/cenas.json"))
# grafia falada: muda só o texto que vai para a voz, nunca a tela
FALA = {"IA": "i-á", "IAs": "i-ás", "skill": "esquil", "skills": "esquils", "Reels": "ríus", **R.get("pronuncia", {})}
def tokens(fala):
    out = []
    for w in fala.replace("/", " ").split():
        m = re.match(r"^([*_!])(.+)\1([.,:;?!…]*)$", w); t, p = (m[2], m[3]) if m else (w, "")
        nu = re.match(r"^(.*?)([.,:;?!…]*)$", t); base, p = nu[1], nu[2] + p
        out.append((base + p, FALA.get(base, base.lower() if base.isupper() and len(base) > 2 else base) + p))
    return out
cenas = [tokens(c["fala"]) for c in R["cenas"]]
frases = [" ".join(f for _, f in c) for c in cenas]
def grava(som, cs, total, fonte):
    for a, b in zip(cs, cs[1:] + [{"i": total}]): a["f"] = round(b["i"], 3)
    json.dump({"fonte": fonte, "total": round(total, 3), "cenas": cs}, open(f"{pasta}/tempos.json", "w"), ensure_ascii=False, indent=1)
    w = wave.open(f"{pasta}/voz.wav", "wb"); w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR)
    w.writeframes((np.clip(som, -1, 1) * 32767).astype("<i2").tobytes()); w.close(); print(f"{len(cs)} cenas, {total:.1f} s")
def pcm(arq, sr=SR, af=None):
    return np.frombuffer(subprocess.run(["ffmpeg", "-v", "error", "-i", arq, *(["-af", af] if af else []), "-ac", "1", "-ar", str(sr), "-f", "f32le", "-"], capture_output=True, check=True).stdout, np.float32).copy()
if modo == "texto":
    t = "\n".join(frases); print(t, f"\n\n{len(t)} letras, perto de {len(t)} créditos no ElevenLabs")
elif modo == "guia":
    from piper import PiperVoice, SynthesisConfig
    v = PiperVoice.load(sys.argv[3] if len(sys.argv) > 3 else os.path.expanduser("~/.cache/video-dica/faber.onnx")); sr0 = v.config.sample_rate
    som, cs, t = [np.zeros(int(.1 * SR))], [], .1
    for n, (toks, fr) in enumerate(zip(cenas, frases)):
        a = np.concatenate([c.audio_int16_array for c in v.synthesize(fr, SynthesisConfig(length_scale=.92))]).astype(float) / 32768
        a = np.interp(np.arange(int(len(a) * SR / sr0)) * sr0 / SR, np.arange(len(a)), a); on = np.where(np.abs(a) > .012)[0]; a = a[max(0, on[0] - 400):on[-1] + 1500]; a[-1200:] *= np.linspace(1, 0, 1200)
        d = len(a) / SR; ps = [len(re.sub(r"\W", "", f)) + 1.6 + (3.5 if f[-1] in ".,:?!" and i < len(toks) - 1 else 0) for i, (_, f) in enumerate(toks)]; x = t; w = []
        for (p, _), k in zip(toks, ps): w.append({"p": p, "i": round(x, 3), "f": round(x + d * k / sum(ps), 3)}); x += d * k / sum(ps)
        pausa = R["cenas"][n].get("pausa", .16); cs.append({"i": round(t if n else 0, 3), "palavras": w}); som += [a, np.zeros(int(pausa * SR))]; t += d + pausa
    som.append(np.zeros(int(.7 * SR))); grava(np.concatenate(som), cs, t + .7, "voz provisória")
elif modo == "real":
    from faster_whisper import WhisperModel
    limpa = lambda s: re.sub(r"\W", "", unicodedata.normalize("NFD", s.lower()).encode("ascii", "ignore").decode())
    som = pcm(sys.argv[3], af="silenceremove=start_periods=1:start_threshold=-45dB:start_silence=0.1"); arq = f"{pasta}/voz.wav"; dur = len(som) / SR
    w = wave.open(arq, "wb"); w.setnchannels(1); w.setsampwidth(2); w.setframerate(SR); w.writeframes((np.clip(som, -1, 1) * 32767).astype("<i2").tobytes()); w.close()
    rot = [(c, p, limpa(f)) for c, toks in enumerate(cenas) for p, f in toks]
    seg, _ = WhisperModel(R.get("whisper", "small"), device="cpu", compute_type="int8").transcribe(pcm(arq, 16000), language="pt", word_timestamps=True, initial_prompt=" ".join(p for _, p, _ in rot))
    ouv = [(limpa(x.word), x.start, x.end, x.word.strip()) for s in seg for x in s.words if limpa(x.word)]; t = [None] * len(rot)
    for a, b, n in difflib.SequenceMatcher(None, [r[2] for r in rot], [o[0] for o in ouv], autojunk=False).get_matching_blocks():
        for k in range(n): t[a + k] = ouv[b + k][1:3]
    faltou = [r[1] for r, x in zip(rot, t) if not x]; print(f"{len(rot) - len(faltou)} de {len(rot)} palavras reconhecidas. OUVIR estas:", ", ".join(faltou) or "nenhuma")
    assert len(faltou) < .35 * len(rot), "a gravação não bate com o roteiro"
    i = 0
    while i < len(t):   # palavra não reconhecida divide o intervalo entre as vizinhas
        if t[i]: i += 1; continue
        j = i
        while j < len(t) and not t[j]: j += 1
        a, b = t[i - 1][1] if i else 0, t[j][0] if j < len(t) else dur; q = [len(rot[k][1]) + 1 for k in range(i, j)]; x = a
        for k in range(i, j): d = (b - a) * q[k - i] / sum(q); t[k] = (x, x + d); x += d
        i = j
    cs = []
    for c in range(len(cenas)):
        ws = [{"p": rot[k][1], "i": round(float(t[k][0]), 3), "f": round(float(t[k][1]), 3)} for k in range(len(rot)) if rot[k][0] == c]; cs.append({"i": ws[0]["i"] if c else 0, "palavras": ws})
    total = max(dur, cs[-1]["palavras"][-1]["f"]) + .7; grava(np.concatenate([som, np.zeros(int((total - dur) * SR))]), cs, total, os.path.basename(sys.argv[3]))
