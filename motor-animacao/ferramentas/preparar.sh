#!/bin/sh
# Instala o que falta e baixa os modelos de voz para modelos/. Pode rodar de novo sem problema.
cd "$(dirname "$0")/.." || exit 1
S=""; [ "$(id -u)" = 0 ] || S=sudo
command -v ffmpeg >/dev/null && command -v g++ >/dev/null && [ -f /usr/include/stb/stb_truetype.h ] || { $S apt-get update -qq; $S apt-get install -y -qq g++ make ffmpeg libstb-dev; }
python3 -c "import numpy, scipy, PIL, faster_whisper, piper_tts" 2>/dev/null || pip install -q numpy scipy pillow faster-whisper piper-tts --break-system-packages
baixa() { [ -s "$2" ] || { curl -fsSL --retry 3 -o "$2.tmp" "$1" && mv "$2.tmp" "$2"; } || { rm -f "$2.tmp"; echo "NÃO BAIXOU: $1"; }; }
mkdir -p modelos/whisper-small
P=https://huggingface.co/rhasspy/piper-voices/resolve/main/pt/pt_BR/faber/medium/pt_BR-faber-medium.onnx
baixa "$P" modelos/voz.onnx; baixa "$P.json" modelos/voz.onnx.json          # voz provisória em português
for f in config.json model.bin tokenizer.json vocabulary.txt; do baixa "https://huggingface.co/Systran/faster-whisper-small/resolve/main/$f" "modelos/whisper-small/$f"; done
for c in g++ make ffmpeg ffprobe; do command -v $c >/dev/null && echo "ok    $c" || echo "FALTA $c"; done
[ -f /usr/include/stb/stb_truetype.h ] && echo "ok    stb" || echo "FALTA libstb-dev"
python3 -c "import numpy, scipy, PIL, faster_whisper" && echo "ok    python"; python3 -c "import piper_tts" 2>/dev/null && echo "ok    piper" || echo "FALTA piper (use a voz-guia no modo mudo)"
ls -la modelos/voz.onnx modelos/whisper-small/model.bin 2>/dev/null; echo "núcleos: $(nproc)"
