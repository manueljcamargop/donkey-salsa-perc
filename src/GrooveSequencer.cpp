#include "GrooveSequencer.h"
#include <algorithm>

namespace donkey
{

namespace
{
// Full Kit pad indices
constexpr int kQuintoSlap = 1;
constexpr int kCongaOpen = 2;
constexpr int kCongaMute = 3;
constexpr int kTumbaOpen = 4;
constexpr int kBongoMacho = 6;
constexpr int kBongoHembra = 7;
constexpr int kTimbalMacho = 8;
constexpr int kTimbalHembra = 9;
constexpr int kTimbalRim = 10;
constexpr int kCascara = 11;
constexpr int kCampanaTimbal = 12;
constexpr int kCampanaBongo = 13;
constexpr int kClave = 14;
constexpr int kGuiroCorto = 15;
constexpr int kMaracas = 17;
} // namespace

GrooveSequencer::GrooveSequencer()
{
    buildPatterns();
}

void GrooveSequencer::prepare(double newSampleRate)
{
    sampleRate = newSampleRate > 0.0 ? newSampleRate : 44100.0;
    reset();
}

void GrooveSequencer::reset()
{
    currentStep = 0;
    samplesUntilNextStep = 0.0;
}

void GrooveSequencer::setPlaying(bool shouldPlay)
{
    if (playing != shouldPlay)
    {
        playing = shouldPlay;
        if (playing)
        {
            currentStep = 0;
            samplesUntilNextStep = 0.0;
        }
    }
}

void GrooveSequencer::setPattern(GroovePattern pattern)
{
    currentPattern = pattern;
}

void GrooveSequencer::setKitPreset(KitPreset preset)
{
    currentPreset = preset;
}

void GrooveSequencer::setBpm(double bpm)
{
    currentBpm = std::clamp(bpm, 80.0, 220.0);
}

void GrooveSequencer::buildPatterns()
{
    auto addClave23 = [](std::vector<StepHit>& p, float vel) {
        for (int step : { 4, 8, 16, 22, 28 })
            p.push_back({ step, kClave, vel });
    };

    auto addFullKitTumbao = [](std::vector<StepHit>& p) {
        p.push_back({ 0,  kCongaMute,  0.42f });
        p.push_back({ 2,  kCongaMute,  0.55f });
        p.push_back({ 4,  kQuintoSlap, 0.92f });
        p.push_back({ 6,  kCongaMute,  0.48f });
        p.push_back({ 8,  kCongaMute,  0.45f });
        p.push_back({ 10, kCongaMute,  0.58f });
        p.push_back({ 12, kCongaOpen,  0.88f });
        p.push_back({ 14, kCongaOpen,  0.84f });

        p.push_back({ 16, kCongaMute,  0.42f });
        p.push_back({ 18, kCongaMute,  0.55f });
        p.push_back({ 20, kQuintoSlap, 0.94f });
        p.push_back({ 22, kCongaMute,  0.48f });
        p.push_back({ 24, kCongaMute,  0.45f });
        p.push_back({ 26, kCongaMute,  0.58f });
        p.push_back({ 28, kTumbaOpen,  0.90f });
        p.push_back({ 30, kTumbaOpen,  0.85f });
    };

    // 1. Tumbao Clasico
    {
        auto& p = fullKitPatterns[0];
        addClave23(p, 0.78f);
        addFullKitTumbao(p);
        for (int step : { 0, 4, 6, 10, 12, 16, 18, 22, 24, 28, 30 })
            p.push_back({ step, kCascara, (step % 4 == 0) ? 0.80f : 0.62f });
        for (int step = 0; step < 32; step += 2)
            p.push_back({ step, kMaracas, (step % 4 == 0) ? 0.65f : 0.42f });
    }

    // 2. Mambo Timbal
    {
        auto& p = fullKitPatterns[1];
        addClave23(p, 0.72f);
        addFullKitTumbao(p);
        for (int step : { 0, 4, 6, 8, 12, 14, 16, 20, 22, 24, 28, 30 })
            p.push_back({ step, kCampanaTimbal, (step % 4 == 0) ? 0.88f : 0.68f });
        p.push_back({ 14, kTimbalHembra, 0.86f });
        p.push_back({ 26, kTimbalRim,    0.85f });
        p.push_back({ 28, kTimbalMacho,  0.90f });
        p.push_back({ 30, kTimbalHembra, 0.88f });
    }

    // 3. Son Montuno
    {
        auto& p = fullKitPatterns[2];
        addClave23(p, 0.75f);
        addFullKitTumbao(p);
        for (int step : { 0, 4, 8, 12, 14, 16, 20, 24, 28, 30 })
            p.push_back({ step, kCampanaBongo, (step % 4 == 0) ? 0.85f : 0.65f });
        for (int step = 0; step < 32; step += 2)
        {
            const bool isHembra = (step % 8 == 6);
            p.push_back({ step, isHembra ? kBongoHembra : kBongoMacho, isHembra ? 0.86f : 0.56f });
        }
        for (int step : { 0, 4, 6, 8, 12, 14, 16, 20, 22, 24, 28, 30 })
            p.push_back({ step, kGuiroCorto, (step % 4 == 0) ? 0.70f : 0.45f });
    }

    // --- SOLO CONGAS PRESET GROOVE (using SoloCongas pad indices) ---
    // 0: Quinto Open, 1: Quinto Slap, 4: Conga Open, 5: Conga Hand Mute, 7: Conga Heel/Bass, 8: Tumba Open
    {
        auto& p = soloCongasPattern;
        p.push_back({ 0,  7, 0.52f }); // Heel/Bass
        p.push_back({ 2,  5, 0.62f }); // Hand Mute
        p.push_back({ 4,  1, 0.94f }); // Quinto Slap
        p.push_back({ 6,  5, 0.50f }); // Hand Mute
        p.push_back({ 8,  7, 0.54f }); // Heel/Bass
        p.push_back({ 10, 5, 0.64f }); // Hand Mute
        p.push_back({ 12, 4, 0.90f }); // Conga Open
        p.push_back({ 14, 4, 0.86f }); // Conga Open

        p.push_back({ 16, 7, 0.52f });
        p.push_back({ 18, 0, 0.78f }); // Quinto Open syncopation
        p.push_back({ 20, 1, 0.95f }); // Quinto Slap
        p.push_back({ 22, 5, 0.52f });
        p.push_back({ 24, 7, 0.55f });
        p.push_back({ 26, 2, 0.84f }); // Quinto High Slap
        p.push_back({ 28, 8, 0.92f }); // Tumba Open
        p.push_back({ 30, 8, 0.88f }); // Tumba Open
    }

    // --- SOLO BONGO PRESET GROOVE (Martillo + repique) ---
    // 0: Macho Open, 1: Macho Muted, 2: Macho Slap, 3: Macho Roll, 4: Hembra Open, 5: Hembra Muted
    {
        auto& p = soloBongoPattern;
        for (int bar = 0; bar < 2; ++bar)
        {
            const int o = bar * 16;
            p.push_back({ o + 0,  0, 0.78f }); // Macho Open
            p.push_back({ o + 2,  1, 0.54f }); // Macho Muted
            p.push_back({ o + 4,  2, 0.90f }); // Macho Slap
            p.push_back({ o + 6,  4, 0.88f }); // Hembra Open (martillo beat 2&)
            p.push_back({ o + 8,  0, 0.76f }); // Macho Open
            p.push_back({ o + 10, 1, 0.56f }); // Macho Muted
            p.push_back({ o + 12, 5, 0.68f }); // Hembra Muted
            if (bar == 0)
                p.push_back({ o + 14, 4, 0.84f }); // Hembra Open
            else
                p.push_back({ o + 14, 3, 0.88f }); // Macho Roll fill
        }
    }

    // --- SOLO TIMBALES PRESET GROOVE (Cascara 2-3 + Abanico) ---
    // 0: Macho 13 Open, 1: Macho Rim, 4: Hembra 14 Open, 5: Hembra Rim, 8: Cascara 13, 9: Cascara 14
    {
        auto& p = soloTimbalesPattern;
        for (int step : { 0, 4, 6, 10, 12, 16, 18, 22, 24, 28, 30 })
            p.push_back({ step, (step % 4 == 0) ? 8 : 9, (step % 4 == 0) ? 0.85f : 0.66f });
        p.push_back({ 14, 4, 0.84f }); // Hembra Open
        p.push_back({ 26, 1, 0.86f }); // Macho Rimshot
        p.push_back({ 28, 0, 0.90f }); // Macho Open
        p.push_back({ 30, 5, 0.88f }); // Hembra Rimshot
    }

    // --- SOLO CAMPANAS Y MENOR PRESET GROOVE ---
    // 0: Campana Mambo, 4: Campana Bongo, 8: Clave, 12: Guiro Corto, 14: Maraca Down, 15: Maraca Up
    {
        auto& p = soloCampanasPattern;
        for (int step : { 4, 8, 16, 22, 28 })
            p.push_back({ step, 8, 0.82f }); // Clave 2-3
        for (int step : { 0, 4, 6, 8, 12, 14, 16, 20, 22, 24, 28, 30 })
            p.push_back({ step, 0, (step % 4 == 0) ? 0.84f : 0.64f }); // Campana Mambo
        for (int step = 0; step < 32; step += 2)
            p.push_back({ step, (step % 4 == 0) ? 14 : 15, (step % 4 == 0) ? 0.64f : 0.44f }); // Maracas
        for (int step : { 0, 8, 16, 24 })
            p.push_back({ step, 12, 0.66f }); // Guiro
    }
}

void GrooveSequencer::process(SamplerEngine& engine, int numSamples)
{
    if (!playing || numSamples <= 0)
        return;

    const double samplesPerStep = (60.0 / currentBpm / 4.0) * sampleRate;

    const std::vector<StepHit>* patPtr = nullptr;
    switch (currentPreset)
    {
        case KitPreset::SoloCongas:         patPtr = &soloCongasPattern; break;
        case KitPreset::SoloBongo:          patPtr = &soloBongoPattern; break;
        case KitPreset::SoloTimbales:       patPtr = &soloTimbalesPattern; break;
        case KitPreset::SoloCampanasYMenor: patPtr = &soloCampanasPattern; break;
        case KitPreset::SalsaFullKit:
        default:
            patPtr = &fullKitPatterns[static_cast<size_t>(std::clamp(static_cast<int>(currentPattern), 0, 2))];
            break;
    }

    int cursor = 0;
    while (cursor < numSamples)
    {
        if (samplesUntilNextStep <= 0.0)
        {
            for (const auto& hit : *patPtr)
            {
                if (hit.step == currentStep)
                    engine.triggerPad(hit.padIndex, hit.velocity, cursor);
            }

            currentStep = (currentStep + 1) % kNumSteps;
            samplesUntilNextStep += samplesPerStep;
        }

        const int advance = std::min(numSamples - cursor,
                                     std::max(1, static_cast<int>(std::ceil(samplesUntilNextStep))));
        cursor += advance;
        samplesUntilNextStep -= static_cast<double>(advance);
    }
}

} // namespace donkey
