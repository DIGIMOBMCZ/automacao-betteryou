#!/bin/sh
# Junta os planos com o som: ferramentas/montar.sh videos/<nome> pastaPlanos saida.mp4
set -e
P="$1"; D="$2"; O="$3"; L="$D/lista.txt"; : > "$L"
for f in "$D"/plano_*.mkv; do echo "file '$(realpath "$f")'" >> "$L"; done
ffmpeg -v error -y -f concat -safe 0 -i "$L" -i "$P/mix.wav" -map 0:v -map 1:a -c:v libx264 -preset slow -crf 17 -pix_fmt yuv420p -profile:v high -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:a aac -b:a 192k -ar 48000 -movflags +faststart -shortest "$O"
