#include "SamplerEngine.h"
#include "BinaryData.h"
#include <algorithm>
#include <cmath>
#include <unordered_map>

namespace donkey
{

namespace
{
constexpr float kPiOver4 = 0.78539816339f;

inline float dbToGain(float db)
{
    return std::pow(10.0f, db / 20.0f);
}

inline float softLimit(float x)
{
    // Smooth saturation ceiling around ~0.96 (-0.35 dBFS) while staying linear below ~0.7
    const float absX = std::abs(x);
    if (absX <= 0.7f)
        return x;
    const float sign = x >= 0.0f ? 1.0f : -1.0f;
    const float excess = absX - 0.7f;
    return sign * (0.7f + 0.28f * std::tanh(excess / 0.28f));
}
} // namespace

SamplerEngine::SamplerEngine()
{
    formatManager.registerBasicFormats();
    padDefs = getDefaultPadDefinitions();

    for (size_t i = 0; i < padDefs.size() && i < static_cast<size_t>(kNumTotalPads); ++i)
    {
        pads[i].def = padDefs[i];
        pads[i].params.gainDb = padDefs[i].defaultGainDb;
        pads[i].params.pan = padDefs[i].defaultPan;
        pads[i].params.tuneSemitones = padDefs[i].defaultPitchSemitones;
        pads[i].params.decay = padDefs[i].defaultDecay;
        pads[i].params.reverbSend = padDefs[i].defaultReverbSend;
    }

    for (auto& act : padActivities)
        act.store(0.0f, std::memory_order_relaxed);
}

SampleAssetPtr SamplerEngine::decodeWavMemory(const void* data, size_t sizeBytes, const juce::String& name)
{
    if (data == nullptr || sizeBytes == 0)
        return {};

    auto stream = std::make_unique<juce::MemoryInputStream>(data, sizeBytes, false);
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(std::move(stream)));
    if (reader == nullptr || reader->lengthInSamples <= 0)
        return {};

    const int numSamples = static_cast<int>(reader->lengthInSamples);
    const int srcChannels = static_cast<int>(reader->numChannels);

    juce::AudioBuffer<float> raw(srcChannels, numSamples);
    reader->read(&raw, 0, numSamples, 0, true, srcChannels > 1);

    auto asset = std::make_shared<SampleAsset>();
    asset->sampleRate = reader->sampleRate > 0.0 ? reader->sampleRate : 44100.0;
    asset->name = name;
    asset->buffer.setSize(2, numSamples);

    if (srcChannels == 1)
    {
        asset->buffer.copyFrom(0, 0, raw, 0, 0, numSamples);
        asset->buffer.copyFrom(1, 0, raw, 0, 0, numSamples);
    }
    else
    {
        asset->buffer.copyFrom(0, 0, raw, 0, 0, numSamples);
        asset->buffer.copyFrom(1, 0, raw, 1, 0, numSamples);
    }

    // Trim leading silence so rhythmic hits (guiro, maracas, cascara, rim) lock tightly to the grid
    const float peak = asset->buffer.getMagnitude(0, numSamples);
    if (peak > 1e-5f)
    {
        const float thresh = peak * 0.025f;
        int firstActive = 0;
        const float* ch0 = asset->buffer.getReadPointer(0);
        const float* ch1 = asset->buffer.getReadPointer(1);
        for (int i = 0; i < numSamples; ++i)
        {
            if (std::abs(ch0[i]) >= thresh || std::abs(ch1[i]) >= thresh)
            {
                firstActive = std::max(0, i - 16);
                break;
            }
        }
        if (firstActive > 16 && firstActive < numSamples - 64)
        {
            const int trimmedLen = numSamples - firstActive;
            juce::AudioBuffer<float> trimmed(2, trimmedLen);
            trimmed.copyFrom(0, 0, asset->buffer, 0, firstActive, trimmedLen);
            trimmed.copyFrom(1, 0, asset->buffer, 1, firstActive, trimmedLen);
            trimmed.applyGainRamp(0, std::min(16, trimmedLen), 0.0f, 1.0f);
            asset->buffer = std::move(trimmed);
        }
    }

    return asset;
}

