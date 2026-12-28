#!/usr/bin/env bash
# fazer.sh <pasta-do-video>   render + som + montagem + medição. Precisa de voz.wav e tempos.json (voz.py)
set -euo pipefail
P=$1; D=$(cd "$(dirname "$0")" && pwd); PY=${PYTHON:-python3}
node "$D/render.mjs" "$P" final & R=$!
$PY "$D/som.py" "$P"; wait $R
ffmpeg -v error -y -framerate 30 -i "$P/saida/quadros/%05d.jpg" -i "$P/saida/mix.wav" -c:v libx264 -crf 17 -preset medium -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -vf "scale=out_color_matrix=bt709:out_range=tv,format=yuv420p" -c:a aac -b:a 256k -shortest -movflags +faststart "$P/saida/video.mp4"
ffmpeg -v error -y -i "$P/saida/video.mp4" -vf "fps=1.5,scale=216:-1,tile=8x5" -frames:v 1 "$P/saida/folha.jpg"
$PY "$D/medir.py" "$P/saida/video.mp4" "$P/tempos.json"
