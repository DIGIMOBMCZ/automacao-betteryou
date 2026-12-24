#!/usr/bin/env python3
"""Monta um filme do clay-doc em 1080x1920: quadros + cartela + legenda + voz + trilha + efeitos.

  python3 montar_vertical.py PASTA [--quadros plates] [--saida film.mp4] [--local "Cidade"] [--trilha x.wav] [--efeitos x.wav]

--local desenha um alfinete com o nome do lugar no alto. A trilha some na fala marcada "twist".
Legenda: usa audio/<id>.words.json ([{"w","s","e"}]) quando existe; senão divide o tempo pelo tamanho das palavras.
"""
import argparse
import json
import subprocess
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageEnhance, ImageFilter, ImageFont

ap = argparse.ArgumentParser()
ap.add_argument("pasta")
ap.add_argument("--quadros", default="plates")
ap.add_argument("--saida", default="film.mp4")
ap.add_argument("--local", default="")
ap.add_argument("--trilha", default="")
ap.add_argument("--efeitos", default="")
ap.add_argument("--marca", default="", help="texto de rascunho no rodapé")
a = ap.parse_args()
W, H, FPS = 1080, 1920, 24
job = Path(a.pasta).resolve()
plan = json.loads((job / "plan.json").read_text())
texto = {l["id"]: l.get("text", "") for l in json.loads((job / "script.json").read_text())["lines"]}
FONTES = Path.home() / ".skills-video/clay-doc/kit/fonts"


def fonte(n, t):
    return ImageFont.truetype(str(FONTES / n), t)


F_LEG, F_PIN, F_TIT = fonte("Poppins-Bold.ttf", 66), fonte("Poppins-Bold.ttf", 38), "Anton-Regular.ttf"


def quadro(cena, i):
    for j in range(i, -1, -1):
        p = job / a.quadros / f"{cena}_{j:04d}.jpg"
        if p.exists():
            return p
    sys.exit(f"Sem quadros de {cena}. Renderize antes.")


def blocos():
    """[(início, fim, texto)] em segundos do filme, até 4 palavras ou 24 letras por bloco, quebrando na pontuação."""
    out = []
    for l in plan["lines"]:
        if l.get("card"):
            continue
        ws = texto[l["id"]].split()
        pj = job / "audio" / f"{l['id']}.words.json"
        if pj.exists() and len(json.loads(pj.read_text())) == len(ws):
            t = [(x["s"], x["e"]) for x in json.loads(pj.read_text())]
        else:
            peso = [len(w) + 2 + (5 if w[-1] in ".?!:" else 2 if w[-1] == "," else 0) for w in ws]
            t, c = [], 0
            for p in peso:
                t.append((l["dur"] * c / sum(peso), l["dur"] * (c + p) / sum(peso)))
                c += p
        g, k0 = [], 0
        for k, w in enumerate(ws):
            g.append(w)
            prox = len(" ".join(g + ws[k + 1:k + 2])) > 24
            if w[-1] in ".?!:," or len(g) == 4 or prox or k == len(ws) - 1:
                out.append([l["start"] + t[k0][0], l["start"] + t[k][1], " ".join(g)])
                g, k0 = [], k + 1
    for x, y in zip(out, out[1:]):           # sem piscar entre blocos próximos
        if y[0] - x[1] < 0.35:
            x[1] = y[0]
    return out


def camada_fixa():
    im = Image.new("RGBA", (W, H), 0)
    d = ImageDraw.Draw(im)
    if a.local:
        w = d.textlength(a.local, font=F_PIN)
        x, y = 60, 190
        d.rounded_rectangle((x, y, x + w + 92, y + 68), 34, fill=(12, 14, 24, 170))
        d.ellipse((x + 22, y + 13, x + 50, y + 41), fill=(232, 66, 52, 255))
        d.polygon([(x + 24, y + 34), (x + 48, y + 34), (x + 36, y + 56)], fill=(232, 66, 52, 255))
        d.ellipse((x + 31, y + 22, x + 41, y + 32), fill=(255, 255, 255, 255))
        d.text((x + 64, y + 34), a.local, font=F_PIN, fill=(255, 255, 255, 255), anchor="lm")
    if a.marca:
        d.text((W / 2, 1840), a.marca, font=F_PIN, fill=(255, 255, 255, 190), anchor="mm", stroke_width=3, stroke_fill=(0, 0, 0, 160))
    return im


def legenda(t):
    im = Image.new("RGBA", (W, H), 0)
    s = Image.new("RGBA", (W, H), 0)
    ImageDraw.Draw(s).text((W / 2, 1484), t, font=F_LEG, fill=(0, 0, 0, 210), anchor="mm", stroke_width=12, stroke_fill=(0, 0, 0, 210))
    im = Image.alpha_composite(im, s.filter(ImageFilter.GaussianBlur(9)))
    ImageDraw.Draw(im).text((W / 2, 1480), t, font=F_LEG, fill=(255, 250, 238, 255), anchor="mm", stroke_width=5, stroke_fill=(20, 14, 10, 255))
    return im