SampleAssetPtr SamplerEngine::decodeAudioFile(const juce::File& file, juce::String& errorOut)
{
    if (!file.existsAsFile())
    {
        errorOut = "El archivo no existe.";
        return {};
    }

    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(file));
    if (reader == nullptr || reader->lengthInSamples <= 0)
    {
        errorOut = "Formato de audio no compatible o archivo vacio.";
        return {};
    }

    // Cap custom percussion hits at 12 seconds to keep memory predictable
    const int maxSamples = static_cast<int>(std::min<juce::int64>(
        reader->lengthInSamples,
        static_cast<juce::int64>(reader->sampleRate * 12.0)));
    const int srcChannels = static_cast<int>(reader->numChannels);

    juce::AudioBuffer<float> raw(srcChannels, maxSamples);
    reader->read(&raw, 0, maxSamples, 0, true, srcChannels > 1);

    auto asset = std::make_shared<SampleAsset>();
    asset->sampleRate = reader->sampleRate > 0.0 ? reader->sampleRate : 44100.0;
    asset->name = file.getFileNameWithoutExtension();
    asset->buffer.setSize(2, maxSamples);

    if (srcChannels == 1)
    {
        asset->buffer.copyFrom(0, 0, raw, 0, 0, maxSamples);
        asset->buffer.copyFrom(1, 0, raw, 0, 0, maxSamples);
    }
    else
    {
        asset->buffer.copyFrom(0, 0, raw, 0, 0, maxSamples);
        asset->buffer.copyFrom(1, 0, raw, 1, 0, maxSamples);
    }

    return asset;
}

void SamplerEngine::loadEmbeddedSamples()
{
    std::unordered_map<std::string, SampleAssetPtr> decodedCache;

    for (int i = 0; i < DonKeySamples::namedResourceListSize; ++i)
    {
        const char* origName = DonKeySamples::originalFilenames[i];
        const char* resName = DonKeySamples::namedResourceList[i];
        int dataSize = 0;
        const char* data = DonKeySamples::getNamedResource(resName, dataSize);
        if (data != nullptr && dataSize > 0)
        {
            auto asset = decodeWavMemory(data, static_cast<size_t>(dataSize), origName);
            if (asset)
                decodedCache[origName] = asset;
        }
    }

    const juce::SpinLock::ScopedLockType lock(sampleLock);
    for (int p = 0; p < kNumTotalPads; ++p)
    {
        auto& slot = pads[static_cast<size_t>(p)];
        slot.defaultLayers.clear();

        const int numLayers = static_cast<int>(slot.def.layers.size());
        for (int layerIdx = 0; layerIdx < numLayers; ++layerIdx)
        {
            const auto& layerDef = slot.def.layers[static_cast<size_t>(layerIdx)];
            const float targetPeak = (numLayers <= 1)
                ? 0.78f
                : (0.40f + 0.48f * (static_cast<float>(layerIdx) / static_cast<float>(numLayers - 1)));

            VelocityLayer vl;
            vl.minVelocity = layerDef.minVelocity;
            vl.maxVelocity = layerDef.maxVelocity;
            for (const char* fn : layerDef.filenames)
            {
                auto it = decodedCache.find(fn);
                if (it != decodedCache.end() && it->second != nullptr)
                {
                    auto normalized = std::make_shared<SampleAsset>(*it->second);
                    const float currentPeak = normalized->buffer.getMagnitude(0, normalized->buffer.getNumSamples());
                    if (currentPeak > 1e-5f)
                        normalized->buffer.applyGain(targetPeak / currentPeak);

                    retainedAssets.push_back(normalized);
                    vl.roundRobins.push_back(std::move(normalized));
                }
            }
            if (!vl.roundRobins.empty())
                slot.defaultLayers.push_back(std::move(vl));
        }

        if (!slot.usingCustomSample)
            slot.activeLayers = slot.defaultLayers;
    }
}

bool SamplerEngine::loadCustomSampleForPad(int padIndex, const juce::File& file, juce::String& errorOut)
{
    if (padIndex < 0 || padIndex >= kNumTotalPads)
    {
        errorOut = "Indice de pad invalido.";
        return false;
    }

    auto asset = decodeAudioFile(file, errorOut);
    if (!asset)
        return false;

    VelocityLayer customLayer;
    customLayer.minVelocity = 1;
    customLayer.maxVelocity = 127;
    customLayer.roundRobins.push_back(asset);

    const juce::SpinLock::ScopedLockType lock(sampleLock);
    retainedAssets.push_back(asset);
    auto& slot = pads[static_cast<size_t>(padIndex)];
    slot.activeLayers.clear();
    slot.activeLayers.push_back(std::move(customLayer));
    slot.usingCustomSample = true;
    slot.customSampleName = asset->name;
    slot.rrCursor = 0;
    return true;
}

