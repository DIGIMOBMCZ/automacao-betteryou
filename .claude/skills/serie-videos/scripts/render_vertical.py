#!/usr/bin/env python3
"""Renderiza em 9:16 os quadros de um filme do clay-doc (o render.py original só faz 16:9).

  python3 render_vertical.py PASTA --saida plates [--tam 720x1280] [--spp 6] [--passo 1] [--paralelo 1] [--so s01,s02]

Lê plan.json (scripts/plan.py do clay-doc). --passo 1 = 24 quadros por segundo, movimento fluido (3 = cara de stop-motion, 3x mais rápido).
Quadro que já existe é pulado: se cair no meio, é só rodar de novo.
"""
import argparse
import json
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ap = argparse.ArgumentParser()
ap.add_argument("pasta")
ap.add_argument("--saida", default="plates")
ap.add_argument("--tam", default="720x1280")
ap.add_argument("--spp", type=int, default=6)
ap.add_argument("--passo", type=int, default=1)
ap.add_argument("--paralelo", type=int, default=1)
ap.add_argument("--so", default="")
a = ap.parse_args()
job = Path(a.pasta).resolve()
kit = Path.home() / ".skills-video/clay-doc/kit/runner.py"
blender = os.environ.get("CLAY_BLENDER") or str(Path.home() / ".skills-video/blender-pypi/blender")
out = job / a.saida
out.mkdir(parents=True, exist_ok=True)
plano = [s for s in json.loads((job / "plan.json").read_text())["shots"] if s["shot"] != "CARD"]
nomes = [s["shot"] for s in plano]
if len(nomes) != len(set(nomes)):
    sys.exit("Uma cena aparece em duas falas: dê um nome para cada uso em scene.py.")
if a.so:
    plano = [s for s in plano if s["shot"] in a.so.split(",")]


def cena(s):
    t = time.time()
    fr = [i for i in range(0, s["n"], a.passo) if not (out / f"{s['shot']}_{i:04d}.jpg").exists()]
    if fr:
        with open(out / f"{s['shot']}.log", "w") as log:
            subprocess.run([blender, "-b", "--factory-startup", "-P", str(kit), "--", str(job / "scene.py"), s["shot"], str(s["n"]),
                            str(out), str(a.spp), a.tam, ",".join(map(str, fr)), "-"], stdout=log, stderr=subprocess.STDOUT)
    falta = [i for i in range(0, s["n"], a.passo) if not (out / f"{s['shot']}_{i:04d}.jpg").exists()]
    print(f"{s['shot']}: {len(fr)} quadros em {time.time() - t:.0f}s" + (f" FALTAM {len(falta)}, veja {s['shot']}.log" if falta else ""), flush=True)
    return len(falta)


with ThreadPoolExecutor(a.paralelo) as ex:
    faltas = sum(ex.map(cena, plano))
print("PRONTO" if not faltas else f"INCOMPLETO: {faltas}", flush=True)
sys.exit(1 if faltas else 0)
