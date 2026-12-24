#!/usr/bin/env bash
# Instala as skills de vídeo usadas pela serie-videos (Mac e Linux). Pode rodar de novo sem problema.
#   bash instalar.sh docuframe | papercut | vox | clay   instala só esse modelo
#   bash instalar.sh todas                               instala os quatro
#   bash instalar.sh status                              mostra o que já está pronto
# Cada skill fica presa a um commit revisado. Para atualizar, revise o código novo e troque o commit aqui.
set -euo pipefail

BASE="${SKILLS_VIDEO_HOME:-$HOME/.skills-video}"
SKILLS="$HOME/.claude/skills"
mkdir -p "$BASE" "$SKILLS"

DOCUFRAME_SHA=b984cd46c5d2c8f5e72e4395c2e106ddcab65952
PAPERCUT_SHA=ac20396e978657781d82e7fa094d2b6ad865810c
VOX_SHA=48f46a80bcdd98ac992bfcc08cf7a676310b1b23
CLAY_SHA=b37ed6537caece401787b4fe5404cdac20375c3d

precisa() { command -v "$1" >/dev/null 2>&1 || { echo "FALTA: $1. $2"; exit 1; }; }

baixar() { # nome dono/repo commit
  local dir="$BASE/$1"
  if [ "$(git -C "$dir" rev-parse HEAD 2>/dev/null)" != "$3" ]; then
    mkdir -p "$dir"
    [ -d "$dir/.git" ] || git -C "$dir" init -q
    git -C "$dir" fetch -q --depth 1 "https://github.com/$2" "$3"
    git -C "$dir" checkout -q -f FETCH_HEAD
  fi
}

ligar() { # nome-da-skill pasta
  local alvo="$SKILLS/$1"
  if [ -e "$alvo" ] && [ ! -L "$alvo" ]; then
    echo "AVISO: $alvo já existe e não foi criado por este instalador; deixei como está."
  else
    ln -sfn "$2" "$alvo"
  fi
}

uv_pronto() {
  export PATH="$HOME/.local/bin:$PATH"
  precisa uv "Mac: brew install uv. Linux: python3 -m pip install uv"
}

ambiente() { # variáveis que as skills precisam; use com: source ~/.skills-video/ambiente.sh
  local chrome=""
  for c in "${CHROME_BIN:-}" /opt/pw-browsers/chromium_headless_shell /opt/pw-browsers/chromium; do
    if [ "$(uname)" = Linux ] && [ -n "$c" ] && [ -x "$c" ]; then chrome="$c"; break; fi
  done
  {
    echo 'export HF_HUB_DISABLE_XET=1'
    echo "export HYPERFRAMES_PYTHON=\"$BASE/clay-voz/bin/python\""
    [ -z "$chrome" ] || echo "export VIDEO_CHROME=\"$chrome\""
    [ ! -f "$BASE/blender.txt" ] || echo "export CLAY_BLENDER=\"$(cat "$BASE/blender.txt")\""
  } > "$BASE/ambiente.sh"
}

pronto() { ambiente; touch "$BASE/.$1.ok"; echo "PRONTO: $1"; }

docuframe() {
  uv_pronto
  baixar docuframe moiensaboohi/docuframe $DOCUFRAME_SHA
  [ -d "$BASE/docuframe/.venv" ] || uv venv -q --python 3.12 "$BASE/docuframe/.venv"
  uv pip install -q --python "$BASE/docuframe/.venv/bin/python" \
    "skia-python>=87.6" numpy pillow fonttools kokoro-onnx soundfile faster-whisper "av<16" scipy
  # sem esta proteção, cada processo de render reinicia o programa e o vídeo nunca termina
  python3 - "$BASE/docuframe/skills/docuframe/scripts/docuframe.py" <<'PY'
import sys
p = sys.argv[1]; t = open(p, encoding="utf-8").read()
if '__name__ == "__main__"' not in t:
    if not t.rstrip().endswith("\nsys.exit(main())"):
        sys.exit("docuframe mudou: confira o final de " + p)
    open(p, "w", encoding="utf-8").write(t.rstrip()[:-len("sys.exit(main())")] + 'if __name__ == "__main__":\n    sys.exit(main())\n')
PY
  ligar docuframe "$BASE/docuframe/skills/docuframe"
  if [ "$(uname)" = Linux ] && ! ldconfig -p | grep -q libEGL.so.1; then
    if [ "$(id -u)" = 0 ]; then apt-get update -qq && apt-get install -y -qq libegl1 libgl1 >/dev/null
    else echo "FALTA: rode sudo apt-get install -y libegl1 libgl1"; exit 1; fi
  fi
  "$BASE/docuframe/.venv/bin/python" "$SKILLS/docuframe/scripts/docuframe.py" doctor
  pronto docuframe
}