bool SamplerEngine::resetPadToDefaultSamples(int padIndex)
{
    if (padIndex < 0 || padIndex >= kNumTotalPads)
        return false;

    const juce::SpinLock::ScopedLockType lock(sampleLock);
    auto& slot = pads[static_cast<size_t>(padIndex)];
    slot.activeLayers = slot.defaultLayers;
    slot.usingCustomSample = false;
    slot.customSampleName.clear();
    slot.rrCursor = 0;
    return true;
}

void SamplerEngine::prepare(double sampleRate, int maxBlockSize)
{
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;
    currentBlockSize = std::max(64, maxBlockSize);

    reverbBuffer.setSize(2, currentBlockSize);
    reverbBuffer.clear();

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = currentSampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(currentBlockSize);
    spec.numChannels = 2;

    reverb.prepare(spec);
    reverb.reset();

    toneLpL = 0.0f;
    toneLpR = 0.0f;
    reset();
}

void SamplerEngine::reset()
{
    for (auto& v : voices)
        v = Voice{};

    reverb.reset();
    reverbBuffer.clear();
    toneLpL = 0.0f;
    toneLpR = 0.0f;
}

void SamplerEngine::setPadParams(int padIndex, const PadParams& params)
{
    if (padIndex < 0 || padIndex >= kNumTotalPads)
        return;
    pads[static_cast<size_t>(padIndex)].params = params;
}

PadParams SamplerEngine::getPadParams(int padIndex) const
{
    if (padIndex < 0 || padIndex >= kNumTotalPads)
        return {};
    return pads[static_cast<size_t>(padIndex)].params;
}

void SamplerEngine::setMasterParams(const MasterParams& params)
{
    masterParams = params;
    reverbSpec.roomSize = juce::jlimit(0.05f, 0.95f, masterParams.reverbSize);
    reverbSpec.damping = 0.45f;
    reverbSpec.wetLevel = 1.0f;
    reverbSpec.dryLevel = 0.0f;
    reverbSpec.width = 0.85f;
    reverbSpec.freezeMode = 0.0f;
    reverb.setParameters(reverbSpec);
}

int SamplerEngine::findPadForMidiNote(int midiNote) const
{
    const auto mode = masterParams.midiMode;

    if (mode == MidiMappingMode::Dual || mode == MidiMappingMode::PadsOnly)
    {
        for (int i = 0; i < kNumTotalPads; ++i)
        {
            if (pads[static_cast<size_t>(i)].def.padMidiNote == midiNote)
                return i;
        }
    }

    if (mode == MidiMappingMode::Dual || mode == MidiMappingMode::GmLatin)
    {
        for (int i = 0; i < kNumTotalPads; ++i)
        {
            const auto& def = pads[static_cast<size_t>(i)].def;
            if (def.gmMidiNote == midiNote || def.gmAltMidiNote == midiNote)
                return i;
        }
    }

    return -1;
}

SampleAssetPtr SamplerEngine::selectSampleForPad(PadSlot& slot, int velocity127)
{
    if (slot.activeLayers.empty())
        return {};

    const VelocityLayer* chosen = &slot.activeLayers.front();
    for (const auto& layer : slot.activeLayers)
    {
        if (velocity127 >= layer.minVelocity && velocity127 <= layer.maxVelocity)
        {
            chosen = &layer;
            break;
        }
    }

    if (chosen->roundRobins.empty())
        return {};

    const int count = static_cast<int>(chosen->roundRobins.size());
    const int rrIdx = slot.rrCursor % count;
    slot.rrCursor = (slot.rrCursor + 1) % std::max(1, count * 16);
    return chosen->roundRobins[static_cast<size_t>(rrIdx)];
}

