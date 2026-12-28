#!/usr/bin/env bash
# Prepara uma máquina nova: Python com voz-guia e Whisper, e a voz-guia em português. Playwright e ffmpeg já vêm no ambiente.
set -euo pipefail
V=${VENV:-$HOME/.cache/video-dica/venv}; mkdir -p "$(dirname "$V")"; [ -x "$V/bin/python" ] || python3 -m venv "$V"
"$V/bin/pip" -q install numpy scipy piper-tts faster-whisper
B=https://huggingface.co/rhasspy/piper-voices/resolve/main/pt/pt_BR/faber/medium/pt_BR-faber-medium
for x in onnx onnx.json; do [ -s "$HOME/.cache/video-dica/faber.$x" ] || curl -fsSL -o "$HOME/.cache/video-dica/faber.$x" "$B.$x"; done
echo "pronto. Use: export PYTHON=$V/bin/python NODE_PATH=\$(npm root -g)"
