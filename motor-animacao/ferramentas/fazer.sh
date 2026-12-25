#!/bin/sh
# Do código ao vídeo conferido: ferramentas/fazer.sh <nome> <altura> <pastaSaida>
#   só alguns planos (contam do 0; os outros já têm de estar na pasta): ferramentas/fazer.sh meu-video 960 rascunho/ 3 4
#   rascunho: ferramentas/fazer.sh meu-video 960 rascunho/     final: ferramentas/fazer.sh meu-video 1920 final/
# Precisa de voz.wav e tempos.json na pasta do vídeo. Sai: <pastaSaida>/video.mp4, folhas/ e efeitos.wav
set -e
cd "$(dirname "$0")/.."; V="videos/$1"; H="$2"; D="$3"; mkdir -p "$D"; shift 3
make -s VIDEO="${V#videos/}"
python3 "$V/som.py"
if [ $# -gt 0 ]; then for p in "$@"; do "$V/filme" "$H" 24 "$D" "$p"; done; else rm -f "$D"/plano_*.mkv; "$V/filme" "$H" 24 "$D"; fi
ferramentas/montar.sh "$V" "$D" "$D/video.mp4"
python3 ferramentas/folha.py "$D" "$D/folhas"
cp "$V/efeitos.wav" "$D/"
python3 ferramentas/qualidade.py "$D/video.mp4" "$V" "$H"