void SamplerEngine::triggerMidiNote(int midiNote, float velocity01, int sampleOffset)
{
    const int padIndex = findPadForMidiNote(midiNote);
    if (padIndex >= 0)
        triggerPad(padIndex, velocity01, sampleOffset);
}

void SamplerEngine::triggerPad(int padIndex, float velocity01, int sampleOffset)
{
    if (padIndex < 0 || padIndex >= kNumTotalPads)
        return;

    const float velClamped = juce::jlimit(0.01f, 1.0f, velocity01);
    const int velocity127 = juce::jlimit(1, 127, static_cast<int>(std::round(velClamped * 127.0f)));

    SampleAssetPtr chosenAsset;
    PadParams padP;
    PadDef defCopy;
    {
        const juce::SpinLock::ScopedTryLockType lock(sampleLock);
        if (!lock.isLocked())
            return;

        auto& slot = pads[static_cast<size_t>(padIndex)];
        chosenAsset = selectSampleForPad(slot, velocity127);
        padP = slot.params;
        defCopy = slot.def;
    }

    if (!chosenAsset || chosenAsset->buffer.getNumSamples() < 2)
        return;

    // Choke any active voice belonging to the same choke group (e.g., slap chokes open conga)
    if (defCopy.chokeGroup > 0)
    {
        const float chokeStep = 1.0f / static_cast<float>(std::max(16.0, currentSampleRate * 0.012));
        for (auto& v : voices)
        {
            if (v.active && v.chokeGroup == defCopy.chokeGroup)
            {
                v.choking = true;
                v.chokeFadeStep = chokeStep;
            }
        }
    }

    // Find a free voice or steal the oldest/quietest one
    Voice* targetVoice = nullptr;
    int oldestAge = -1;
    for (auto& v : voices)
    {
        if (!v.active)
        {
            targetVoice = &v;
            break;
        }
        if (v.ageSamples > oldestAge)
        {
            oldestAge = v.ageSamples;
            targetVoice = &v;
        }
    }

    if (targetVoice == nullptr)
        return;

    // Velocity curve: gentle musical response (0.28..1.0)
    const float velGain = 0.25f + 0.75f * std::pow(velClamped, 1.15f);
    const float totalGain = velGain * dbToGain(padP.gainDb);

    // Equal-power pan law
    const float pan01 = (juce::jlimit(-1.0f, 1.0f, padP.pan) + 1.0f) * 0.5f;
    const float angle = pan01 * (kPiOver4 * 2.0f);
    const float panL = std::cos(angle);
    const float panR = std::sin(angle);

    const double pitchRatio = std::pow(2.0, static_cast<double>(padP.tuneSemitones) / 12.0);
    const double srRatio = chosenAsset->sampleRate / currentSampleRate;

    // Decay multiplier after 18 ms transient hold
    const float decayClamped = juce::jlimit(0.08f, 1.0f, padP.decay);
    float decayPerSample = 1.0f;
    if (decayClamped < 0.995f)
    {
        // Map 0.08..0.995 to ~45ms..2.5s decay time constant
        const float decaySeconds = 0.045f + 2.45f * std::pow(decayClamped, 2.2f);
        decayPerSample = std::exp(-4.5f / static_cast<float>(decaySeconds * currentSampleRate));
    }

    *targetVoice = Voice{};
    targetVoice->active = true;
    targetVoice->padIndex = padIndex;
    targetVoice->chokeGroup = defCopy.chokeGroup;
    targetVoice->asset = std::move(chosenAsset);
    targetVoice->position = 0.0;
    targetVoice->increment = srRatio * pitchRatio;
    targetVoice->startDelaySamples = std::max(0, sampleOffset);
    targetVoice->gainL = totalGain * panL;
    targetVoice->gainR = totalGain * panR;
    targetVoice->reverbSend = juce::jlimit(0.0f, 1.0f, padP.reverbSend);
    targetVoice->envLevel = 1.0f;
    targetVoice->envDecayPerSample = decayPerSample;
    targetVoice->transientHoldSamples = static_cast<int>(currentSampleRate * 0.018);
    targetVoice->cascaraHpf = defCopy.applyCascaraFilter;
    targetVoice->slapBoost = defCopy.applySlapPresence;

    padActivities[static_cast<size_t>(padIndex)].store(velClamped, std::memory_order_relaxed);
}

