"""Folhas de contato, 12 quadros por imagem, com plano e tempo.
Uso: python3 ferramentas/folha.py pastaPlanos saida/ [quadros por plano, padrão 3]
A pasta pode ter plano_NN.mkv (filme) ou pNN_i.png (conferência rápida)."""
import glob, os, subprocess, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont
d, out = sys.argv[1:3]; q = int(sys.argv[3]) if len(sys.argv) > 3 else 3; L, A = 405, 720; fr = []; k = 0; os.makedirs(out, exist_ok=True)
for f in sorted(glob.glob(d + "/plano_*.mkv")):
    r = subprocess.run(["ffmpeg", "-v", "error", "-i", f, "-vf", f"scale={L}:{A}", "-f", "rawvideo", "-pix_fmt", "rgb24", "-"], capture_output=True).stdout; v = np.frombuffer(r, np.uint8).reshape(-1, A, L, 3)
    for i in np.linspace(0, len(v) - 1, q + 2).astype(int)[1:-1] if q < len(v) else range(len(v)): fr.append((f"plano {f[-6:-4]}  {(k + i) / 24:.2f} s", Image.fromarray(v[i])))
    k += len(v)
if not fr: fr = [(os.path.basename(f)[:-4], Image.open(f).convert("RGB").resize((L, A), Image.LANCZOS)) for f in sorted(glob.glob(d + "/p[0-9]*_*.png"))]
fonte = ImageFont.truetype(os.path.join(os.path.dirname(os.path.abspath(__file__)), "../fontes/Baloo2-ExtraBold.ttf"), 20)
for p in range(0, len(fr), 12):
    g = fr[p:p + 12]; c = min(6, len(g)); s = Image.new("RGB", (c * (L + 6), -(-len(g) // c) * (A + 34)), "white"); dr = ImageDraw.Draw(s)
    for i, (t, im) in enumerate(g): x, y = (i % c) * (L + 6), (i // c) * (A + 34); s.paste(im, (x, y + 28)); dr.text((x + 4, y - 2), t, fill="black", font=fonte)
    s.save(f"{out}/folha_{p // 12 + 1:02d}.png"); print(f"{out}/folha_{p // 12 + 1:02d}.png")
