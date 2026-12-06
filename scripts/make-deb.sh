#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
VERSION="$(sed -nE 's/^project\(DonKeySalsaPerc VERSION ([0-9.]+).*/\1/p' "$ROOT/CMakeLists.txt")"
NAME="Don Key Salsa Perc"
ARTEFACTS="$ROOT/build/DonKeySalsaPerc_artefacts/Release"
VST3="$ARTEFACTS/VST3/$NAME.vst3"
SO="$VST3/Contents/x86_64-linux/$NAME.so"
STANDALONE="$ARTEFACTS/Standalone/$NAME"
OUT="$ROOT/dist"
P="$OUT/deb-work"

[ -n "$VERSION" ] || { echo "No se pudo leer la version de CMakeLists.txt"; exit 1; }
[ -f "$SO" ] || { echo "Falta $SO (compila primero)"; exit 1; }

rm -rf "$P"
mkdir -p "$P/usr/lib/vst3" "$P/usr/bin" "$P/usr/share/doc/don-key-salsa-perc" "$P/DEBIAN"
cp -R "$VST3" "$P/usr/lib/vst3/"
strip --strip-unneeded "$P/usr/lib/vst3/$NAME.vst3/Contents/x86_64-linux/$NAME.so" || true

if [ -f "$STANDALONE" ]; then
    cp "$STANDALONE" "$P/usr/bin/don-key-salsa-perc"
    strip --strip-unneeded "$P/usr/bin/don-key-salsa-perc" || true
    chmod 755 "$P/usr/bin/don-key-salsa-perc"
fi

cp "$ROOT/LICENSE" "$P/usr/share/doc/don-key-salsa-perc/copyright"
cp "$ROOT/ASSETS_LICENSE.md" "$P/usr/share/doc/don-key-salsa-perc/ASSETS_LICENSE.md"
cp "$ROOT/assets/branding/CREDITS.txt" "$P/usr/share/doc/don-key-salsa-perc/CREDITS.txt"

SIZE="$(du -sk "$P" | cut -f1)"
cat > "$P/DEBIAN/control" <<CTRL
Package: don-key-salsa-perc
Version: $VERSION
Section: sound
Priority: optional
Architecture: amd64
Depends: libc6, libstdc++6, libfreetype6, libfontconfig1, libasound2 | libasound2t64
Installed-Size: $SIZE
Maintainer: Manuel Camargo (Don-Key Plugins)
Homepage: https://github.com/manueljcamargop/donkey-salsa-perc
Description: Don-Key Salsa Perc: instrumento VST3 de percusion salsa
 Congas (Quinto, Conga, Tumba), Bongo, Timbales, Cascara, Campanas, Clave,
 Guiro, Maracas y Jam Blocks con 5 presets y muestras CC0. by Manuel Camargo.
CTRL

chmod -R a+rX,go-w "$P"
find "$P" -type d -exec chmod 755 {} +
mkdir -p "$OUT"
DEB="$OUT/don-key-salsa-perc_${VERSION}_amd64.deb"
dpkg-deb --root-owner-group --build "$P" "$DEB" >/dev/null
rm -rf "$P"
echo "Paquete: $DEB ($(du -h "$DEB" | cut -f1))"
