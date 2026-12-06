#pragma once

#include "GrooveSequencer.h"
#include "SamplerEngine.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <array>
#include <atomic>

namespace donkey
{

class DonKeySalsaAudioProcessor : public juce::AudioProcessor
{
public:
    DonKeySalsaAudioProcessor();
    ~DonKeySalsaAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    using juce::AudioProcessor::processBlock;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 2.5; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return "Salsa Clasica"; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getAPVTS() { return apvts; }
    SamplerEngine& getSamplerEngine() { return samplerEngine; }
    const SamplerEngine& getSamplerEngine() const { return samplerEngine; }

    void triggerPadFromUI(int padIndex, float velocity01);
    void setGroovePlaying(bool shouldPlay);
    bool isGroovePlaying() const { return groovePlaying.load(std::memory_order_relaxed); }

    bool loadCustomSample(int padIndex, const juce::File& file, juce::String& errorOut);
    void resetPadToDefault(int padIndex);
    void resetAllPadsToDefaults();

    static juce::String getPadParamId(const char* padId, const char* suffix);

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void syncParametersToEngine();

    juce::AudioProcessorValueTreeState apvts;
    SamplerEngine samplerEngine;
    GrooveSequencer grooveSequencer;

    std::vector<PadDef> padDefs;
    std::array<std::atomic<float>, kNumTotalPads> uiPadTriggers;
    std::array<juce::String, kNumTotalPads> customSamplePaths;
    std::atomic<bool> groovePlaying { false };

    struct CachedPadAtomicPtrs
    {
        std::atomic<float>* gain = nullptr;
        std::atomic<float>* pan = nullptr;
        std::atomic<float>* tune = nullptr;
        std::atomic<float>* decay = nullptr;
        std::atomic<float>* rev = nullptr;
    };

    std::array<CachedPadAtomicPtrs, kNumTotalPads> padParamPtrs;
    std::atomic<float>* masterGainPtr = nullptr;
    std::atomic<float>* punchPtr = nullptr;
    std::atomic<float>* reverbMixPtr = nullptr;
    std::atomic<float>* reverbSizePtr = nullptr;
    std::atomic<float>* tonePtr = nullptr;
    std::atomic<float>* midiModePtr = nullptr;
    std::atomic<float>* groovePatternPtr = nullptr;
    std::atomic<float>* grooveBpmPtr = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DonKeySalsaAudioProcessor)
};

} // namespace donkey
