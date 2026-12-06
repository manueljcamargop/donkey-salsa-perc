#include "GrooveSequencer.h"
#include <algorithm>

namespace donkey
{

namespace
{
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

void GrooveSequencer::setBpm(double bpm)
{
    currentBpm = std::clamp(bpm, 80.0, 220.0);
}

void GrooveSequencer::buildPatterns()
{
    // Helper to add standard 2-3 Son Clave (32-step grid = 2 bars of 4/4)
    auto addClave23 = [](std::vector<StepHit>& p, float vel) {
        for (int step : { 4, 8, 16, 22, 28 })
            p.push_back({ step, kClave, vel });
    };

    // Helper to add standard 2-bar Conga Tumbao (Marcha)
    auto addTumbao = [](std::vector<StepHit>& p) {
        // Bar 1
        p.push_back({ 0,  kCongaMute,  0.42f });
        p.push_back({ 2,  kCongaMute,  0.55f });
        p.push_back({ 4,  kQuintoSlap, 0.92f });
        p.push_back({ 6,  kCongaMute,  0.48f });
        p.push_back({ 8,  kCongaMute,  0.45f });
        p.push_back({ 10, kCongaMute,  0.58f });
        p.push_back({ 12, kCongaOpen,  0.88f });
        p.push_back({ 14, kCongaOpen,  0.84f });

        // Bar 2 (with Tumba on beat 4 & 4&)
        p.push_back({ 16, kCongaMute,  0.42f });
        p.push_back({ 18, kCongaMute,  0.55f });
        p.push_back({ 20, kQuintoSlap, 0.94f });
        p.push_back({ 22, kCongaMute,  0.48f });
        p.push_back({ 24, kCongaMute,  0.45f });
        p.push_back({ 26, kCongaMute,  0.58f });
        p.push_back({ 28, kTumbaOpen,  0.90f });
        p.push_back({ 30, kTumbaOpen,  0.85f });
    };

    // 1. Tumbao Clasico (Clave 2-3 + Conga Tumbao + Cascara + Maracas)
    {
        auto& p = patterns[0];
        addClave23(p, 0.78f);
        addTumbao(p);

        // Cascara 2-3
        for (int step : { 0, 4, 6, 10, 12, 16, 18, 22, 24, 28, 30 })
            p.push_back({ step, kCascara, (step % 4 == 0) ? 0.80f : 0.62f });

        // Maracas steady 8ths
        for (int step = 0; step < 32; step += 2)
            p.push_back({ step, kMaracas, (step % 4 == 0) ? 0.65f : 0.42f });
    }

    // 2. Mambo Timbal (Campana Timbal + Timbales fills + Tumbao)
    {
        auto& p = patterns[1];
        addClave23(p, 0.72f);
        addTumbao(p);

        // Mambo bell pattern
        for (int step : { 0, 4, 6, 8, 12, 14, 16, 20, 22, 24, 28, 30 })
            p.push_back({ step, kCampanaTimbal, (step % 4 == 0) ? 0.88f : 0.68f });

        // Timbal Hembra / Macho / Rim accents
        p.push_back({ 14, kTimbalHembra, 0.86f });
        p.push_back({ 26, kTimbalRim,    0.85f });
        p.push_back({ 28, kTimbalMacho,  0.90f });
        p.push_back({ 30, kTimbalHembra, 0.88f });
    }

    // 3. Son Montuno (Bongo Martillo + Campana Bongo + Guiro + Tumbao)
    {
        auto& p = patterns[2];
        addClave23(p, 0.75f);
        addTumbao(p);

        // Bongo bell (Campana de bongo)
        for (int step : { 0, 4, 8, 12, 14, 16, 20, 24, 28, 30 })
            p.push_back({ step, kCampanaBongo, (step % 4 == 0) ? 0.85f : 0.65f });

        // Bongo Martillo
        for (int step = 0; step < 32; step += 2)
        {
            const bool isHembra = (step % 8 == 6);
            p.push_back({ step, isHembra ? kBongoHembra : kBongoMacho, isHembra ? 0.86f : 0.56f });
        }

        // Guiro pulse
        for (int step : { 0, 4, 6, 8, 12, 14, 16, 20, 22, 24, 28, 30 })
            p.push_back({ step, kGuiroCorto, (step % 4 == 0) ? 0.70f : 0.45f });
    }
}

void GrooveSequencer::process(SamplerEngine& engine, int numSamples)
{
    if (!playing || numSamples <= 0)
        return;

    // 4 steps per quarter note (16th-note grid)
    const double samplesPerStep = (60.0 / currentBpm / 4.0) * sampleRate;
    const auto& pat = patterns[static_cast<size_t>(std::clamp(static_cast<int>(currentPattern), 0, 2))];

    int cursor = 0;
    while (cursor < numSamples)
    {
        if (samplesUntilNextStep <= 0.0)
        {
            for (const auto& hit : pat)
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