papercut() {
  uv_pronto
  baixar papercut basharmokdad/papercut $PAPERCUT_SHA
  local d="$BASE/papercut" dados="$BASE/papercut/engine/data" voz="$HOME/.papercut/kokoro"
  [ -d "$d/.venv" ] || uv venv -q --python 3.12 "$d/.venv"
  uv pip install -q --python "$d/.venv/bin/python" -r "$d/requirements.txt"
  mkdir -p "$voz" "$dados"
  local f
  for f in kokoro-v1.0.onnx voices-v1.0.bin; do
    [ -f "$voz/$f" ] || { curl -fsSL -o "$voz/$f.parte" \
      "https://github.com/thewh1teagle/kokoro-onnx/releases/download/model-files-v1.0/$f"; mv "$voz/$f.parte" "$voz/$f"; }
  done
  # os mesmos arquivos que o setup.sh do autor baixa do jsdelivr, direto do npm
  npm_arquivo "$dados" gsap@3.14.2 dist/gsap.min.js
  npm_arquivo "$dados" d3-array@3.2.4 dist/d3-array.min.js
  npm_arquivo "$dados" d3-geo@3.1.1 dist/d3-geo.min.js
  npm_arquivo "$dados" topojson-client@3.1.0 dist/topojson-client.min.js
  npm_arquivo "$dados" world-atlas@2.0.2 countries-110m.json
  npx --yes hyperframes telemetry disable >/dev/null
  ligar papercut "$d"
  pronto papercut
}

