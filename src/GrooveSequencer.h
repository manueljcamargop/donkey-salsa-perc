#pragma once

#include "SamplerEngine.h"
#include <array>
#include <vector>

namespace donkey
{

enum class GroovePattern : int
{
    TumbaoClasico = 0,
    MamboTimbal = 1,
    SonMontuno = 2
};

class GrooveSequencer
{
public:
    static constexpr int kNumSteps = 32; // 2 bars of 16th-notes

    GrooveSequencer();

    void prepare(double sampleRate);
    void reset();

    void setPlaying(bool shouldPlay);
    bool isPlaying() const { return playing; }

    void setPattern(GroovePattern pattern);
    GroovePattern getPattern() const { return currentPattern; }

    void setKitPreset(KitPreset preset);

    void setBpm(double bpm);
    double getBpm() const { return currentBpm; }

    void process(SamplerEngine& engine, int numSamples);

private:
    struct StepHit
    {
        int step = 0;
        int padIndex = 0;
        float velocity = 0.8f;
    };

    void buildPatterns();

    double sampleRate = 44100.0;
    bool playing = false;
    GroovePattern currentPattern = GroovePattern::TumbaoClasico;
    KitPreset currentPreset = KitPreset::SalsaFullKit;
    double currentBpm = 178.0;

    int currentStep = 0;
    double samplesUntilNextStep = 0.0;

    // 3 full-kit patterns + 4 instrument-solo patterns
    std::array<std::vector<StepHit>, 3> fullKitPatterns;
    std::vector<StepHit> soloCongasPattern;
    std::vector<StepHit> soloBongoPattern;
    std::vector<StepHit> soloTimbalesPattern;
    std::vector<StepHit> soloCampanasPattern;
};

} // namespace donkey
