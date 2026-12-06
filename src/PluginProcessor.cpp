#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace donkey
{

juce::String DonKeySalsaAudioProcessor::getPadParamId(const char* padId, const char* suffix)
{
    return juce::String("pad_") + padId + "_" + suffix;
}

juce::AudioProcessorValueTreeState::ParameterLayout DonKeySalsaAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // Master parameters
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("master_gain", 1), "Master Gain",
        juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("punch", 1), "Punch / Saturacion",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.25f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverb_mix", 1), "Room Reverb",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.22f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("reverb_size", 1), "Room Size",
        juce::NormalisableRange<float>(0.05f, 0.95f, 0.01f), 0.38f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("tone", 1), "Tone",
        juce::NormalisableRange<float>(-1.0f, 1.0f, 0.01f), 0.0f));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID("midi_mode", 1), "MIDI Mapping",
        juce::StringArray { "Dual (Pads + GM)", "Pads (C1-G2)", "GM Latin" }, 0));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID("groove_pattern", 1), "Groove Salsa",
        juce::StringArray { "Tumbao Clasico", "Mambo Timbal", "Son Montuno" }, 0));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("groove_bpm", 1), "Groove BPM",
        juce::NormalisableRange<float>(85.0f, 215.0f, 1.0f), 178.0f));

    // Per-pad parameters
    const auto defs = getDefaultPadDefinitions();
    for (const auto& def : defs)
    {
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(getPadParamId(def.id, "gain"), 1),
            juce::String(def.displayName) + " Gain",
            juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f), def.defaultGainDb));

        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(getPadParamId(def.id, "pan"), 1),
            juce::String(def.displayName) + " Pan",
            juce::NormalisableRange<float>(-1.0f, 1.0f, 0.01f), def.defaultPan));

        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(getPadParamId(def.id, "tune"), 1),
            juce::String(def.displayName) + " Tune",
            juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), def.defaultPitchSemitones));

        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(getPadParamId(def.id, "decay"), 1),
            juce::String(def.displayName) + " Decay",
            juce::NormalisableRange<float>(0.08f, 1.0f, 0.01f), def.defaultDecay));

        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID(getPadParamId(def.id, "rev"), 1),
            juce::String(def.displayName) + " Reverb",
            juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), def.defaultReverbSend));
    }

    return { params.begin(), params.end() };
}

DonKeySalsaAudioProcessor::DonKeySalsaAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "DON_KEY_SALSA_STATE", createParameterLayout()),
      padDefs(getDefaultPadDefinitions())
{
    samplerEngine.loadEmbeddedSamples();

    for (auto& trig : uiPadTriggers)
        trig.store(0.0f, std::memory_order_relaxed);

    masterGainPtr = apvts.getRawParameterValue("master_gain");
    punchPtr = apvts.getRawParameterValue("punch");
    reverbMixPtr = apvts.getRawParameterValue("reverb_mix");
    reverbSizePtr = apvts.getRawParameterValue("reverb_size");
    tonePtr = apvts.getRawParameterValue("tone");
    midiModePtr = apvts.getRawParameterValue("midi_mode");
    groovePatternPtr = apvts.getRawParameterValue("groove_pattern");
    grooveBpmPtr = apvts.getRawParameterValue("groove_bpm");

    for (size_t i = 0; i < padDefs.size() && i < static_cast<size_t>(kNumTotalPads); ++i)
    {
        const char* id = padDefs[i].id;
        padParamPtrs[i].gain = apvts.getRawParameterValue(getPadParamId(id, "gain"));
        padParamPtrs[i].pan = apvts.getRawParameterValue(getPadParamId(id, "pan"));
        padParamPtrs[i].tune = apvts.getRawParameterValue(getPadParamId(id, "tune"));
        padParamPtrs[i].decay = apvts.getRawParameterValue(getPadParamId(id, "decay"));
        padParamPtrs[i].rev = apvts.getRawParameterValue(getPadParamId(id, "rev"));
    }

    syncParametersToEngine();
}

void DonKeySalsaAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    samplerEngine.prepare(sampleRate, samplesPerBlock);
    grooveSequencer.prepare(sampleRate);
    syncParametersToEngine();
}

void DonKeySalsaAudioProcessor::releaseResources()
{
    samplerEngine.reset();
    grooveSequencer.reset();
}

bool DonKeySalsaAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto& mainOut = layouts.getMainOutputChannelSet();
    return mainOut == juce::AudioChannelSet::mono() || mainOut == juce::AudioChannelSet::stereo();
}

