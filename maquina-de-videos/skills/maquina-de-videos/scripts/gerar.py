#!/usr/bin/env python3
"""Instala o MoneyPrinterTurbo e gera vídeos a partir de um pedido em JSON.

Uso:
  python gerar.py --instalar
  python gerar.py --checar
  python gerar.py --chave-pexels            (pede a chave sem mostrar na tela)
  python gerar.py pedido.json --saida PASTA

Só usa a biblioteca padrão. Precisa do `uv` instalado.
"""
import argparse
import getpass
import io
import json
import os
import re
import shutil
import subprocess
import sys
import urllib.request
import unicodedata
import uuid
import zipfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

# Versão testada. Troque só depois de testar outra.
COMMIT = "2952bc1e2fd38cc237ac855c7c6bf246d5f07598"
ZIP_URL = f"https://codeload.github.com/harry0703/MoneyPrinterTurbo/zip/{COMMIT}"
MOTOR = Path(os.environ.get("MPT_DIR") or Path.home() / "MoneyPrinterTurbo")

# Nome no pedido -> (opção do cli.py, valor padrão)
OPCOES = {
    "voz": ("--voice-name", "pt-BR-AntonioNeural-Male"),
    "velocidade_voz": ("--voice-rate", 1.1),
    "formato": ("--video-aspect", "9:16"),
    "fonte_imagens": ("--video-source", "pexels"),
    "duracao_corte": ("--video-clip-duration", 3),
    "transicao": ("--video-transition-mode", "none"),
    "musica": ("--bgm-type", "random"),
    "volume_musica": ("--bgm-volume", 0.12),
    "legenda_modo": ("--subtitle-display-mode", "sentence"),
    "legenda_posicao": ("--subtitle-position", "custom"),
    "legenda_altura": ("--custom-position", 68),
    "legenda_fonte": ("--font-name", "BeVietnamPro-Bold.ttf"),
    "legenda_tamanho": ("--font-size", 60),
    "legenda_contorno": ("--stroke-width", 5),
    "legenda_cor": ("--text-fore-color", "#FFFFFF"),
}
EXTRAS = {"titulo", "roteiro", "termos_busca", "materiais", "audio", "local"}
GRATIS = {"pexels", "pixabay", "coverr", "local"}


def erro(msg):
    sys.exit(f"ERRO: {msg}")


def uv():
    return shutil.which("uv") or erro("o `uv` não está instalado. Veja o LEIA-ME.")


def instalar():
    if not (MOTOR / "cli.py").is_file():
        if MOTOR.exists() and any(MOTOR.iterdir()):
            erro(f"{MOTOR} já existe e não é o MoneyPrinterTurbo. Use MPT_DIR para outra pasta.")
        print(f"Baixando o MoneyPrinterTurbo para {MOTOR} ...", flush=True)
        with urllib.request.urlopen(ZIP_URL, timeout=300) as r:
            pacote = zipfile.ZipFile(io.BytesIO(r.read()))
        tmp = MOTOR.with_name(MOTOR.name + "-baixando")
        shutil.rmtree(tmp, ignore_errors=True)
        pacote.extractall(tmp)
        if MOTOR.exists():
            MOTOR.rmdir()
        next(tmp.iterdir()).rename(MOTOR)
        tmp.rmdir()
    if not config().is_file():
        # Só este computador acessa o servidor, caso alguém o ligue um dia.
        texto = (MOTOR / "config.example.toml").read_text(encoding="utf-8")
        texto = texto.replace('listen_host = "0.0.0.0"', 'listen_host = "127.0.0.1"')
        config().write_text(texto, encoding="utf-8")
    print("Preparando as dependências ...", flush=True)
    subprocess.run([uv(), "sync", "--frozen", "--python", "3.11"], cwd=MOTOR, check=True)


def config():
    return MOTOR / "config.toml"


