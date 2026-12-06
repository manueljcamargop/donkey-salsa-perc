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
    static constexpr int kNumSteps = 32; // 2 bars of 16th-notes (8th-note salsa grid on even steps)

    GrooveSequencer();

    void prepare(double sampleRate);
    void reset();

    void setPlaying(bool shouldPlay);
    bool isPlaying() const { return playing; }

    void setPattern(GroovePattern pattern);
    GroovePattern getPattern() const { return currentPattern; }

    void setBpm(double bpm);
    double getBpm() const { return currentBpm; }

    // Advances the internal clock by numSamples and triggers hits on SamplerEngine
    // at exact sample offsets.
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
    double currentBpm = 178.0;

    int currentStep = 0;
    double samplesUntilNextStep = 0.0;

    std::array<std::vector<StepHit>, 3> patterns;
};

} // namespace donkey
