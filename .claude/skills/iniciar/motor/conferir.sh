#!/usr/bin/env bash
# Ficha técnica + folha de contato (20 quadros) para assistir ao vídeo antes de entregar.
# Uso: conferir.sh video.mp4 [folha.jpg]
set -euo pipefail
v=$1; folha=${2:-${v%.*}-folha.jpg}
ffprobe -v error -show_entries stream=codec_type,width,height,avg_frame_rate:format=duration,size -of default=nw=1 "$v"
d=$(ffprobe -v error -show_entries format=duration -of csv=p=0 "$v")
echo "Trechos pretos:"
ffmpeg -hide_banner -i "$v" -vf blackdetect=d=0.3:pix_th=0.05 -an -f null - 2>&1 | grep -o 'black_start.*' || echo "  nenhum"
if ffprobe -v error -select_streams a -show_entries stream=index -of csv=p=0 "$v" | grep -q .; then
  ffmpeg -hide_banner -i "$v" -af ebur128=peak=true -vn -f null - 2>&1 | tail -15 | grep -E '^ +(I|Peak):'
else
  echo "SEM ÁUDIO"
fi
ffmpeg -v error -y -i "$v" -vf "fps=20/$d,scale=320:-1,tile=5x4:padding=4" -frames:v 1 "$folha"
echo "Folha: $folha"
