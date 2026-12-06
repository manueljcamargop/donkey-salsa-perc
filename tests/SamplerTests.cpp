#include "../src/GrooveSequencer.h"
#include "../src/SamplerEngine.h"
#include <cassert>
#include <cmath>
#include <iostream>

using namespace donkey;

namespace
{

float computeRms(const juce::AudioBuffer<float>& buf)
{
    double sumSq = 0.0;
    const int n = buf.getNumSamples();
    const int chs = buf.getNumChannels();
    for (int c = 0; c < chs; ++c)
    {
        const float* p = buf.getReadPointer(c);
        for (int i = 0; i < n; ++i)
        {
            assert(std::isfinite(p[i]));
            assert(std::abs(p[i]) <= 1.01f);
            sumSq += static_cast<double>(p[i]) * static_cast<double>(p[i]);
        }
    }
    return static_cast<float>(std::sqrt(sumSq / std::max(1, n * chs)));
}

void testAllPresetsAndSamples()
{
    SamplerEngine engine;
    engine.loadEmbeddedSamples();
    engine.prepare(44100.0, 512);

    MasterParams mp;
    mp.midiMode = MidiMappingMode::Dual;
    engine.setMasterParams(mp);

    const auto presetNames = getPresetNames();
    for (int pIdx = 0; pIdx < kNumPresets; ++pIdx)
    {
        const auto preset = static_cast<KitPreset>(pIdx);
        engine.applyPreset(preset, true);

        const auto defs = engine.getPadDefinitions();
        assert(static_cast<int>(defs.size()) == kNumTotalPads);

        for (int i = 0; i < kNumTotalPads; ++i)
        {
            assert(engine.isPadLoaded(i));
            assert(engine.getLoadedSampleCountForPad(i) > 0);

            engine.reset();
            juce::AudioBuffer<float> buf(2, 2048);
            juce::MidiBuffer midi;
            engine.triggerPad(i, 0.9f, 0);
            engine.process(buf, midi, 2048);
            const float rms = computeRms(buf);
            if (rms <= 0.0005f)
            {
                std::cerr << "FAIL: Preset '" << presetNames[static_cast<size_t>(pIdx)]
                          << "' Pad " << i << " (" << defs[static_cast<size_t>(i)].displayName
                          << ") rendered silent audio (rms=" << rms << ")\n";
                std::abort();
            }
        }
    }

    std::cout << "[PASS] All " << kNumPresets << " presets x " << kNumTotalPads
              << " pads loaded CC0 samples and rendered valid audio.\n";
}

void testMidiMappingModes()
{
    SamplerEngine engine;
    engine.loadEmbeddedSamples();
    engine.applyPreset(KitPreset::SalsaFullKit, true);
    engine.prepare(44100.0, 512);

    MasterParams mp;
    mp.midiMode = MidiMappingMode::Dual;
    engine.setMasterParams(mp);

    assert(engine.findPadForMidiNote(36) == 0);
    assert(engine.findPadForMidiNote(63) == 0);
    assert(engine.findPadForMidiNote(44) == 8);
    assert(engine.findPadForMidiNote(65) == 8);
    assert(engine.findPadForMidiNote(56) == 12);
    assert(engine.findPadForMidiNote(75) == 14);

    mp.midiMode = MidiMappingMode::PadsOnly;
    engine.setMasterParams(mp);
    assert(engine.findPadForMidiNote(36) == 0);
    assert(engine.findPadForMidiNote(63) == -1);

    mp.midiMode = MidiMappingMode::GmLatin;
    engine.setMasterParams(mp);
    assert(engine.findPadForMidiNote(36) == -1);
    assert(engine.findPadForMidiNote(63) == 0);

    std::cout << "[PASS] MIDI mapping modes (Dual / PadsOnly / GmLatin) behave as expected.\n";
}

void testChokeGroupSilencesOpenConga()
{
    auto renderSequence = [](bool sendChokeSlap) {
        SamplerEngine engine;
        engine.loadEmbeddedSamples();
        engine.applyPreset(KitPreset::SoloCongas, true);
        engine.prepare(44100.0, 512);
        MasterParams mp;
        mp.reverbMix = 0.0f;
        engine.setMasterParams(mp);

        engine.triggerPad(0, 1.0f, 0); // Quinto Open (choke group 1)

        juce::AudioBuffer<float> block(2, 512);
        juce::MidiBuffer emptyMidi;
        for (int b = 0; b < 4; ++b)
            engine.process(block, emptyMidi, 512);

        if (sendChokeSlap)
        {
            auto pp = engine.getPadParams(1); // Quinto Slap (choke group 1)
            pp.gainDb = -60.0f;
            engine.setPadParams(1, pp);
            engine.triggerPad(1, 0.5f, 0);
        }

        for (int b = 0; b < 4; ++b)
            engine.process(block, emptyMidi, 512);

        return computeRms(block);
    };

    const float openTailRms = renderSequence(false);
    const float chokedTailRms = renderSequence(true);
    assert(openTailRms > 0.01f);
    assert(chokedTailRms < openTailRms * 0.1f);
    std::cout << "[PASS] Choke group silences open hit (openRms=" << openTailRms
              << ", chokedRms=" << chokedTailRms << ").\n";
}

void testGrooveSequencerAllPresets()
{
    SamplerEngine engine;
    engine.loadEmbeddedSamples();
    engine.prepare(44100.0, 512);

    GrooveSequencer seq;
    seq.prepare(44100.0);
    seq.setBpm(180.0);
    seq.setPlaying(true);

    for (int pIdx = 0; pIdx < kNumPresets; ++pIdx)
    {
        const auto preset = static_cast<KitPreset>(pIdx);
        engine.applyPreset(preset, true);
        seq.setKitPreset(preset);
        seq.reset();

        double totalRms = 0.0;
        juce::AudioBuffer<float> block(2, 512);
        juce::MidiBuffer midi;
        for (int b = 0; b < 90; ++b) // ~1 second
        {
            seq.process(engine, 512);
            engine.process(block, midi, 512);
            totalRms += computeRms(block);
        }
        assert(totalRms > 0.5);
    }

    std::cout << "[PASS] GrooveSequencer renders rhythmic grooves across all " << kNumPresets << " presets.\n";
}

} // namespace

int main()
{
    testAllPresetsAndSamples();
    testMidiMappingModes();
    testChokeGroupSilencesOpenConga();
    testGrooveSequencerAllPresets();
    std::cout << "ALL DON KEY SALSA PERC TESTS PASSED.\n";
    return 0;
}
