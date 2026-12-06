# Don Key Salsa Perc — VST3 / AU Open Source

Instrumento virtual gratuito y de código abierto (**GPLv3**) para la colección **Don Key Plugins**, enfocado en percusión acústica de **Salsa y música Afro-Cubana**: Congas (Quinto, Conga, Tumba), Timbales (Macho 13", Hembra 14", Rimshot y Cáscara), Campanas (Mambo y Bongó), Bongó, Clave, Güiro, Maracas y Jam Blocks.

---

## Librerías gratuitas utilizadas

Este proyecto se construye al 100% con librerías de código abierto y muestras gratuitas en Dominio Público (**CC0-1.0**):

- **Motor y Framework:** [JUCE](https://github.com/juce-framework/JUCE) (C++ / CMake, licencia GPLv3).
- **Muestras de audio (CC0-1.0, libres de regalías):**
  - [Versilian Community Sample Library (VCSL)](https://github.com/sgossner/VCSL): Quinto, Conga, Tumba (golpes abiertos y muteados), Campana de Bongó, Cáscara y Rimshots.
  - [Virtuosity Drums](https://github.com/sfzinstruments/virtuosity_drums): Timbal Macho 13" y Hembra 14" (múltiples capas de velocidad y *round-robin*), Bongó Macho/Hembra, Campana de Timbal, Claves, Güiro, Maracas/Shaker y Jam Blocks.

---

## Características principales

- **5 Presets de fábrica integrados** (seleccionables desde la cabecera o desde el menú de presets del DAW):
  1. **Salsa Full Kit:** Set completo de salsa (Congas, Bongó, Timbales, Campanas, Clave, Güiro, Maracas y Jam Blocks).
  2. **Solo Congas:** 20 variaciones exclusivas de Quinto, Conga y Tumba (Open, Slap, Hand Mute, Finger Mute, Heel/Bass y afinaciones graves/agudas).
  3. **Solo Bongó:** 20 variaciones exclusivas de Bongó Macho y Hembra (Open, Muted, Slap, Roll/Redobles, Ghost y afinaciones).
  4. **Solo Timbales:** 20 variaciones exclusivas de Timbal Macho 13", Hembra 14", Rimshots, Cáscaras y afinaciones secas/abiertas.
  5. **Campanas y Menor:** Campana Mambo, Campana Bongó, Claves, Güiro Corto/Largo, Maracas y Jam Blocks.
- **20 Pads interactivos de Salsa** (cuadrícula 4×4 + tira de percusión menor).
- **Múltiples capas de velocidad y Round-Robin** (hasta 5 capas dinámicas y repetición alternada para que los repiques y el tumbao suenen naturales).
- **Grupos de Muteo / Choke reales:** El *Quinto Slap*, *Conga Mute* y *Tumba Mute* apagan suavemente el sonido abierto del mismo tambor, igual que la mano del conguero.
- **Reproductor de Groove Salsa inteligente:** Botón `GROOVE` que se adapta automáticamente al preset activo (Tumbao completo, solo Congas, Martillo de Bongó, Cáscara de Timbal o Campanas/Clave), con control de BPM (`85–215`).
- **Inspector por Pad:** Afinación (`-12` a `+12` semitonos), Nivel (`dB`), Paneo estéreo, Decay, envío a Reverb y opción **Cargar WAV...** para usar tus propios samples `.wav`, `.aiff` o `.flac`.
- **Bus Master:** Saturación analógica (*Punch*), filtro de brillo (*Tone*), Room Reverb estéreo y limitador suave de salida.
- **Doble mapeo MIDI (Dual):** Funciona simultáneamente con controladores de pads (`C1–G2`, notas `36–55`) y con archivos MIDI estándar **GM Latin** (`56, 60–77`).

### Instalación rápida en Mac (1 comando en Terminal)
```bash
curl -fsSL https://raw.githubusercontent.com/manueljcamargop/donkey-salsa-perc/main/scripts/install_mac.sh | bash
```

---

## Mapa MIDI (Modo Dual por defecto)

| Pad | Instrumento | Nota Pads | Nota GM Latin | Grupo Mute |
|---:|---|---|---|---:|
| 1 | Quinto Open | C1 (36) | D#3 (63) | M1 |
| 2 | Quinto Slap | C#1 (37) | D3 (62) | M1 |
| 3 | Conga Open | D1 (38) | — | M2 |
| 4 | Conga Mute | D#1 (39) | — | M2 |
| 5 | Tumba Open | E1 (40) | E3 (64) | M3 |
| 6 | Tumba Mute | F1 (41) | — | M3 |
| 7 | Bongó Macho | F#1 (42) | C3 (60) | M4 |
| 8 | Bongó Hembra | G1 (43) | C#3 (61) | M5 |
| 9 | Timbal Macho 13" | G#1 (44) | F3 (65) | — |
| 10 | Timbal Hembra 14" | A1 (45) | F#3 (66) | — |
| 11 | Timbal Rimshot | A#1 (46) | — | — |
| 12 | Cáscara | B1 (47) | — | — |
| 13 | Campana Mambo | C2 (48) | G#2 (56) | — |
| 14 | Campana Bongó | C#2 (49) | G3 / G#3 (67/68) | — |
| 15 | Clave Salsa | D2 (50) | D#4 (75) | — |
| 16 | Güiro Corto | D#2 (51) | C#4 (73) | M6 |
| 17 | Güiro Largo | E2 (52) | D4 (74) | M6 |
| 18 | Maracas | F2 (53) | A#3 / A3 (70/69) | — |
| 19 | Jam Block Hi | F#2 (54) | E4 (76) | — |
| 20 | Jam Block Lo | G2 (55) | F4 (77) | — |

---

## Compilar en macOS (Apple Silicon + Intel)

### Opción 1: Automática en GitHub Actions (sin configurar nada en tu Mac)
1. Sube este repositorio a GitHub.
2. En la pestaña **Actions**, se ejecutará el workflow `Build Don Key Salsa Perc (macOS & Linux)`.
3. Descarga el archivo **DonKeySalsaPerc-macOS-Universal.zip** con el `.vst3`, el `.component` (Audio Unit para Logic Pro / GarageBand) y la app Standalone.

### Opción 2: Directo en tu Mac
Requisitos: **Xcode** (o Command Line Tools) y **CMake** (`brew install cmake`).

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release -j 4
ctest --test-dir build --output-on-failure -C Release
```

Para instalar los plugins compilados en tu Mac:

```bash
cp -R "build/DonKeySalsaPerc_artefacts/Release/VST3/Don Key Salsa Perc.vst3" ~/Library/Audio/Plug-Ins/VST3/
cp -R "build/DonKeySalsaPerc_artefacts/Release/AU/Don Key Salsa Perc.component" ~/Library/Audio/Plug-Ins/Components/
```

---

## Créditos y Licencia

- **Autor:** © 2026 Manuel Camargo — **Don-Key Plugins**
- **Código del plugin:** **GNU General Public License v3.0 (GPLv3)** — ver [LICENSE](LICENSE) y [CREDITS.txt](assets/branding/CREDITS.txt).
- **Muestras de audio incluidas:** **CC0-1.0 (Dominio Público)** — ver [ASSETS_LICENSE.md](ASSETS_LICENSE.md).