npm_arquivo() { # destino pacote@versao caminho
  local nome tmp; nome="$(basename "$3")"
  [ -s "$1/$nome" ] && return 0
  tmp="$(mktemp -d)"
  (cd "$tmp" && npm pack --silent "$2" >/dev/null && tar xzf ./*.tgz)
  cp "$tmp/package/$3" "$1/$nome"
  rm -rf "$tmp"
}

vox() {
  uv_pronto
  baixar vox-style-suite mrgoraya/vox-style-suite $VOX_SHA
  ligar vox-style-suite "$BASE/vox-style-suite/skills/vox-style-suite"
  # permite usar um Chrome já instalado (VIDEO_CHROME) em vez de baixar o do Remotion
  python3 - "$BASE/vox-style-suite/skills/vox-style-suite" <<'PY'
import sys
trocas = {
    "/scripts/stills.mjs": ('openBrowser("chrome")',
                            'openBrowser("chrome", {browserExecutable: process.env.VIDEO_CHROME || null})'),
    "/templates/project/remotion.config.ts": ('Config.setVideoImageFormat("jpeg");',
                            'Config.setVideoImageFormat("jpeg");\nif (process.env.VIDEO_CHROME) Config.setBrowserExecutable(process.env.VIDEO_CHROME);'),
}
for arq, (velho, novo) in trocas.items():
    p = sys.argv[1] + arq
    t = open(p, encoding="utf-8").read()
    if "VIDEO_CHROME" in t:
        continue
    if velho not in t:
        sys.exit("vox-style-suite mudou: confira " + p)
    open(p, "w", encoding="utf-8").write(t.replace(velho, novo))
PY
  bash "$BASE/vox-style-suite/skills/vox-style-suite/scripts/setup_voice.sh"
  pronto vox
}

clay() {
  uv_pronto
  baixar clay-doc joshpocock/clay-doc $CLAY_SHA
  # o contador de palavras do autor só conhece letras sem acento: em português "não" contaria como duas
  python3 - "$BASE/clay-doc/scripts/_common.py" <<'PY'
import sys
p = sys.argv[1]; t = open(p, encoding="utf-8").read()
velho = '''re.findall(r"[A-Za-z0-9']+", text or "")'''
novo = '''re.findall(r"[\\w']+", text or "")'''
if velho in t:
    open(p, "w", encoding="utf-8").write(t.replace(velho, novo))
elif novo not in t:
    sys.exit("clay-doc mudou: confira a função words() em " + p)
PY
  python3 -c 'import PIL' 2>/dev/null || python3 -m pip install -q pillow
  [ -d "$BASE/clay-voz" ] || uv venv -q --python 3.12 "$BASE/clay-voz"
  uv pip install -q --python "$BASE/clay-voz/bin/python" kokoro-onnx soundfile
  npx --yes hyperframes@0.8.222 telemetry disable >/dev/null
  ligar clay-doc "$BASE/clay-doc"
  local b=""
  if command -v blender >/dev/null 2>&1; then b="$(command -v blender)"
  elif [ -x /Applications/Blender.app/Contents/MacOS/Blender ]; then b=/Applications/Blender.app/Contents/MacOS/Blender
  elif [ "$(uname)" = Darwin ]; then echo "FALTA: Blender. Rode: brew install --cask blender"; exit 1
  else b="$(blender_pypi)"; fi
  export CLAY_BLENDER="$b"
  echo "$b" > "$BASE/blender.txt"
  ambiente
  python3 "$BASE/clay-doc/scripts/doctor.py"
  pronto clay
}

blender_pypi() { # no Linux sem Blender: o pacote bpy, publicado pela Blender Foundation no PyPI
  local d="$BASE/blender-pypi"
  [ -d "$d/.venv" ] || uv venv -q --python 3.13 "$d/.venv"
  uv pip install -q --python "$d/.venv/bin/python" "bpy==5.3.1" numpy pillow >&2
  cat > "$d/blender" <<SH
#!/usr/bin/env bash
exec "$d/.venv/bin/python" "$d/blender.py" "\$@"
SH
  cat > "$d/blender.py" <<'PY'
"""Faz o pacote bpy atender aos poucos argumentos do Blender que a clay-doc usa."""
import runpy, sys
import bpy
args = sys.argv[1:]
proprios = args[:args.index("--")] if "--" in args else args
sys.argv = ["blender"] + args
if "--version" in proprios:
    print("Blender " + bpy.app.version_string)
    sys.exit()
bpy.ops.wm.read_factory_settings()
i = 0
while i < len(proprios):
    a = proprios[i]
    if a in ("-P", "--python"):
        i += 1
        runpy.run_path(proprios[i], run_name="__main__")
    elif a == "--python-expr":
        i += 1
        exec(proprios[i], {"__name__": "__main__"})
    elif a not in ("-b", "--background", "--factory-startup"):
        sys.exit("argumento do Blender sem suporte aqui: " + a)
    i += 1
PY
  chmod +x "$d/blender"
  echo "$d/blender"
}

status() {
  local m
  for m in docuframe papercut vox clay; do
    if [ -f "$BASE/.$m.ok" ]; then echo "$m: pronto"; else echo "$m: não instalado"; fi
  done
}

precisa git "Mac: xcode-select --install"
case "${1:-}" in
  status) status; exit 0 ;;
esac
precisa ffmpeg "Mac: brew install ffmpeg. Linux: sudo apt install ffmpeg"
precisa node "Instale o Node 22: https://nodejs.org"
case "${1:-}" in
  docuframe|papercut|vox|clay) "$1" ;;
  todas) docuframe; papercut; vox; clay ;;
  *) sed -n '2,6p' "$0"; exit 1 ;;
esac
