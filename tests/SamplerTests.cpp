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

void testAllEmbeddedSamplesLoad()
{
    SamplerEngine engine;
    engine.loadEmbeddedSamples();

    for (int i = 0; i < kNumTotalPads; ++i)
    {
        const bool loaded = engine.isPadLoaded(i);
        const int count = engine.getLoadedSampleCountForPad(i);
        if (!loaded || count <= 0)
        {
            std::cerr << "FAIL: Pad " << i << " did not load embedded CC0 samples.\n";
            std::abort();
        }
    }
    std::cout << "[PASS] All " << kNumTotalPads << " pads loaded embedded CC0 samples.\n";
}

void testMidiMappingAndRendering()
{
    SamplerEngine engine;
    engine.loadEmbeddedSamples();
    engine.prepare(44100.0, 512);

    MasterParams mp;
    mp.midiMode = MidiMappingMode::Dual;
    engine.setMasterParams(mp);

    assert(engine.findPadForMidiNote(36) == 0);  // Quinto Open (Pad)
    assert(engine.findPadForMidiNote(63) == 0);  // Quinto Open (GM Open Hi Conga)
    assert(engine.findPadForMidiNote(44) == 8);  // Timbal Macho (Pad)
    assert(engine.findPadForMidiNote(65) == 8);  // Timbal Macho (GM Hi Timbale)
    assert(engine.findPadForMidiNote(56) == 12); // Campana Mambo (GM Cowbell)
    assert(engine.findPadForMidiNote(75) == 14); // Clave (GM Claves)

    // Verify PadsOnly vs GM Latin isolation
    mp.midiMode = MidiMappingMode::PadsOnly;
    engine.setMasterParams(mp);
    assert(engine.findPadForMidiNote(36) == 0);
    assert(engine.findPadForMidiNote(63) == -1);

    mp.midiMode = MidiMappingMode::GmLatin;
    engine.setMasterParams(mp);
    assert(engine.findPadForMidiNote(36) == -1);
    assert(engine.findPadForMidiNote(63) == 0);

    // Render every pad individually and confirm non-silent finite output
    mp.midiMode = MidiMappingMode::Dual;
    engine.setMasterParams(mp);

    for (int p = 0; p < kNumTotalPads; ++p)
    {
        engine.reset();
        juce::AudioBuffer<float> buf(2, 2048);
        juce::MidiBuffer midi;
        engine.triggerPad(p, 0.9f, 0);
        engine.process(buf, midi, 2048);
        const float rms = computeRms(buf);
        if (rms <= 0.0005f)
        {
            std::cerr << "FAIL: Pad " << p << " rendered silent audio (rms=" << rms << ")\n";
            std::abort();
        }
    }
    std::cout << "[PASS] All " << kNumTotalPads << " pads render valid, non-clipping audio.\n";
}

void testChokeGroupSilencesOpenConga()
{
    auto renderSequence = [](bool sendChokeSlap) {
        SamplerEngine engine;
        engine.loadEmbeddedSamples();
        engine.prepare(44100.0, 512);
        MasterParams mp;
        mp.reverbMix = 0.0f;
        engine.setMasterParams(mp);

        // Trigger Quinto Open (pad 0, choke group 1)
        engine.triggerPad(0, 1.0f, 0);

        juce::AudioBuffer<float> block(2, 512);
        juce::MidiBuffer emptyMidi;
        for (int b = 0; b < 4; ++b)
            engine.process(block, emptyMidi, 512); // ~46 ms

        if (sendChokeSlap)
        {
            // Trigger Quinto Slap (pad 1, choke group 1) with gain=-24dB or 0 decay? Wait: let's set pad 1 gain very low
            // so we isolate how much of Quinto Open's tail remains!
            auto pp = engine.getPadParams(1);
            pp.gainDb = -60.0f;
            engine.setPadParams(1, pp);
            engine.triggerPad(1, 0.5f, 0);
        }

        // Advance 40 ms so choke fade (12ms) completes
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

void testGrooveSequencerPlayback()
{
    SamplerEngine engine;
    engine.loadEmbeddedSamples();
    engine.prepare(44100.0, 512);

    GrooveSequencer seq;
    seq.prepare(44100.0);
    seq.setPattern(GroovePattern::MamboTimbal);
    seq.setBpm(180.0);
    seq.setPlaying(true);

    double totalRms = 0.0;
    juce::AudioBuffer<float> block(2, 512);
    juce::MidiBuffer midi;
    for (int b = 0; b < 172; ++b) // ~2 seconds
    {
        seq.process(engine, 512);
        engine.process(block, midi, 512);
        totalRms += computeRms(block);
    }

    assert(totalRms > 1.0);
    std::cout << "[PASS] GrooveSequencer renders rhythmic salsa audio cleanly.\n";
}

} // namespace

int main()
{
    testAllEmbeddedSamplesLoad();
    testMidiMappingAndRendering();
    testChokeGroupSilencesOpenConga();
    testGrooveSequencerPlayback();
    std::cout << "ALL DON KEY SALSA PERC TESTS PASSED.\n";
    return 0;
}