def cartela(titulo, base, n):
    ps, linhas = titulo.upper().split(), []
    meio = -(-len(ps) // 2)
    linhas = [" ".join(ps[:meio]), " ".join(ps[meio:])]
    fs = []
    for l in linhas:
        t = 330
        while fonte(F_TIT, t).getlength(l) > 900:
            t -= 6
        fs.append(fonte(F_TIT, t))
    fundo = ImageEnhance.Brightness(base.filter(ImageFilter.GaussianBlur(14))).enhance(0.32)
    for i in range(n):
        k = 1 - (1 - min(1, i / 12)) ** 3
        z = 1 + 0.05 * i / n
        bg = fundo.resize((int(W * z), int(H * z))).crop(((int(W * z) - W) // 2, (int(H * z) - H) // 2, (int(W * z) - W) // 2 + W, (int(H * z) - H) // 2 + H))
        m = Image.new("L", (W, H), 0)
        d = ImageDraw.Draw(m)
        y = 880 + (1 - k) * 40
        d.text((W / 2, y - 14), linhas[0], font=fs[0], fill=int(255 * k), anchor="mb")
        d.text((W / 2, y + 14), linhas[1], font=fs[1], fill=int(255 * k), anchor="mt")
        bg.paste(Image.new("RGB", (W, H), (255, 224, 160)), (0, 0), m)
        yield bg


vig = Image.new("L", (W, H), 0)
ImageDraw.Draw(vig).ellipse((-260, -260, W + 260, H + 260), fill=255)
vig = vig.filter(ImageFilter.GaussianBlur(200))
preto = Image.new("RGB", (W, H), 0)
fixa, legs = camada_fixa(), [(x, y, legenda(t)) for x, y, t in blocos()]
total = sum(s["n"] for s in plan["shots"])
seg = total / FPS
tmp = job / "_imagem.mp4"
ff = subprocess.Popen(["ffmpeg", "-y", "-v", "error", "-f", "rawvideo", "-pix_fmt", "rgb24", "-s", f"{W}x{H}", "-r", str(FPS), "-i", "-",
                       "-vf", "noise=alls=4:allf=t,format=yuv420p", "-c:v", "libx264", "-crf", "19", "-preset", "fast", "-maxrate", "14M", "-bufsize", "28M",
                       "-color_primaries", "bt709", "-color_trc", "bt709", "-colorspace", "bt709", str(tmp)], stdin=subprocess.PIPE)
g, cache, ultimo = 0, None, None


def abre(p):
    im = Image.open(p).convert("RGB").resize((W, H), Image.LANCZOS).filter(ImageFilter.UnsharpMask(2, 60, 2))
    return Image.composite(im, Image.blend(im, preto, 0.4), vig)


for s in plan["shots"]:
    if s["shot"] == "CARD":
        for im in cartela(plan["title"], abre(quadro(plan["title_plate"], 9999)), s["n"]):
            im.paste(fixa, (0, 0), fixa)
            ff.stdin.write(im.tobytes())
            g += 1
        cache = None
        continue
    for i in range(s["n"]):
        t = g / FPS
        q = next((k for k, (x, y, _) in enumerate(legs) if x <= t < y), -1)
        chave = (quadro(s["shot"], i), q)
        if chave != cache:
            im = abre(chave[0])
            im.paste(fixa, (0, 0), fixa)
            if q >= 0:
                im.paste(legs[q][2], (0, 0), legs[q][2])
            cache, ultimo = chave, im.tobytes()
        ff.stdin.write(ultimo)
        g += 1
ff.stdin.close()
if ff.wait():
    sys.exit("ffmpeg falhou na imagem")

ins, fl, voz = [], [], []
for l in plan["lines"]:
    if not l.get("card"):
        ins += ["-i", str(job / "audio" / f"{l['id']}.wav")]
        k = len(voz)
        fl.append(f"[{k}:a]aresample=48000,aformat=channel_layouts=mono,adelay={int(l['start'] * 1000)}:all=1[v{k}]")
        voz.append(f"[v{k}]")
fl.append("".join(voz) + f"amix={len(voz)}:normalize=0,apad=whole_dur={seg:.3f},asplit[voz][ch]")
mix, n = ["[voz]"], len(voz)
if a.trilha:
    ins += ["-i", a.trilha]
    tw = "+".join(f"between(t,{l['start'] - 0.5:.2f},{l['start'] + l['dur'] + 0.3:.2f})" for l in plan["lines"] if l.get("twist")) or "0"
    fl.append(f"[{n}:a]aresample=48000,volume='if({tw},0,1)':eval=frame,afade=t=out:st={seg - 2.5:.2f}:d=2.5[m0];"
              "[m0][ch]sidechaincompress=threshold=0.03:ratio=4:attack=30:release=500[m]")
    mix.append("[m]")
    n += 1
else:
    fl.append("[ch]anullsink")
if a.efeitos:
    ins += ["-i", a.efeitos]
    fl.append(f"[{n}:a]aresample=48000[e]")
    mix.append("[e]")
fl.append("".join(mix) + f"amix={len(mix)}:normalize=0,loudnorm=I=-14:TP=-1.5:LRA=11,aresample=48000[a]")
subprocess.run(["ffmpeg", "-y", "-v", "error"] + ins + ["-i", str(tmp), "-filter_complex", ";".join(fl), "-map", f"{n + bool(a.efeitos)}:v", "-map", "[a]",
                "-c:v", "copy", "-c:a", "aac", "-b:a", "192k", "-t", f"{seg:.3f}", "-movflags", "+faststart", str(job / a.saida)], check=True)
tmp.unlink()
print(f"{job / a.saida} ({seg:.1f} s)")