def tem_chave(fonte):
    if fonte == "local":
        return True
    m = re.search(rf"^{fonte}_api_keys\s*=\s*\[(.*?)\]", config().read_text(encoding="utf-8"), re.M | re.S)
    return bool(m and re.search(r'"[^"]+"', m[1]))


def gravar_chave(fonte, chave):
    if not re.fullmatch(r"[\w-]{10,200}", chave):
        erro("a chave não parece válida.")
    texto = config().read_text(encoding="utf-8")
    novo, n = re.subn(
        rf"^{fonte}_api_keys\s*=\s*\[.*?\]",
        lambda _: f'{fonte}_api_keys = ["{chave}"]',
        texto, count=1, flags=re.M | re.S,
    )
    if not n:
        erro(f"campo {fonte}_api_keys não encontrado em {config()}")
    config().write_text(novo, encoding="utf-8")
    print("Chave gravada.")


def ajustar_legenda(provedor):
    """Narração pronta precisa do Whisper; voz gerada usa o tempo do próprio TTS."""
    texto = config().read_text(encoding="utf-8")
    novo = re.sub(r'^subtitle_provider\s*=.*$', f'subtitle_provider = "{provedor}"', texto, count=1, flags=re.M)
    if novo != texto:
        config().write_text(novo, encoding="utf-8")


def ler_pedido(caminho):
    p = json.loads(caminho.read_text(encoding="utf-8-sig"))
    if sobra := set(p) - set(OPCOES) - EXTRAS:
        erro(f"campos desconhecidos no pedido: {', '.join(sorted(sobra))}")
    for campo in ("titulo", "roteiro"):
        if not str(p.get(campo, "")).strip():
            erro(f"falta o campo '{campo}' no pedido.")
    fonte = p.get("fonte_imagens", "pexels")
    if fonte not in GRATIS:
        erro(f"'{fonte}' não é uma fonte gratuita. Use: {', '.join(sorted(GRATIS))}")
    if fonte == "local" and not p.get("materiais"):
        erro("com fonte_imagens 'local', informe 'materiais'.")
    if fonte != "local" and not p.get("termos_busca"):
        erro("informe 'termos_busca' em inglês, na ordem do roteiro.")
    if not tem_chave(fonte):
        erro(f"falta a chave de {fonte}. Sem chave, use fonte_imagens 'local' e links em 'materiais'.")
    return p


def baixar(url, pasta):
    """Baixa um clipe do Pexels (link vindo de um conector, sem precisar de chave)."""
    if not re.fullmatch(r"https://videos\.pexels\.com/[\w./-]+\.mp4", url):
        erro(f"só aceito links .mp4 de videos.pexels.com: {url}")
    destino = pasta / url.rsplit("/", 1)[1]
    if not destino.is_file():
        pedido = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
        parcial = destino.with_suffix(".parcial")
        with urllib.request.urlopen(pedido, timeout=120) as r, parcial.open("wb") as f:
            shutil.copyfileobj(r, f)
        parcial.rename(destino)
    return destino


