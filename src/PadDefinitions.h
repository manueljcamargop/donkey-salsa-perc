#pragma once

#include <array>
#include <vector>

namespace donkey
{

constexpr int kNumMainPads = 16;
constexpr int kNumExtraPads = 4;
constexpr int kNumTotalPads = kNumMainPads + kNumExtraPads;

enum class MidiMappingMode : int
{
    Dual = 0,     // Responds to both Pads (C1-G2 / 36-55) AND GM Latin (56, 60-77)
    PadsOnly = 1, // Chromatic pads C1-G2 (36-55)
    GmLatin = 2   // General MIDI Latin Percussion standard (56, 60-77)
};

enum class PadSection : int
{
    Congas = 0,
    Timbales = 1,
    Campanas = 2,
    Bongo = 3,
    Menor = 4
};

struct SampleLayerDef
{
    int minVelocity = 1;
    int maxVelocity = 127;
    std::vector<const char*> filenames;
};

struct PadDef
{
    int index = 0;
    const char* id = "";
    const char* displayName = "";
    const char* noteLabel = "";
    PadSection section = PadSection::Congas;
    int padMidiNote = 36;
    int gmMidiNote = -1;
    int gmAltMidiNote = -1;
    int chokeGroup = 0;
    float defaultGainDb = 0.0f;
    float defaultPan = 0.0f;
    float defaultPitchSemitones = 0.0f;
    float defaultDecay = 1.0f;
    float defaultReverbSend = 0.18f;
    bool applyCascaraFilter = false;
    bool applySlapPresence = false;
    std::vector<SampleLayerDef> layers;
};

inline std::vector<PadDef> getDefaultPadDefinitions()
{
    return {
        // --- ROW 0: CONGAS (Quinto & Conga) ---
        {
            0, "quinto_open", "Quinto Open", "C1 / D#3", PadSection::Congas,
            36, 63, -1, 1, 0.5f, -0.35f, 0.0f, 1.0f, 0.20f, false, false,
            {
                { 1, 48,   { "quinto_open_v1_rr1.wav", "quinto_open_v1_rr2.wav" } },
                { 49, 92,  { "quinto_open_v2_rr1.wav", "quinto_open_v2_rr2.wav" } },
                { 93, 127, { "quinto_open_v3_rr1.wav", "quinto_open_v3_rr2.wav" } }
            }
        },
        {
            1, "quinto_slap", "Quinto Slap", "C#1 / D3", PadSection::Congas,
            37, 62, -1, 1, 1.5f, -0.35f, 1.0f, 0.72f, 0.16f, false, true,
            {
                { 1, 68,   { "quinto_slap_v1_rr1.wav", "quinto_slap_v1_rr2.wav" } },
                { 69, 127, { "quinto_slap_v2_rr1.wav", "quinto_slap_v2_rr2.wav" } }
            }
        },
        {
            2, "conga_open", "Conga Open", "D1", PadSection::Congas,
            38, -1, -1, 2, 0.5f, -0.18f, 0.0f, 1.0f, 0.20f, false, false,
            {
                { 1, 48,   { "conga_open_v1_rr1.wav", "conga_open_v1_rr2.wav" } },
                { 49, 92,  { "conga_open_v2_rr1.wav", "conga_open_v2_rr2.wav" } },
                { 93, 127, { "conga_open_v3_rr1.wav", "conga_open_v3_rr2.wav" } }
            }
        },
        {
            3, "conga_mute", "Conga Mute", "D#1", PadSection::Congas,
            39, -1, -1, 2, 1.0f, -0.18f, 0.5f, 0.65f, 0.14f, false, true,
            {
                { 1, 68,   { "conga_mute_v1_rr1.wav", "conga_mute_v1_rr2.wav" } },
                { 69, 127, { "conga_mute_v2_rr1.wav", "conga_mute_v2_rr2.wav" } }
            }
        },

        // --- ROW 1: TUMBA & BONGO ---
        {
            4, "tumba_open", "Tumba Open", "E1 / E3", PadSection::Congas,
            40, 64, -1, 3, 1.0f, -0.45f, 0.0f, 1.0f, 0.22f, false, false,
            {
                { 1, 48,   { "tumba_open_v1_rr1.wav", "tumba_open_v1_rr2.wav" } },
                { 49, 92,  { "tumba_open_v2_rr1.wav", "tumba_open_v2_rr2.wav" } },
                { 93, 127, { "tumba_open_v3_rr1.wav", "tumba_open_v3_rr2.wav" } }
            }
        },
        {
            5, "tumba_mute", "Tumba Mute", "F1", PadSection::Congas,
            41, -1, -1, 3, 1.2f, -0.45f, 0.0f, 0.68f, 0.14f, false, false,
            {
                { 1, 68,   { "tumba_mute_v1_rr1.wav", "tumba_mute_v1_rr2.wav" } },
                { 69, 127, { "tumba_mute_v2_rr1.wav", "tumba_mute_v2_rr2.wav" } }
            }
        },
        {
            6, "bongo_macho", "Bongo Macho", "F#1 / C3", PadSection::Bongo,
            42, 60, -1, 4, 0.0f, 0.15f, 0.0f, 1.0f, 0.18f, false, false,
            {
                { 1, 48,   { "bongo_hi_v1_rr1.wav", "bongo_hi_v1_rr2.wav" } },
                { 49, 92,  { "bongo_hi_v2_rr1.wav", "bongo_hi_v2_rr2.wav" } },
                { 93, 127, { "bongo_hi_v3_rr1.wav", "bongo_hi_v3_rr2.wav" } }
            }
        },
        {
            7, "bongo_hembra", "Bongo Hembra", "G1 / C#3", PadSection::Bongo,
            43, 61, -1, 5, 0.0f, 0.25f, 0.0f, 1.0f, 0.18f, false, false,
            {
                { 1, 48,   { "bongo_lo_v1_rr1.wav", "bongo_lo_v1_rr2.wav" } },
                { 49, 92,  { "bongo_lo_v2_rr1.wav", "bongo_lo_v2_rr2.wav" } },
                { 93, 127, { "bongo_lo_v3_rr1.wav", "bongo_lo_v3_rr2.wav" } }
            }
        },

        // --- ROW 2: TIMBALES ---
        {
            8, "timbal_macho", "Timbal Macho", "G#1 / F3", PadSection::Timbales,
            44, 65, -1, 0, 1.0f, 0.28f, 0.0f, 1.0f, 0.24f, false, false,
            {
                { 1, 26,   { "timb13_v1_rr1.wav", "timb13_v1_rr2.wav" } },
                { 27, 51,  { "timb13_v2_rr1.wav", "timb13_v2_rr2.wav" } },
                { 52, 77,  { "timb13_v3_rr1.wav", "timb13_v3_rr2.wav" } },
                { 78, 102, { "timb13_v4_rr1.wav", "timb13_v4_rr2.wav" } },
                { 103, 127,{ "timb13_v5_rr1.wav", "timb13_v5_rr2.wav" } }
            }
        },
        {
            9, "timbal_hembra", "Timbal Hembra", "A1 / F#3", PadSection::Timbales,
            45, 66, -1, 0, 1.0f, 0.42f, 0.0f, 1.0f, 0.24f, false, false,
            {
                { 1, 32,   { "timb14_v1_rr1.wav", "timb14_v1_rr2.wav" } },
                { 33, 64,  { "timb14_v2_rr1.wav", "timb14_v2_rr2.wav" } },
                { 65, 96,  { "timb14_v3_rr1.wav", "timb14_v3_rr2.wav" } },
                { 97, 127, { "timb14_v4_rr1.wav", "timb14_v4_rr2.wav" } }
            }
        },
        {
            10, "timbal_rim", "Timbal Rimshot", "A#1", PadSection::Timbales,
            46, -1, -1, 0, 1.5f, 0.34f, 3.0f, 0.85f, 0.22f, false, true,
            {
                { 1, 68,   { "timb_rim_v1_rr1.wav", "timb_rim_v1_rr2.wav" } },
                { 69, 127, { "timb_rim_v2_rr1.wav", "timb_rim_v2_rr2.wav" } }
            }
        },
        {
            11, "cascara", "Cascara", "B1", PadSection::Timbales,
            47, -1, -1, 0, 2.0f, 0.38f, 4.0f, 0.55f, 0.16f, true, false,
            {
                { 1, 68,   { "cascara_v1_rr1.wav", "cascara_v1_rr2.wav" } },
                { 69, 127, { "cascara_v2_rr1.wav", "cascara_v2_rr2.wav" } }
            }
        },

        // --- ROW 3: CAMPANAS & BASE ---
        {
            12, "campana_timbal", "Campana Mambo", "C2 / G#2", PadSection::Campanas,
            48, 56, -1, 0, -1.0f, 0.18f, 0.0f, 1.0f, 0.18f, false, false,
            {
                { 1, 48,   { "campana_timbal_v1_rr1.wav", "campana_timbal_v1_rr2.wav" } },
                { 49, 92,  { "campana_timbal_v2_rr1.wav", "campana_timbal_v2_rr2.wav" } },
                { 93, 127, { "campana_timbal_v3_rr1.wav", "campana_timbal_v3_rr2.wav" } }
            }
        },
        {
            13, "campana_bongo", "Campana Bongo", "C#2 / G3", PadSection::Campanas,
            49, 67, 68, 0, 0.0f, -0.10f, 0.0f, 1.0f, 0.18f, false, false,
            {
                { 1, 48,   { "campana_bongo_v1_rr1.wav" } },
                { 49, 92,  { "campana_bongo_v2_rr1.wav" } },
                { 93, 127, { "campana_bongo_v3_rr1.wav" } }
            }
        },
        {
            14, "clave", "Clave Salsa", "D2 / D#4", PadSection::Menor,
            50, 75, -1, 0, -1.0f, 0.0f, 0.0f, 1.0f, 0.14f, false, false,
            {
                { 1, 48,   { "clave_v1_rr1.wav", "clave_v1_rr2.wav" } },
                { 49, 92,  { "clave_v2_rr1.wav", "clave_v2_rr2.wav" } },
                { 93, 127, { "clave_v3_rr1.wav", "clave_v3_rr2.wav" } }
            }
        },
        {
            15, "guiro_corto", "Guiro Corto", "D#2 / C#4", PadSection::Menor,
            51, 73, -1, 6, -1.5f, -0.22f, 0.0f, 1.0f, 0.14f, false, false,
            {
                { 1, 127, { "guiro_fast_rr1.wav", "guiro_fast_rr2.wav" } }
            }
        },

        // --- EXTRA STRIP: PERCUSION MENOR GM ---
        {
            16, "guiro_largo", "Guiro Largo", "E2 / D4", PadSection::Menor,
            52, 74, -1, 6, -1.5f, -0.22f, 0.0f, 1.0f, 0.14f, false, false,
            {
                { 1, 127, { "guiro_med_rr1.wav", "guiro_med_rr2.wav" } }
            }
        },
        {
            17, "maracas", "Maracas", "F2 / A#3", PadSection::Menor,
            53, 70, 69, 0, -2.0f, 0.22f, 0.0f, 1.0f, 0.16f, false, false,
            {
                { 1, 127, { "shaker_down_rr1.wav", "shaker_up_rr1.wav" } }
            }
        },
        {
            18, "jamblock_hi", "Jam Block Hi", "F#2 / E4", PadSection::Campanas,
            54, 76, -1, 0, -1.0f, -0.15f, 0.0f, 1.0f, 0.16f, false, false,
            {
                { 1, 68,   { "jamblock_hi_rr1.wav" } },
                { 69, 127, { "jamblock_hi_rr2.wav" } }
            }
        },
        {
            19, "jamblock_lo", "Jam Block Lo", "G2 / F4", PadSection::Campanas,
            55, 77, -1, 0, -1.0f, -0.08f, 0.0f, 1.0f, 0.16f, false, false,
            {
                { 1, 68,   { "jamblock_lo_rr1.wav" } },
                { 69, 127, { "jamblock_lo_rr2.wav" } }
            }
        }
    };
}

} // namespace donkey