void SamplerEngine::allNotesOff()
{
    const float chokeStep = 1.0f / static_cast<float>(std::max(16.0, currentSampleRate * 0.015));
    for (auto& v : voices)
    {
        if (v.active)
        {
            v.choking = true;
            v.chokeFadeStep = chokeStep;
        }
    }
}

void SamplerEngine::process(juce::AudioBuffer<float>& outputBuffer,
                            const juce::MidiBuffer& midiMessages,
                            int numSamples)
{
    outputBuffer.clear(0, numSamples);
    if (numSamples <= 0)
        return;

    for (const auto metadata : midiMessages)
    {
        const auto msg = metadata.getMessage();
        if (msg.isNoteOn())
        {
            const int offset = juce::jlimit(0, std::max(0, numSamples - 1), metadata.samplePosition);
            triggerMidiNote(msg.getNoteNumber(), msg.getFloatVelocity(), offset);
        }
        else if (msg.isAllNotesOff() || msg.isAllSoundOff())
        {
            allNotesOff();
        }
    }

    if (reverbBuffer.getNumSamples() < numSamples)
        reverbBuffer.setSize(2, numSamples, false, false, true);
    reverbBuffer.clear(0, numSamples);

    float* outL = outputBuffer.getWritePointer(0);
    float* outR = outputBuffer.getNumChannels() > 1 ? outputBuffer.getWritePointer(1) : nullptr;
    float* revL = reverbBuffer.getWritePointer(0);
    float* revR = reverbBuffer.getWritePointer(1);

    // 1-pole HPF coefficient for Cascara shell (~340 Hz)
    const float cascaraR = std::exp(-2.0f * 3.14159265f * 340.0f / static_cast<float>(currentSampleRate));

    for (auto& v : voices)
    {
        if (!v.active || !v.asset)
            continue;

        const int assetLen = v.asset->buffer.getNumSamples();
        const float* srcL = v.asset->buffer.getReadPointer(0);
        const float* srcR = v.asset->buffer.getReadPointer(1);

        for (int i = 0; i < numSamples; ++i)
        {
            if (v.startDelaySamples > 0)
            {
                --v.startDelaySamples;
                continue;
            }

            const int pos0 = static_cast<int>(v.position);
            if (pos0 >= assetLen - 1)
            {
                v.active = false;
                break;
            }

            const float frac = static_cast<float>(v.position - static_cast<double>(pos0));
            const int pos1 = pos0 + 1;

            float sL = srcL[pos0] + frac * (srcL[pos1] - srcL[pos0]);
            float sR = srcR[pos0] + frac * (srcR[pos1] - srcR[pos0]);

            if (v.cascaraHpf)
            {
                const float yL = sL - v.prevInL + cascaraR * v.hpfStateL;
                v.prevInL = sL;
                v.hpfStateL = yL;
                sL = yL * 1.15f;

                const float yR = sR - v.prevInR + cascaraR * v.hpfStateR;
                v.prevInR = sR;
                v.hpfStateR = yR;
                sR = yR * 1.15f;
            }
            else if (v.slapBoost && v.ageSamples < static_cast<int>(currentSampleRate * 0.035))
            {
                // Crisp transient snap on Conga/Quinto slaps
                const float diffL = sL - v.prevInL;
                const float diffR = sR - v.prevInR;
                v.prevInL = sL;
                v.prevInR = sR;
                sL += 0.22f * diffL;
                sR += 0.22f * diffR;
            }

            if (v.ageSamples >= v.transientHoldSamples)
                v.envLevel *= v.envDecayPerSample;

            if (v.choking)
            {
                v.chokeGain -= v.chokeFadeStep;
                if (v.chokeGain <= 0.0f)
                {
                    v.active = false;
                    break;
                }
            }

            const float env = v.envLevel * v.chokeGain;
            if (env < 0.00025f && v.ageSamples > v.transientHoldSamples)
            {
                v.active = false;
                break;
            }

            const float dryL = sL * v.gainL * env;
            const float dryR = sR * v.gainR * env;

            outL[i] += dryL;
            if (outR != nullptr)
                outR[i] += dryR;

            revL[i] += dryL * v.reverbSend;
            revR[i] += dryR * v.reverbSend;

            v.position += v.increment;
            ++v.ageSamples;
        }
    }

    // Room reverb processing
    if (masterParams.reverbMix > 0.001f)
    {
        juce::dsp::AudioBlock<float> revBlock(reverbBuffer.getArrayOfWritePointers(), 2, static_cast<size_t>(numSamples));
        juce::dsp::ProcessContextReplacing<float> revCtx(revBlock);
        reverb.process(revCtx);

        const float wetGain = masterParams.reverbMix * 0.85f;
        for (int i = 0; i < numSamples; ++i)
        {
            outL[i] += revL[i] * wetGain;
            if (outR != nullptr)
                outR[i] += revR[i] * wetGain;
        }
    }

    // Master Punch (analog warmth), Tone (1-pole tilt), Master Gain, and Soft Limiter
    const float masterGain = dbToGain(masterParams.masterGainDb);
    const float drive = 1.0f + masterParams.punch * 1.85f;
    const float driveNorm = 1.0f / std::tanh(drive);
    const float toneAmt = juce::jlimit(-1.0f, 1.0f, masterParams.tone);
    const float toneCoeff = std::exp(-2.0f * 3.14159265f * 1400.0f / static_cast<float>(currentSampleRate));

    float blockPeakL = 0.0f;
    float blockPeakR = 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        float l = outL[i];
        float r = outR != nullptr ? outR[i] : l;

        if (masterParams.punch > 0.005f)
        {
            const float satL = std::tanh(l * drive) * driveNorm;
            const float satR = std::tanh(r * drive) * driveNorm;
            l = l + masterParams.punch * (satL - l);
            r = r + masterParams.punch * (satR - r);
        }

        if (std::abs(toneAmt) > 0.01f)
        {
            toneLpL = toneCoeff * toneLpL + (1.0f - toneCoeff) * l;
            toneLpR = toneCoeff * toneLpR + (1.0f - toneCoeff) * r;
            const float hiL = l - toneLpL;
            const float hiR = r - toneLpR;
            // Positive tone boosts highs and slightly tightens lows; negative warms lows
            l = l + toneAmt * (0.45f * hiL - 0.25f * toneLpL);
            r = r + toneAmt * (0.45f * hiR - 0.25f * toneLpR);
        }

        l = softLimit(l * masterGain);
        r = softLimit(r * masterGain);

        outL[i] = l;
        if (outR != nullptr)
            outR[i] = r;

        blockPeakL = std::max(blockPeakL, std::abs(l));
        blockPeakR = std::max(blockPeakR, std::abs(r));
    }

    peakLeft.store(blockPeakL, std::memory_order_relaxed);
    peakRight.store(blockPeakR, std::memory_order_relaxed);
}

