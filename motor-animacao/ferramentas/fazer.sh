#!/bin/sh
# Do código ao vídeo conferido: ferramentas/fazer.sh <nome> <altura> <pastaSaida>
#   rascunho: ferramentas/fazer.sh meu-video 960 rascunho/     final: ferramentas/fazer.sh meu-video 1920 final/
# Precisa de voz.wav e tempos.json na pasta do vídeo. Sai: <pastaSaida>/video.mp4, folhas/ e efeitos.wav
set -e
cd "$(dirname "$0")/.."; V="videos/$1"; H="$2"; D="$3"; mkdir -p "$D"
make -s VIDEO="$1"
python3 "$V/som.py"
rm -f "$D"/plano_*.mkv; "$V/filme" "$H" 24 "$D"
ferramentas/montar.sh "$V" "$D" "$D/video.mp4"
python3 ferramentas/folha.py "$D" "$D/folhas"
cp "$V/efeitos.wav" "$D/"
python3 ferramentas/qualidade.py "$D/video.mp4" "$V" "$H"
