#pragma once

#include <array>
#include <vector>

namespace donkey
{

constexpr int kNumMainPads = 16;
constexpr int kNumExtraPads = 4;
constexpr int kNumTotalPads = kNumMainPads + kNumExtraPads;
constexpr int kNumPresets = 5;

enum class MidiMappingMode : int
{
    Dual = 0,     // Responds to both Pads (C1-G2 / 36-55) AND GM Latin (56, 60-77)
    PadsOnly = 1, // Chromatic pads C1-G2 (36-55)
    GmLatin = 2   // General MIDI Latin Percussion standard (56, 60-77)
};

enum class KitPreset : int
{
    SalsaFullKit = 0,
    SoloCongas = 1,
    SoloBongo = 2,
    SoloTimbales = 3,
    SoloCampanasYMenor = 4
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

inline std::vector<const char*> getPresetNames()
{
    return {
        "1. Salsa Full Kit",
        "2. Solo Congas",
        "3. Solo Bongo",
        "4. Solo Timbales",
        "5. Campanas y Menor"
    };
}

inline std::vector<PadDef> getPresetPadDefinitions(KitPreset preset)
{
    // Helper layer sets reused cleanly across presets
    const std::vector<SampleLayerDef> quintoOpenLayers = {
        { 1, 48,   { "quinto_open_v1_rr1.wav", "quinto_open_v1_rr2.wav" } },
        { 49, 92,  { "quinto_open_v2_rr1.wav", "quinto_open_v2_rr2.wav" } },
        { 93, 127, { "quinto_open_v3_rr1.wav", "quinto_open_v3_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> quintoSlapLayers = {
        { 1, 68,   { "quinto_slap_v1_rr1.wav", "quinto_slap_v1_rr2.wav" } },
        { 69, 127, { "quinto_slap_v2_rr1.wav", "quinto_slap_v2_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> congaOpenLayers = {
        { 1, 48,   { "conga_open_v1_rr1.wav", "conga_open_v1_rr2.wav" } },
        { 49, 92,  { "conga_open_v2_rr1.wav", "conga_open_v2_rr2.wav" } },
        { 93, 127, { "conga_open_v3_rr1.wav", "conga_open_v3_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> congaMuteLayers = {
        { 1, 68,   { "conga_mute_v1_rr1.wav", "conga_mute_v1_rr2.wav" } },
        { 69, 127, { "conga_mute_v2_rr1.wav", "conga_mute_v2_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> conga17HmLayers = {
        { 1, 68,   { "conga17_hm_v1_rr1.wav", "conga17_hm_v1_rr2.wav" } },
        { 69, 127, { "conga17_hm_v2_rr1.wav", "conga17_hm_v2_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> conga22OpenLayers = {
        { 1, 48,   { "conga22_open_v1_rr1.wav" } },
        { 49, 92,  { "conga22_open_v2_rr1.wav" } },
        { 93, 127, { "conga22_open_v3_rr1.wav" } }
    };
    const std::vector<SampleLayerDef> tumbaOpenLayers = {
        { 1, 48,   { "tumba_open_v1_rr1.wav", "tumba_open_v1_rr2.wav" } },
        { 49, 92,  { "tumba_open_v2_rr1.wav", "tumba_open_v2_rr2.wav" } },
        { 93, 127, { "tumba_open_v3_rr1.wav", "tumba_open_v3_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> tumbaMuteLayers = {
        { 1, 68,   { "tumba_mute_v1_rr1.wav", "tumba_mute_v1_rr2.wav" } },
        { 69, 127, { "tumba_mute_v2_rr1.wav", "tumba_mute_v2_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> tumba24OpenLayers = {
        { 1, 48,   { "tumba24_open_v1_rr1.wav" } },
        { 49, 92,  { "tumba24_open_v2_rr1.wav" } },
        { 93, 127, { "tumba24_open_v3_rr1.wav" } }
    };

    const std::vector<SampleLayerDef> bongoHiOpenLayers = {
        { 1, 48,   { "bongo_hi_v1_rr1.wav", "bongo_hi_v1_rr2.wav" } },
        { 49, 92,  { "bongo_hi_v2_rr1.wav", "bongo_hi_v2_rr2.wav" } },
        { 93, 127, { "bongo_hi_v3_rr1.wav", "bongo_hi_v3_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> bongoHiMuteLayers = {
        { 1, 48,   { "bongo_hi_mute_v1_rr1.wav" } },
        { 49, 92,  { "bongo_hi_mute_v2_rr1.wav" } },
        { 93, 127, { "bongo_hi_mute_v3_rr1.wav" } }
    };
    const std::vector<SampleLayerDef> bongoHiRollLayers = {
        { 1, 127, { "bongo_hi_roll_rr1.wav", "bongo_hi_roll_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> bongoLoOpenLayers = {
        { 1, 48,   { "bongo_lo_v1_rr1.wav", "bongo_lo_v1_rr2.wav" } },
        { 49, 92,  { "bongo_lo_v2_rr1.wav", "bongo_lo_v2_rr2.wav" } },
        { 93, 127, { "bongo_lo_v3_rr1.wav", "bongo_lo_v3_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> bongoLoMuteLayers = {
        { 1, 48,   { "bongo_lo_mute_v1_rr1.wav" } },
        { 49, 92,  { "bongo_lo_mute_v2_rr1.wav" } },
        { 93, 127, { "bongo_lo_mute_v3_rr1.wav" } }
    };
    const std::vector<SampleLayerDef> bongoLoRollLayers = {
        { 1, 127, { "bongo_lo_roll_rr1.wav", "bongo_lo_roll_rr2.wav" } }
    };

    const std::vector<SampleLayerDef> timbal13Layers = {
        { 1, 26,   { "timb13_v1_rr1.wav", "timb13_v1_rr2.wav" } },
        { 27, 51,  { "timb13_v2_rr1.wav", "timb13_v2_rr2.wav" } },
        { 52, 77,  { "timb13_v3_rr1.wav", "timb13_v3_rr2.wav" } },
        { 78, 102, { "timb13_v4_rr1.wav", "timb13_v4_rr2.wav" } },
        { 103, 127,{ "timb13_v5_rr1.wav", "timb13_v5_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> timbal14Layers = {
        { 1, 32,   { "timb14_v1_rr1.wav", "timb14_v1_rr2.wav" } },
        { 33, 64,  { "timb14_v2_rr1.wav", "timb14_v2_rr2.wav" } },
        { 65, 96,  { "timb14_v3_rr1.wav", "timb14_v3_rr2.wav" } },
        { 97, 127, { "timb14_v4_rr1.wav", "timb14_v4_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> timbRimLayers = {
        { 1, 68,   { "timb_rim_v1_rr1.wav", "timb_rim_v1_rr2.wav" } },
        { 69, 127, { "timb_rim_v2_rr1.wav", "timb_rim_v2_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> cascaraLayers = {
        { 1, 68,   { "cascara_v1_rr1.wav", "cascara_v1_rr2.wav" } },
        { 69, 127, { "cascara_v2_rr1.wav", "cascara_v2_rr2.wav" } }
    };

    const std::vector<SampleLayerDef> campanaTimbalLayers = {
        { 1, 48,   { "campana_timbal_v1_rr1.wav", "campana_timbal_v1_rr2.wav" } },
        { 49, 92,  { "campana_timbal_v2_rr1.wav", "campana_timbal_v2_rr2.wav" } },
        { 93, 127, { "campana_timbal_v3_rr1.wav", "campana_timbal_v3_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> campanaTimbalMuteLayers = {
        { 1, 68,   { "campana_timbal_mute_v1.wav" } },
        { 69, 127, { "campana_timbal_mute_v2.wav" } }
    };
    const std::vector<SampleLayerDef> campanaBongoLayers = {
        { 1, 48,   { "campana_bongo_v1_rr1.wav" } },
        { 49, 92,  { "campana_bongo_v2_rr1.wav" } },
        { 93, 127, { "campana_bongo_v3_rr1.wav" } }
    };
    const std::vector<SampleLayerDef> campanaBongoMuteLayers = {
        { 1, 127, { "campana_bongo_v1_rr1.wav" } }
    };

    const std::vector<SampleLayerDef> claveLayers = {
        { 1, 48,   { "clave_v1_rr1.wav", "clave_v1_rr2.wav" } },
        { 49, 92,  { "clave_v2_rr1.wav", "clave_v2_rr2.wav" } },
        { 93, 127, { "clave_v3_rr1.wav", "clave_v3_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> guiroFastLayers = {
        { 1, 127, { "guiro_fast_rr1.wav", "guiro_fast_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> guiroMedLayers = {
        { 1, 127, { "guiro_med_rr1.wav", "guiro_med_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> shakerBothLayers = {
        { 1, 127, { "shaker_down_rr1.wav", "shaker_up_rr1.wav" } }
    };
    const std::vector<SampleLayerDef> shakerDownLayers = {
        { 1, 127, { "shaker_down_rr1.wav" } }
    };
    const std::vector<SampleLayerDef> shakerUpLayers = {
        { 1, 127, { "shaker_up_rr1.wav" } }
    };
    const std::vector<SampleLayerDef> jamBlockHiLayers = {
        { 1, 68,   { "jamblock_hi_rr1.wav" } },
        { 69, 127, { "jamblock_hi_rr2.wav" } }
    };
    const std::vector<SampleLayerDef> jamBlockLoLayers = {
        { 1, 68,   { "jamblock_lo_rr1.wav" } },
        { 69, 127, { "jamblock_lo_rr2.wav" } }
    };

    switch (preset)
    {
        case KitPreset::SoloCongas:
            return {
                { 0,  "slot_0",  "Quinto Open",      "C1 / D#3", PadSection::Congas, 36, 63, -1, 1,  0.5f, -0.35f,  0.0f, 1.00f, 0.20f, false, false, quintoOpenLayers },
                { 1,  "slot_1",  "Quinto Slap",      "C#1 / D3", PadSection::Congas, 37, 62, -1, 1,  1.5f, -0.35f,  1.0f, 0.72f, 0.16f, false, true,  quintoSlapLayers },
                { 2,  "slot_2",  "Quinto High Slap", "D1",       PadSection::Congas, 38, -1, -1, 1,  1.5f, -0.35f,  3.5f, 0.52f, 0.15f, false, true,  quintoSlapLayers },
                { 3,  "slot_3",  "Quinto Bass",      "D#1",      PadSection::Congas, 39, -1, -1, 1,  1.0f, -0.35f, -6.0f, 0.42f, 0.12f, false, false, quintoOpenLayers },

                { 4,  "slot_4",  "Conga Open",       "E1",       PadSection::Congas, 40, -1, -1, 2,  0.5f, -0.10f,  0.0f, 1.00f, 0.20f, false, false, congaOpenLayers },
                { 5,  "slot_5",  "Conga Hand Mute",  "F1",       PadSection::Congas, 41, -1, -1, 2,  1.2f, -0.10f,  0.0f, 0.78f, 0.15f, false, true,  conga17HmLayers },
                { 6,  "slot_6",  "Conga Finger Mute","F#1",      PadSection::Congas, 42, -1, -1, 2,  1.0f, -0.10f,  0.5f, 0.62f, 0.14f, false, true,  congaMuteLayers },
                { 7,  "slot_7",  "Conga Heel/Bass",  "G1",       PadSection::Congas, 43, -1, -1, 2,  1.0f, -0.10f, -7.0f, 0.38f, 0.12f, false, false, congaOpenLayers },

                { 8,  "slot_8",  "Tumba Open",       "G#1 / E3", PadSection::Congas, 44, 64, -1, 3,  1.0f,  0.28f,  0.0f, 1.00f, 0.22f, false, false, tumbaOpenLayers },
                { 9,  "slot_9",  "Tumba Mute",       "A1",       PadSection::Congas, 45, -1, -1, 3,  1.2f,  0.28f,  0.0f, 0.68f, 0.14f, false, false, tumbaMuteLayers },
                { 10, "slot_10", "Tumba Bajo",       "A#1",      PadSection::Congas, 46, -1, -1, 3,  1.0f,  0.28f, -3.0f, 1.00f, 0.22f, false, false, tumbaOpenLayers },
                { 11, "slot_11", "Tumba Sub Bass",   "B1",       PadSection::Congas, 47, -1, -1, 3,  1.2f,  0.28f, -7.0f, 0.55f, 0.14f, false, false, tumbaOpenLayers },

                { 12, "slot_12", "Conga 22\" Open",  "C2",       PadSection::Congas, 48, -1, -1, 4,  0.5f,  0.08f,  0.0f, 1.00f, 0.18f, false, false, conga22OpenLayers },
                { 13, "slot_13", "Conga 22\" Slap",  "C#2",      PadSection::Congas, 49, -1, -1, 4,  1.2f,  0.08f,  2.5f, 0.68f, 0.16f, false, true,  conga17HmLayers },
                { 14, "slot_14", "Tumba 24\" Open",  "D2",       PadSection::Congas, 50, -1, -1, 5,  1.0f,  0.38f,  0.0f, 1.00f, 0.20f, false, false, tumba24OpenLayers },
                { 15, "slot_15", "Tumba 24\" Mute",  "D#2",      PadSection::Congas, 51, -1, -1, 5,  1.2f,  0.38f, -2.0f, 0.65f, 0.14f, false, false, tumbaMuteLayers },

                { 16, "slot_16", "Quinto Agudo (+2)","E2",       PadSection::Congas, 52, -1, -1, 1,  0.5f, -0.35f,  2.0f, 0.92f, 0.20f, false, false, quintoOpenLayers },
                { 17, "slot_17", "Conga Media (+1)", "F2",       PadSection::Congas, 53, -1, -1, 2,  0.5f, -0.10f,  1.0f, 0.95f, 0.20f, false, false, congaOpenLayers },
                { 18, "slot_18", "Tumba Quinta (-2)","F#2",      PadSection::Congas, 54, -1, -1, 5,  1.0f,  0.38f, -2.0f, 1.00f, 0.20f, false, false, tumba24OpenLayers },
                { 19, "slot_19", "Super Tumba (-5)", "G2",       PadSection::Congas, 55, -1, -1, 5,  1.0f,  0.38f, -5.0f, 0.90f, 0.20f, false, false, tumba24OpenLayers }
            };

        case KitPreset::SoloBongo:
            return {
                { 0,  "slot_0",  "Macho Open",       "C1 / C3",  PadSection::Bongo, 36, 60, -1, 1,  0.5f, -0.24f,  0.0f, 1.00f, 0.18f, false, false, bongoHiOpenLayers },
                { 1,  "slot_1",  "Macho Muted",      "C#1",      PadSection::Bongo, 37, -1, -1, 1,  1.0f, -0.24f,  0.0f, 0.72f, 0.15f, false, false, bongoHiMuteLayers },
                { 2,  "slot_2",  "Macho Slap",       "D1",       PadSection::Bongo, 38, -1, -1, 1,  1.5f, -0.24f,  2.5f, 0.58f, 0.15f, false, true,  bongoHiMuteLayers },
                { 3,  "slot_3",  "Macho Roll",       "D#1",      PadSection::Bongo, 39, -1, -1, 1,  0.5f, -0.24f,  0.0f, 1.00f, 0.20f, false, false, bongoHiRollLayers },

                { 4,  "slot_4",  "Hembra Open",      "E1 / C#3", PadSection::Bongo, 40, 61, -1, 2,  0.5f,  0.24f,  0.0f, 1.00f, 0.18f, false, false, bongoLoOpenLayers },
                { 5,  "slot_5",  "Hembra Muted",     "F1",       PadSection::Bongo, 41, -1, -1, 2,  1.0f,  0.24f,  0.0f, 0.72f, 0.15f, false, false, bongoLoMuteLayers },
                { 6,  "slot_6",  "Hembra Slap",      "F#1",      PadSection::Bongo, 42, -1, -1, 2,  1.5f,  0.24f,  2.0f, 0.58f, 0.15f, false, true,  bongoLoMuteLayers },
                { 7,  "slot_7",  "Hembra Roll",      "G1",       PadSection::Bongo, 43, -1, -1, 2,  0.5f,  0.24f,  0.0f, 1.00f, 0.20f, false, false, bongoLoRollLayers },

                { 8,  "slot_8",  "Macho Picante (+3)","G#1",     PadSection::Bongo, 44, -1, -1, 1,  0.5f, -0.24f,  3.0f, 0.90f, 0.18f, false, false, bongoHiOpenLayers },
                { 9,  "slot_9",  "Macho Tap Corto",  "A1",       PadSection::Bongo, 45, -1, -1, 1,  0.0f, -0.24f,  1.0f, 0.42f, 0.12f, false, false, bongoHiMuteLayers },
                { 10, "slot_10", "Hembra Media (+2)","A#1",      PadSection::Bongo, 46, -1, -1, 2,  0.5f,  0.24f,  2.0f, 0.95f, 0.18f, false, false, bongoLoOpenLayers },
                { 11, "slot_11", "Hembra Palma (-4)","B1",       PadSection::Bongo, 47, -1, -1, 2,  0.5f,  0.24f, -4.0f, 0.45f, 0.12f, false, false, bongoLoOpenLayers },

                { 12, "slot_12", "Macho Medio (-2)", "C2",       PadSection::Bongo, 48, -1, -1, 3,  0.5f, -0.18f, -2.0f, 1.00f, 0.18f, false, false, bongoHiOpenLayers },
                { 13, "slot_13", "Macho Roll Agudo", "C#2",      PadSection::Bongo, 49, -1, -1, 3,  0.5f, -0.18f,  2.5f, 1.00f, 0.20f, false, false, bongoHiRollLayers },
                { 14, "slot_14", "Hembra Grave (-3)","D2",       PadSection::Bongo, 50, -1, -1, 4,  0.5f,  0.18f, -3.0f, 1.00f, 0.18f, false, false, bongoLoOpenLayers },
                { 15, "slot_15", "Hembra Roll Grave","D#2",      PadSection::Bongo, 51, -1, -1, 4,  0.5f,  0.18f, -2.0f, 1.00f, 0.20f, false, false, bongoLoRollLayers },

                { 16, "slot_16", "Macho Ghost",      "E2",       PadSection::Bongo, 52, -1, -1, 1, -3.5f, -0.24f,  0.5f, 0.35f, 0.12f, false, false, bongoHiMuteLayers },
                { 17, "slot_17", "Hembra Ghost",     "F2",       PadSection::Bongo, 53, -1, -1, 2, -3.5f,  0.24f,  0.0f, 0.35f, 0.12f, false, false, bongoLoMuteLayers },
                { 18, "slot_18", "Macho Sub (-5)",   "F#2",      PadSection::Bongo, 54, -1, -1, 3,  0.8f, -0.18f, -5.0f, 0.85f, 0.18f, false, false, bongoHiOpenLayers },
                { 19, "slot_19", "Hembra Sub (-6)",  "G2",       PadSection::Bongo, 55, -1, -1, 4,  0.8f,  0.18f, -6.0f, 0.85f, 0.18f, false, false, bongoLoOpenLayers }
            };

        case KitPreset::SoloTimbales:
            return {
                { 0,  "slot_0",  "Macho 13\" Open",  "C1 / F3",  PadSection::Timbales, 36, 65, -1, 0,  1.0f, -0.25f,  0.0f, 1.00f, 0.24f, false, false, timbal13Layers },
                { 1,  "slot_1",  "Macho 13\" Rimshot","C#1",     PadSection::Timbales, 37, -1, -1, 0,  1.5f, -0.25f,  3.5f, 0.85f, 0.22f, false, true,  timbRimLayers },
                { 2,  "slot_2",  "Macho 13\" Muted", "D1",       PadSection::Timbales, 38, -1, -1, 0,  1.0f, -0.25f,  0.5f, 0.32f, 0.14f, false, false, timbal13Layers },
                { 3,  "slot_3",  "Macho 13\" Agudo", "D#1",      PadSection::Timbales, 39, -1, -1, 0,  1.0f, -0.25f,  3.0f, 0.95f, 0.24f, false, false, timbal13Layers },

                { 4,  "slot_4",  "Hembra 14\" Open", "E1 / F#3", PadSection::Timbales, 40, 66, -1, 0,  1.0f,  0.28f,  0.0f, 1.00f, 0.24f, false, false, timbal14Layers },
                { 5,  "slot_5",  "Hembra 14\" Rimshot","F1",     PadSection::Timbales, 41, -1, -1, 0,  1.5f,  0.28f,  0.0f, 0.85f, 0.22f, false, true,  timbRimLayers },
                { 6,  "slot_6",  "Hembra 14\" Muted","F#1",      PadSection::Timbales, 42, -1, -1, 0,  1.0f,  0.28f,  0.0f, 0.34f, 0.14f, false, false, timbal14Layers },
                { 7,  "slot_7",  "Hembra 14\" Grave","G1",       PadSection::Timbales, 43, -1, -1, 0,  1.0f,  0.28f, -3.0f, 1.00f, 0.24f, false, false, timbal14Layers },

                { 8,  "slot_8",  "Cascara 13\" (Shell)","G#1",   PadSection::Timbales, 44, -1, -1, 0,  2.0f, -0.20f,  4.5f, 0.55f, 0.16f, true,  false, cascaraLayers },
                { 9,  "slot_9",  "Cascara 14\" (Body)", "A1",    PadSection::Timbales, 45, -1, -1, 0,  2.0f,  0.22f,  1.5f, 0.58f, 0.16f, true,  false, cascaraLayers },
                { 10, "slot_10", "Aro / Rim Click",  "A#1",      PadSection::Timbales, 46, -1, -1, 0,  1.5f,  0.00f,  6.0f, 0.36f, 0.18f, false, true,  timbRimLayers },
                { 11, "slot_11", "Timbal Muff (-5)", "B1",       PadSection::Timbales, 47, -1, -1, 0,  1.0f,  0.28f, -5.0f, 0.45f, 0.16f, false, false, timbal14Layers },

                { 12, "slot_12", "Timbalita (+5)",   "C2",       PadSection::Timbales, 48, -1, -1, 0,  1.0f, -0.35f,  5.0f, 0.85f, 0.22f, false, false, timbal13Layers },
                { 13, "slot_13", "Macho Medio (+1.5)","C#2",     PadSection::Timbales, 49, -1, -1, 0,  1.0f, -0.15f,  1.5f, 0.95f, 0.22f, false, false, timbal13Layers },
                { 14, "slot_14", "Hembra Media (-1.5)","D2",     PadSection::Timbales, 50, -1, -1, 0,  1.0f,  0.18f, -1.5f, 0.98f, 0.24f, false, false, timbal14Layers },
                { 15, "slot_15", "Bombo Timbal (-8)","D#2",      PadSection::Timbales, 51, -1, -1, 0,  1.2f,  0.35f, -8.0f, 0.72f, 0.20f, false, false, timbal14Layers },

                { 16, "slot_16", "Cascara Accent",   "E2",       PadSection::Timbales, 52, -1, -1, 0,  2.2f,  0.00f,  6.0f, 0.48f, 0.16f, true,  false, cascaraLayers },
                { 17, "slot_17", "Rimshot High (+5)","F2",       PadSection::Timbales, 53, -1, -1, 0,  1.5f,  0.00f,  5.0f, 0.75f, 0.20f, false, true,  timbRimLayers },
                { 18, "slot_18", "Macho Dry",        "F#2",      PadSection::Timbales, 54, -1, -1, 0,  1.0f, -0.25f,  0.0f, 0.22f, 0.10f, false, false, timbal13Layers },
                { 19, "slot_19", "Hembra Dry",       "G2",       PadSection::Timbales, 55, -1, -1, 0,  1.0f,  0.28f,  0.0f, 0.24f, 0.10f, false, false, timbal14Layers }
            };

        case KitPreset::SoloCampanasYMenor:
            return {
                { 0,  "slot_0",  "Campana Mambo",    "C1 / G#2", PadSection::Campanas, 36, 56, -1, 0, -0.5f,  0.18f,  0.0f, 1.00f, 0.18f, false, false, campanaTimbalLayers },
                { 1,  "slot_1",  "Campana Mambo Mute","C#1",     PadSection::Campanas, 37, -1, -1, 0,  0.0f,  0.18f,  0.0f, 0.72f, 0.14f, false, false, campanaTimbalMuteLayers },
                { 2,  "slot_2",  "Mambo Bell High",  "D1",       PadSection::Campanas, 38, -1, -1, 0, -0.5f,  0.25f,  3.0f, 0.95f, 0.18f, false, false, campanaTimbalLayers },
                { 3,  "slot_3",  "Mambo Bell Low",   "D#1",      PadSection::Campanas, 39, -1, -1, 0, -0.5f,  0.10f, -3.0f, 1.00f, 0.18f, false, false, campanaTimbalLayers },

                { 4,  "slot_4",  "Campana Bongo",    "E1 / G3",  PadSection::Campanas, 40, 67, -1, 0,  0.0f, -0.18f,  0.0f, 1.00f, 0.18f, false, false, campanaBongoLayers },
                { 5,  "slot_5",  "Campana Bongo Mute","F1 / G#3",PadSection::Campanas, 41, 68, -1, 0,  0.5f, -0.18f,  0.0f, 0.65f, 0.14f, false, false, campanaBongoMuteLayers },
                { 6,  "slot_6",  "Cha-Cha Bell (+4)","F#1",      PadSection::Campanas, 42, -1, -1, 0,  0.0f, -0.10f,  4.0f, 0.90f, 0.18f, false, false, campanaBongoLayers },
                { 7,  "slot_7",  "Cencerro Grave",   "G1",       PadSection::Campanas, 43, -1, -1, 0,  0.0f, -0.25f, -4.0f, 1.00f, 0.18f, false, false, campanaBongoLayers },

                { 8,  "slot_8",  "Clave Salsa",      "G#1 / D#4",PadSection::Menor,    44, 75, -1, 0, -0.5f,  0.00f,  0.0f, 1.00f, 0.14f, false, false, claveLayers },
                { 9,  "slot_9",  "Clave Aguda (+3)", "A1",       PadSection::Menor,    45, -1, -1, 0, -0.5f,  0.05f,  3.0f, 1.00f, 0.14f, false, false, claveLayers },
                { 10, "slot_10", "Jam Block Hi",     "A#1 / E4", PadSection::Campanas, 46, 76, -1, 0, -0.5f, -0.15f,  0.0f, 1.00f, 0.16f, false, false, jamBlockHiLayers },
                { 11, "slot_11", "Jam Block Lo",     "B1 / F4",  PadSection::Campanas, 47, 77, -1, 0, -0.5f, -0.05f,  0.0f, 1.00f, 0.16f, false, false, jamBlockLoLayers },

                { 12, "slot_12", "Guiro Corto",      "C2 / C#4", PadSection::Menor,    48, 73, -1, 1, -1.0f, -0.22f,  0.0f, 1.00f, 0.14f, false, false, guiroFastLayers },
                { 13, "slot_13", "Guiro Largo",      "C#2 / D4", PadSection::Menor,    49, 74, -1, 1, -1.0f, -0.22f,  0.0f, 1.00f, 0.14f, false, false, guiroMedLayers },
                { 14, "slot_14", "Maraca Down",      "D2 / A#3", PadSection::Menor,    50, 70, -1, 0, -1.5f,  0.22f,  0.0f, 1.00f, 0.16f, false, false, shakerDownLayers },
                { 15, "slot_15", "Maraca Up",        "D#2 / A3", PadSection::Menor,    51, 69, -1, 0, -1.5f,  0.22f,  0.0f, 1.00f, 0.16f, false, false, shakerUpLayers },

                { 16, "slot_16", "Clave Grave (-3)", "E2",       PadSection::Menor,    52, -1, -1, 0, -0.5f, -0.05f, -3.0f, 1.00f, 0.14f, false, false, claveLayers },
                { 17, "slot_17", "Jam Block Mid",    "F2",       PadSection::Campanas, 53, -1, -1, 0, -0.5f,  0.12f, -2.0f, 1.00f, 0.16f, false, false, jamBlockHiLayers },
                { 18, "slot_18", "Guiro Agudo (+3)", "F#2",      PadSection::Menor,    54, -1, -1, 1, -1.0f, -0.22f,  3.0f, 0.90f, 0.14f, false, false, guiroFastLayers },
                { 19, "slot_19", "Maraca Suave",     "G2",       PadSection::Menor,    55, -1, -1, 0, -3.0f,  0.22f, -2.0f, 0.85f, 0.16f, false, false, shakerUpLayers }
            };

        case KitPreset::SalsaFullKit:
        default:
            return {
                // --- ROW 0: CONGAS (Quinto & Conga) ---
                { 0,  "slot_0",  "Quinto Open",      "C1 / D#3", PadSection::Congas,   36, 63, -1, 1,  0.5f, -0.35f,  0.0f, 1.00f, 0.20f, false, false, quintoOpenLayers },
                { 1,  "slot_1",  "Quinto Slap",      "C#1 / D3", PadSection::Congas,   37, 62, -1, 1,  1.5f, -0.35f,  1.0f, 0.72f, 0.16f, false, true,  quintoSlapLayers },
                { 2,  "slot_2",  "Conga Open",       "D1",       PadSection::Congas,   38, -1, -1, 2,  0.5f, -0.18f,  0.0f, 1.00f, 0.20f, false, false, congaOpenLayers },
                { 3,  "slot_3",  "Conga Mute",       "D#1",      PadSection::Congas,   39, -1, -1, 2,  1.0f, -0.18f,  0.5f, 0.65f, 0.14f, false, true,  congaMuteLayers },

                // --- ROW 1: TUMBA & BONGO ---
                { 4,  "slot_4",  "Tumba Open",       "E1 / E3",  PadSection::Congas,   40, 64, -1, 3,  1.0f, -0.45f,  0.0f, 1.00f, 0.22f, false, false, tumbaOpenLayers },
                { 5,  "slot_5",  "Tumba Mute",       "F1",       PadSection::Congas,   41, -1, -1, 3,  1.2f, -0.45f,  0.0f, 0.68f, 0.14f, false, false, tumbaMuteLayers },
                { 6,  "slot_6",  "Bongo Macho",      "F#1 / C3", PadSection::Bongo,    42, 60, -1, 4,  0.0f,  0.15f,  0.0f, 1.00f, 0.18f, false, false, bongoHiOpenLayers },
                { 7,  "slot_7",  "Bongo Hembra",     "G1 / C#3", PadSection::Bongo,    43, 61, -1, 5,  0.0f,  0.25f,  0.0f, 1.00f, 0.18f, false, false, bongoLoOpenLayers },

                // --- ROW 2: TIMBALES ---
                { 8,  "slot_8",  "Timbal Macho",     "G#1 / F3", PadSection::Timbales, 44, 65, -1, 0,  1.0f,  0.28f,  0.0f, 1.00f, 0.24f, false, false, timbal13Layers },
                { 9,  "slot_9",  "Timbal Hembra",    "A1 / F#3", PadSection::Timbales, 45, 66, -1, 0,  1.0f,  0.42f,  0.0f, 1.00f, 0.24f, false, false, timbal14Layers },
                { 10, "slot_10", "Timbal Rimshot",   "A#1",      PadSection::Timbales, 46, -1, -1, 0,  1.5f,  0.34f,  3.0f, 0.85f, 0.22f, false, true,  timbRimLayers },
                { 11, "slot_11", "Cascara",          "B1",       PadSection::Timbales, 47, -1, -1, 0,  2.0f,  0.38f,  4.0f, 0.55f, 0.16f, true,  false, cascaraLayers },

                // --- ROW 3: CAMPANAS & BASE ---
                { 12, "slot_12", "Campana Mambo",    "C2 / G#2", PadSection::Campanas, 48, 56, -1, 0, -1.0f,  0.18f,  0.0f, 1.00f, 0.18f, false, false, campanaTimbalLayers },
                { 13, "slot_13", "Campana Bongo",    "C#2 / G3", PadSection::Campanas, 49, 67, 68, 0,  0.0f, -0.10f,  0.0f, 1.00f, 0.18f, false, false, campanaBongoLayers },
                { 14, "slot_14", "Clave Salsa",      "D2 / D#4", PadSection::Menor,    50, 75, -1, 0, -1.0f,  0.00f,  0.0f, 1.00f, 0.14f, false, false, claveLayers },
                { 15, "slot_15", "Guiro Corto",      "D#2 / C#4",PadSection::Menor,    51, 73, -1, 6, -1.5f, -0.22f,  0.0f, 1.00f, 0.14f, false, false, guiroFastLayers },

                // --- EXTRA STRIP: PERCUSION MENOR GM ---
                { 16, "slot_16", "Guiro Largo",      "E2 / D4",  PadSection::Menor,    52, 74, -1, 6, -1.5f, -0.22f,  0.0f, 1.00f, 0.14f, false, false, guiroMedLayers },
                { 17, "slot_17", "Maracas",          "F2 / A#3", PadSection::Menor,    53, 70, 69, 0, -2.0f,  0.22f,  0.0f, 1.00f, 0.16f, false, false, shakerBothLayers },
                { 18, "slot_18", "Jam Block Hi",     "F#2 / E4", PadSection::Campanas, 54, 76, -1, 0, -1.0f, -0.15f,  0.0f, 1.00f, 0.16f, false, false, jamBlockHiLayers },
                { 19, "slot_19", "Jam Block Lo",     "G2 / F4",  PadSection::Campanas, 55, 77, -1, 0, -1.0f, -0.08f,  0.0f, 1.00f, 0.16f, false, false, jamBlockLoLayers }
            };
    }
}

inline std::vector<PadDef> getDefaultPadDefinitions()
{
    return getPresetPadDefinitions(KitPreset::SalsaFullKit);
}

} // namespace donkey
