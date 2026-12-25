#!/bin/sh
# Gera animacao-por-codigo.skill (skill/ + cópia do motor): ferramentas/empacotar_skill.sh [pastaSaida]
set -e
cd "$(dirname "$0")/.."; O=$(realpath "${1:-.}"); T=$(mktemp -d); S="$T/animacao-por-codigo"; mkdir -p "$S/assets/motor"
cp -r skill/SKILL.md skill/references "$S/"
git ls-files -co --exclude-standard | grep -v -e '^skill/' -e 'empacotar_skill' -e '\.png$' -e '^videos/piloto-chave/capa.jpg$' | while read -r f; do mkdir -p "$S/assets/motor/$(dirname "$f")"; cp -p "$f" "$S/assets/motor/$f"; done
mkdir -p "$S/assets/motor/videos/estilo"; ffmpeg -v error -y -i videos/estilo/quadro_estilo.png -vf scale=540:-1 -q:v 4 "$S/assets/motor/videos/estilo/quadro_estilo.jpg"
sed -i 's/quadro_estilo\.png/quadro_estilo.jpg/' "$S/assets/motor/estilo.md"
sed -i '/empacotar_skill/d' "$S/assets/motor/LEIAME.md"   # o método, lá, é a própria skill
rm -f "$O/animacao-por-codigo.skill"; (cd "$T" && python3 -c "import shutil; shutil.make_archive('p', 'zip', '.', 'animacao-por-codigo')"); mv "$T/p.zip" "$O/animacao-por-codigo.skill"
[ -z "$2" ] || cp -r "$S" "$O/"   # segundo argumento: deixa também a pasta aberta
rm -rf "$T"; ls -la "$O/animacao-por-codigo.skill"
