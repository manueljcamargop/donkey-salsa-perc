#!/usr/bin/env bash
set -euo pipefail

# Descarga todos los instaladores (Mac .pkg/.zip, Windows .exe/.zip, Linux .deb/.tar.gz)
# del ultimo Release en GitHub y los guarda en la carpeta que indiques (por ejemplo en tu SSD externo).
#
# Uso:
#   bash save_installers_to_folder.sh "/Volumes/MI_SSD/Instaladores_DonKey"

TARGET_DIR="${1:-}"

if [ -z "$TARGET_DIR" ]; then
    echo "Uso: $0 \"/ruta/de/tu/ssd/carpeta\""
    echo ""
    if [ -d "/Volumes" ]; then
        echo "Discos detectados en /Volumes:"
        ls -1 /Volumes
    fi
    exit 1
fi

mkdir -p "$TARGET_DIR"

API_JSON="$(curl -fsSL "https://api.github.com/repos/manueljcamargop/donkey-salsa-perc/releases/latest")"
TAG="$(echo "$API_JSON" | python3 -c "import sys,json; print(json.load(sys.stdin)['tag_name'])")"
URLS="$(echo "$API_JSON" | python3 -c "import sys,json; [print(a['browser_download_url']) for a in json.load(sys.stdin)['assets']]")"

echo ">>> Descargando instaladores de Don-Key Salsa Perc ($TAG) en:"
echo "    $TARGET_DIR"
echo ""

for url in $URLS; do
    fname="$(basename "$url")"
    echo " -> $fname"
    curl -fL "$url" -o "$TARGET_DIR/$fname"
done

echo ""
echo "Listo! Todos los instaladores quedaron guardados en: $TARGET_DIR"
ls -lh "$TARGET_DIR"
