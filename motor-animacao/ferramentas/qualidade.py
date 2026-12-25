"""Confere o vídeo pronto: python3 ferramentas/qualidade.py video.mp4 videos/<nome> [altura final=1920]"""
import json, re, subprocess, sys
import numpy as np
arq, pasta = sys.argv[1:3]; alt = int(sys.argv[3]) if len(sys.argv) > 3 else 1920; T = json.load(open(f"{pasta}/tempos.json")); falhas = 0
def ver(ok, nome, det=""):
    global falhas; falhas += not ok; print(("ok    " if ok else "FALHA ") + nome + (f": {det}" if det else ""))
p = json.loads(subprocess.run(["ffprobe", "-v", "error", "-show_streams", "-show_format", "-of", "json", arq], capture_output=True, text=True).stdout); v = next(s for s in p["streams"] if s["codec_type"] == "video"); a = next(s for s in p["streams"] if s["codec_type"] == "audio")
ver((v["width"], v["height"]) == (alt * 9 // 16, alt) and v["r_frame_rate"] == "24/1", "tamanho e quadros", f'{v["width"]}x{v["height"]}, {v["r_frame_rate"]}')
ver(v["codec_name"] == "h264" and v["pix_fmt"] == "yuv420p" and a["codec_name"] == "aac", "formato", f'{v["codec_name"]} {v["pix_fmt"]}, {a["codec_name"]} {int(a["bit_rate"]) // 1000}k')
c = open(arq, "rb").read(200000); ver(0 < c.find(b"moov") < c.find(b"mdat") or (b"moov" in c and b"mdat" not in c), "abre rápido na internet (faststart)")
dur = float(p["format"]["duration"]); ver(abs(dur - T["total"]) < .1, "duração", f'{dur:.2f} s (voz {T["total"]:.2f} s)')
W, H = 270, 480; raw = subprocess.run(["ffmpeg", "-v", "error", "-i", arq, "-vf", f"scale={W}:{H}:flags=area", "-f", "rawvideo", "-pix_fmt", "rgb24", "-"], capture_output=True).stdout; q = np.frombuffer(raw, np.uint8).reshape(-1, H, W, 3); g = q.mean(3).astype(np.float32); n = len(q)
m = g.mean((1, 2)); ver(m.min() > 40, "sem quadro preto", f"brilho mínimo {m.min():.0f}")
# câmera: movimento fora da faixa da legenda, em todo quadro
fora = np.ones(H, bool); fora[int(.55 * H):int(.64 * H)] = False; d = np.abs(np.diff(g[:, fora], axis=0)).mean((1, 2)); par = np.where(d < .10)[0]
ver(len(par) == 0, "câmera sempre em movimento, sem quadro repetido", f"menor diferença {d.min():.2f}" + (f"; parados em {[round((i + 1) / 24, 2) for i in par[:8]]} s" if len(par) else ""))
cortes = json.load(open(f"{pasta}/planos.json"))[1:]   # escrito pelo filme
fc = {int(np.ceil(t * 24 - 1e-3)) for t in cortes}
real = {i + 1 for i in np.where(d > 28)[0]}; perto = sum(any(abs(f - r) <= 1 for r in real) for f in fc); ver(perto >= .9 * len(fc) - .5, "cortes no tempo da voz", f"{perto} de {len(fc)} cortes nítidos encontrados")
ini5 = sorted([0] + [t for t in cortes if t < 5.3] + [min(5, T['total'])]); ver(max(np.diff(ini5)) <= 1.8, "ritmo dos primeiros 5 s", f"maior plano {max(np.diff(ini5)):.2f} s")
# fervura: um quadro que foge da média dos vizinhos sem haver movimento entre eles
r = [np.median(np.abs(g[i] - (g[i - 1] + g[i + 1]) / 2)) / (np.median(np.abs(g[i + 1] - g[i - 1])) + .6) for i in range(1, n - 1) if not ({i, i + 1} & fc)]; ver(np.percentile(r, 95) < .9, "textura sem fervura", f"índice p95 {np.percentile(r, 95):.2f} (limite 0,90)")
# legenda: a mancha dourada tem de mudar quando a palavra começa
fx = q[:, int(.555 * H):int(.615 * H)].astype(int); ou = (fx[..., 0] > 215) & (fx[..., 1] > 150) & (fx[..., 1] < 215) & (fx[..., 2] < 95); mu = np.array([np.nan] + [np.logical_xor(ou[i], ou[i - 1]).sum() for i in range(1, n)]); er = []
quadros = [int(np.ceil(w["i"] * 24 - 1e-3)) for c in T["cenas"] for w in c["palavras"]]; inicio = [w["i"] for c in T["cenas"] for w in c["palavras"]]
for f, t in zip(quadros, inicio):   # ignora os quadros em que outra palavra começa, senão a vizinha é confundida com esta
    j = [k for k in range(max(1, f - 3), min(n, f + 4)) if k == f or k not in set(quadros)]
    if j: er.append(j[int(np.argmax(mu[j]))] / 24 - t)
er = np.abs(er); ver(np.percentile(er, 90) <= .08, "legenda presa à palavra", f"{(er <= .08).sum()} de {len(er)} dentro de 80 ms, medido nos pixels")
# tempos x som: nenhuma palavra pode cair num trecho em que a voz está calada
from scipy.io import wavfile
sr, z = wavfile.read(f"{pasta}/voz.wav"); z = np.abs((z if z.ndim == 1 else z.mean(1)).astype(float)); h = sr // 100; z = z[:len(z) // h * h].reshape(-1, h).max(1); som = z > z.max() * .03
if z.max() > 0:
    mudas = [w["p"] for c in T["cenas"] for w in c["palavras"] if som[int(w["i"] * 100):max(int(w["i"] * 100) + 8, int(w["f"] * 100))].mean() < .35]; ver(len(mudas) <= max(1, .02 * len(inicio)), "palavras em cima da voz", f"{len(inicio) - len(mudas)} de {len(inicio)}" + (f"; sem som: {mudas[:6]}" if mudas else ""))
else: print("aviso voz muda: tempos só estimados")
s = subprocess.run(["ffmpeg", "-hide_banner", "-i", arq, "-af", "ebur128=peak=true", "-f", "null", "-"], capture_output=True, text=True).stderr[-900:]; I = float(re.search(r"I:\s+(-?[\d.]+) LUFS", s)[1]); P = float(re.search(r"Peak:\s+(-?[\d.]+)", s)[1]); ver(abs(I + 14) <= 1 and P <= -1, "volume", f"{I} LUFS, pico {P} dBTP")
print(f"\n{falhas} falha(s)"); sys.exit(falhas > 0)
