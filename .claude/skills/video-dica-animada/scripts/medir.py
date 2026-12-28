"""Mede o vídeo pronto contra as metas do estudo. python3 medir.py <video.mp4> [tempos.json]   (sai com 1 se algo falhar)"""
import json, re, subprocess, sys
import numpy as np
v = sys.argv[1]; p = json.loads(subprocess.run(["ffprobe", "-v", "error", "-show_streams", "-show_format", "-of", "json", v], capture_output=True, text=True).stdout)
s = next(x for x in p["streams"] if x["codec_type"] == "video"); w, h, dur = s["width"], s["height"], float(p["format"]["duration"]); fps = eval(s["r_frame_rate"]); W, H = (108, 192) if h > w else (192, 108)
q = np.frombuffer(subprocess.run(["ffmpeg", "-v", "error", "-i", v, "-vf", f"scale={W}:{H}", "-pix_fmt", "gray", "-f", "rawvideo", "-"], capture_output=True, check=True).stdout, np.uint8).reshape(-1, H, W).astype(np.int16)
dif = np.abs(np.diff(q, axis=0)); parado = float((dif.mean((1, 2)) < .12).mean()); k = max(1, round(fps / 5)); longe = (np.abs(q[k:] - q[:-k]) > 18).mean((1, 2)); trocas = []; i = 0
while i < len(longe):   # troca de imagem: mais de 30% da tela mudou em 0,2 s
    if longe[i] > .3: trocas.append(i / fps); i += int(fps * .45)
    else: i += 1
e = subprocess.run(["ffmpeg", "-hide_banner", "-i", v, "-af", "ebur128=peak=true,silencedetect=n=-45dB:d=0.25", "-f", "null", "-"], capture_output=True, text=True).stderr; res = e[e.rfind("Summary:"):]
lufs = float(re.search(r"I:\s+(-?[\d.]+)", res)[1]); pico = float(re.search(r"Peak:\s+(-?[\d.]+)", res)[1]); sil = [float(x) for x in re.findall(r"silence_start: (-?[\d.]+)", e) if float(x) < dur - 1]
r = 10 * len(trocas) / dur; curto = h > w
linhas = [("tamanho", f"{w}x{h}, {fps:.0f} qps, {dur:.1f} s", (w, h) in ((1080, 1920), (1920, 1080))), ("quadros parados", f"{parado:.0%} (meta: menos de 30%)", parado < .3), ("trocas de imagem a cada 10 s", f"{r:.1f} (meta: {'4' if curto else '2,5'} ou mais)", r >= (4 if curto else 2.5)),
          ("volume", f"{lufs} LUFS (meta: -14, folga de 1)", abs(lufs + 14) <= 1), ("pico", f"{pico} dB (meta: abaixo de -1)", pico <= -1), ("buracos de silêncio", f"{len(sil)} {sil}", not sil), ("quadro 0 não é vazio", f"contraste {q[0].std():.0f}", q[0].std() > 12)]
if len(sys.argv) > 2:
    T = json.load(open(sys.argv[2])); c = [round(x["f"] - x["i"], 1) for x in T["cenas"]]; linhas.append(("cena mais longa", f"{max(c)} s (meta: até {'4' if curto else '7'})", max(c) <= (4 if curto else 7)))
for n, t, ok in linhas: print("OK   " if ok else "FALHA", n + ":", t)
sys.exit(any(not x[2] for x in linhas))