def gerar(caminho, saida):
    p = ler_pedido(caminho)
    base = caminho.resolve().parent
    tarefa = str(uuid.uuid4())
    cmd = [
        uv(), "run", "--frozen", "python", "cli.py", "--task-id", tarefa,
        f"--video-subject={p['titulo']}", f"--video-script={p['roteiro']}",
        "--video-language", "pt-BR", "--stop-at", "video",
        "--video-concat-mode", "sequential",
        "--n-threads", str(min(os.cpu_count() or 2, 8)),
    ]
    for campo, (opcao, padrao) in OPCOES.items():
        cmd.append(f"{opcao}={p.get(campo, padrao)}")
    if p.get("materiais"):
        clipes = MOTOR / "storage" / "clipes-pexels"
        clipes.mkdir(parents=True, exist_ok=True)
        with ThreadPoolExecutor(4) as fila:
            arquivos = list(fila.map(
                lambda m: baixar(m, clipes) if m.startswith("http") else (base / m).resolve(),
                p["materiais"],
            ))
        for a in arquivos:
            if not a.is_file():
                erro(f"arquivo não encontrado: {a}")
            if "," in str(a):
                erro(f"tire a vírgula do nome: {a}")
        cmd.append("--video-materials=" + ",".join(map(str, arquivos)))
    else:
        cmd += [f"--video-terms={','.join(p['termos_busca'])}", "--match-materials-to-script"]
    if p.get("audio"):
        audio = (base / p["audio"]).resolve()
        if not audio.is_file():
            erro(f"arquivo não encontrado: {audio}")
        cmd.append(f"--custom-audio-file={audio}")
    ajustar_legenda("whisper" if p.get("audio") else "edge")

    saida.mkdir(parents=True, exist_ok=True)
    sem_acento = unicodedata.normalize("NFKD", p["titulo"]).encode("ascii", "ignore").decode()
    nome = re.sub(r"[^\w-]+", "-", sem_acento.lower()).strip("-")[:60] or "video"
    registro = saida / f"{nome}-{tarefa[:8]}.log"
    print(f"Gerando '{p['titulo']}' (alguns minutos). Registro: {registro}", flush=True)
    # A narração usa WebSocket, que só respeita o proxy da variável WSS_PROXY.
    amb = dict(os.environ)
    if proxy := amb.get("HTTPS_PROXY") or amb.get("https_proxy"):
        amb.setdefault("WSS_PROXY", proxy)
    with registro.open("w", encoding="utf-8") as log:
        r = subprocess.run(cmd, cwd=MOTOR, env=amb, stdout=log, stderr=subprocess.STDOUT)
    bruto = MOTOR / "storage" / "tasks" / tarefa / "final-1.mp4"
    if r.returncode or not bruto.is_file():
        fim = registro.read_text(encoding="utf-8", errors="replace").splitlines()[-25:]
        print("\n".join(fim), file=sys.stderr)
        erro(f"a geração falhou. Registro completo: {registro}")

    final = saida / f"{nome}-{tarefa[:8]}.mp4"
    if p.get("local"):
        pin = Path(__file__).resolve().with_name("pin.py")
        subprocess.run(
            [uv(), "run", "--frozen", "python", str(pin), str(bruto), str(final.resolve()), p["local"]],
            cwd=MOTOR, check=True,
        )
    else:
        shutil.copy2(bruto, final)
    print(f"VIDEO={final.resolve()}")


def main():
    for fluxo in (sys.stdout, sys.stderr):
        fluxo.reconfigure(encoding="utf-8")
    a = argparse.ArgumentParser(description="Gera vídeos com o MoneyPrinterTurbo.")
    a.add_argument("pedido", nargs="?", type=Path)
    a.add_argument("--saida", type=Path, default=Path("videos-prontos"))
    a.add_argument("--instalar", action="store_true")
    a.add_argument("--checar", action="store_true")
    a.add_argument("--chave-pexels", action="store_true")
    a.add_argument("--chave-pixabay", action="store_true")
    o = a.parse_args()
    if o.checar and not config().is_file():
        print("Motor: não instalado")
        return
    if not o.checar and (o.instalar or not config().is_file() or not (MOTOR / ".venv").is_dir()):
        instalar()
    for fonte in ("pexels", "pixabay"):
        if getattr(o, f"chave_{fonte}"):
            gravar_chave(fonte, getpass.getpass(f"Cole a chave do {fonte} e aperte Enter: ").strip())
    # Na nuvem, a chave pode vir de uma variável do ambiente.
    for fonte in ("pexels", "pixabay"):
        chave = os.environ.get(f"{fonte.upper()}_API_KEY", "").strip()
        if chave and not tem_chave(fonte):
            gravar_chave(fonte, chave)
    if o.checar or o.instalar:
        print(f"Motor: {MOTOR}")
        for fonte in ("pexels", "pixabay"):
            print(f"Chave {fonte}: {'ok' if tem_chave(fonte) else 'falta'}")
    if o.pedido:
        gerar(o.pedido, o.saida)


if __name__ == "__main__":
    main()
