#!/bin/sh
# Cria videos/<nome> a partir do modelo: ferramentas/novo_video.sh <nome>
cd "$(dirname "$0")/.." || exit 1
[ -n "$1" ] && [ ! -e "videos/$1" ] || { echo "diga um nome que ainda não exista em videos/"; exit 1; }
cp -r videos/_modelo "videos/$1" && echo "criado: videos/$1"