void DonKeySalsaAudioProcessor::syncParametersToEngine()
{
    MasterParams mp;
    mp.masterGainDb = masterGainPtr->load(std::memory_order_relaxed);
    mp.punch = punchPtr->load(std::memory_order_relaxed);
    mp.reverbMix = reverbMixPtr->load(std::memory_order_relaxed);
    mp.reverbSize = reverbSizePtr->load(std::memory_order_relaxed);
    mp.tone = tonePtr->load(std::memory_order_relaxed);
    mp.midiMode = static_cast<MidiMappingMode>(
        juce::jlimit(0, 2, static_cast<int>(std::round(midiModePtr->load(std::memory_order_relaxed)))));
    samplerEngine.setMasterParams(mp);

    for (int i = 0; i < kNumTotalPads; ++i)
    {
        const auto& ptrs = padParamPtrs[static_cast<size_t>(i)];
        PadParams pp;
        pp.gainDb = ptrs.gain->load(std::memory_order_relaxed);
        pp.pan = ptrs.pan->load(std::memory_order_relaxed);
        pp.tuneSemitones = ptrs.tune->load(std::memory_order_relaxed);
        pp.decay = ptrs.decay->load(std::memory_order_relaxed);
        pp.reverbSend = ptrs.rev->load(std::memory_order_relaxed);
        samplerEngine.setPadParams(i, pp);
    }

    const int patIdx = juce::jlimit(0, 2, static_cast<int>(std::round(groovePatternPtr->load(std::memory_order_relaxed))));
    grooveSequencer.setPattern(static_cast<GroovePattern>(patIdx));
    grooveSequencer.setBpm(static_cast<double>(grooveBpmPtr->load(std::memory_order_relaxed)));
    grooveSequencer.setPlaying(groovePlaying.load(std::memory_order_relaxed));
}

void DonKeySalsaAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    const int numSamples = buffer.getNumSamples();
    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear(ch, 0, numSamples);

    syncParametersToEngine();

    // Consume UI pad click triggers cleanly on the audio thread
    for (int i = 0; i < kNumTotalPads; ++i)
    {
        const float vel = uiPadTriggers[static_cast<size_t>(i)].exchange(0.0f, std::memory_order_relaxed);
        if (vel > 0.0f)
            samplerEngine.triggerPad(i, vel, 0);
    }

    grooveSequencer.process(samplerEngine, numSamples);
    samplerEngine.process(buffer, midiMessages, numSamples);
}

void DonKeySalsaAudioProcessor::triggerPadFromUI(int padIndex, float velocity01)
{
    if (padIndex < 0 || padIndex >= kNumTotalPads)
        return;
    uiPadTriggers[static_cast<size_t>(padIndex)].store(juce::jlimit(0.05f, 1.0f, velocity01),
                                                       std::memory_order_relaxed);
}

void DonKeySalsaAudioProcessor::setGroovePlaying(bool shouldPlay)
{
    groovePlaying.store(shouldPlay, std::memory_order_relaxed);
}

bool DonKeySalsaAudioProcessor::loadCustomSample(int padIndex, const juce::File& file, juce::String& errorOut)
{
    if (!samplerEngine.loadCustomSampleForPad(padIndex, file, errorOut))
        return false;
    customSamplePaths[static_cast<size_t>(padIndex)] = file.getFullPathName();
    return true;
}

void DonKeySalsaAudioProcessor::resetPadToDefault(int padIndex)
{
    if (padIndex < 0 || padIndex >= kNumTotalPads)
        return;
    samplerEngine.resetPadToDefaultSamples(padIndex);
    customSamplePaths[static_cast<size_t>(padIndex)].clear();

    const auto& def = padDefs[static_cast<size_t>(padIndex)];
    auto resetParam = [this](const juce::String& paramId, float defaultVal) {
        if (auto* param = apvts.getParameter(paramId))
            param->setValueNotifyingHost(param->convertTo0to1(defaultVal));
    };
    resetParam(getPadParamId(def.id, "gain"), def.defaultGainDb);
    resetParam(getPadParamId(def.id, "pan"), def.defaultPan);
    resetParam(getPadParamId(def.id, "tune"), def.defaultPitchSemitones);
    resetParam(getPadParamId(def.id, "decay"), def.defaultDecay);
    resetParam(getPadParamId(def.id, "rev"), def.defaultReverbSend);
}

void DonKeySalsaAudioProcessor::resetAllPadsToDefaults()
{
    for (int i = 0; i < kNumTotalPads; ++i)
        resetPadToDefault(i);
}

void DonKeySalsaAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    auto customNode = state.getOrCreateChildWithName("CustomSamples", nullptr);
    customNode.removeAllProperties(nullptr);
    for (int i = 0; i < kNumTotalPads; ++i)
    {
        const auto& path = customSamplePaths[static_cast<size_t>(i)];
        if (path.isNotEmpty())
            customNode.setProperty("pad_" + juce::String(i), path, nullptr);
    }

    if (auto xml = state.createXml())
        copyXmlToBinary(*xml, destData);
}

void DonKeySalsaAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState == nullptr || !xmlState->hasTagName(apvts.state.getType()))
        return;

    auto tree = juce::ValueTree::fromXml(*xmlState);
    apvts.replaceState(tree);

    auto customNode = tree.getChildWithName("CustomSamples");
    for (int i = 0; i < kNumTotalPads; ++i)
    {
        const juce::String path = customNode.isValid()
            ? customNode.getProperty("pad_" + juce::String(i), juce::String()).toString()
            : juce::String();

        if (path.isNotEmpty())
        {
            juce::File f(path);
            juce::String err;
            if (f.existsAsFile() && samplerEngine.loadCustomSampleForPad(i, f, err))
                customSamplePaths[static_cast<size_t>(i)] = path;
            else
                customSamplePaths[static_cast<size_t>(i)].clear();
        }
        else
        {
            samplerEngine.resetPadToDefaultSamples(i);
            customSamplePaths[static_cast<size_t>(i)].clear();
        }
    }
}

juce::AudioProcessorEditor* DonKeySalsaAudioProcessor::createEditor()
{
    return new DonKeySalsaAudioProcessorEditor(*this);
}

} // namespace donkey

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new donkey::DonKeySalsaAudioProcessor();
}