bool SamplerEngine::isPadLoaded(int padIndex) const
{
    if (padIndex < 0 || padIndex >= kNumTotalPads)
        return false;
    const juce::SpinLock::ScopedLockType lock(sampleLock);
    return !pads[static_cast<size_t>(padIndex)].activeLayers.empty();
}

int SamplerEngine::getLoadedSampleCountForPad(int padIndex) const
{
    if (padIndex < 0 || padIndex >= kNumTotalPads)
        return 0;
    const juce::SpinLock::ScopedLockType lock(sampleLock);
    int count = 0;
    for (const auto& layer : pads[static_cast<size_t>(padIndex)].activeLayers)
        count += static_cast<int>(layer.roundRobins.size());
    return count;
}

juce::String SamplerEngine::getCustomSampleName(int padIndex) const
{
    if (padIndex < 0 || padIndex >= kNumTotalPads)
        return {};
    const juce::SpinLock::ScopedLockType lock(sampleLock);
    return pads[static_cast<size_t>(padIndex)].customSampleName;
}

bool SamplerEngine::hasCustomSample(int padIndex) const
{
    if (padIndex < 0 || padIndex >= kNumTotalPads)
        return false;
    const juce::SpinLock::ScopedLockType lock(sampleLock);
    return pads[static_cast<size_t>(padIndex)].usingCustomSample;
}

float SamplerEngine::consumePadActivity(int padIndex)
{
    if (padIndex < 0 || padIndex >= kNumTotalPads)
        return 0.0f;
    return padActivities[static_cast<size_t>(padIndex)].exchange(0.0f, std::memory_order_relaxed);
}

} // namespace donkey
