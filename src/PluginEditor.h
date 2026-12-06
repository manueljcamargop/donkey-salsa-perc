#pragma once

#include "AboutPanel.h"
#include "PluginProcessor.h"
#include "SalsaLookAndFeel.h"
#include <juce_gui_basics/juce_gui_basics.h>
#include <array>
#include <memory>

namespace donkey
{

class SalsaPadComponent : public juce::Component
{
public:
    SalsaPadComponent(int padIdx, const PadDef& def);

    void paint(juce::Graphics& g) override;
    void mouseDown(const juce::MouseEvent& e) override;

    void setPadDefinition(const PadDef& def);
    void setSelected(bool shouldBeSelected);
    void triggerFlash(float intensity);
    void decayFlash();
    void setCustomSampleLabel(const juce::String& name);

    std::function<void(int padIndex, float velocity01)> onTriggered;

private:
    int padIndex = 0;
    PadDef padDef;
    bool selected = false;
    float flashLevel = 0.0f;
    juce::String customLabel;
};

class StereoMeterComponent : public juce::Component
{
public:
    void setLevels(float l, float r);
    void paint(juce::Graphics& g) override;

private:
    float levelL = 0.0f;
    float levelR = 0.0f;
};

class DonKeySalsaAudioProcessorEditor : public juce::AudioProcessorEditor,
                                        private juce::Timer
{
public:
    explicit DonKeySalsaAudioProcessorEditor(DonKeySalsaAudioProcessor&);
    ~DonKeySalsaAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void syncFromPresetRevision();
    void selectPad(int padIndex);
    void refreshInspectorInfo();
    void openCustomSampleChooser();

    struct RotaryKnob
    {
        juce::Slider slider;
        juce::Label label;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;

        void init(juce::Component& parent, const juce::String& title, juce::Colour accent);
        void layout(juce::Rectangle<int> area);
    };

    DonKeySalsaAudioProcessor& audioProcessor;
    SalsaLookAndFeel lookAndFeel;
    std::vector<PadDef> padDefs;
    uint32_t lastPresetRevision = 0;

    // Header controls
    juce::Image brandLogo;
    juce::Image studioBackground;
    juce::Label presetLabel;
    juce::ComboBox presetCombo;
    juce::TextButton grooveButton { "GROOVE" };
    juce::ComboBox grooveCombo;
    juce::Slider bpmSlider;
    juce::Label bpmLabel;
    juce::ComboBox midiModeCombo;
    juce::Label midiModeLabel;
    StereoMeterComponent outputMeter;
    juce::TextButton aboutButton { "Creditos" };

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> presetAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> grooveAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bpmAtt;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> midiModeAtt;

    // 20 Percussion Pads (16 main + 4 extra)
    std::array<std::unique_ptr<SalsaPadComponent>, kNumTotalPads> padComponents;
    int selectedPadIndex = 0;

    // Right sidebar: Pad Inspector
    juce::Label inspectorTitleLabel;
    juce::Label inspectorSubtitleLabel;
    RotaryKnob padTuneKnob;
    RotaryKnob padGainKnob;
    RotaryKnob padPanKnob;
    RotaryKnob padDecayKnob;
    RotaryKnob padReverbKnob;
    juce::TextButton loadWavButton { "Cargar WAV..." };
    juce::TextButton resetPadButton { "Original" };
    std::unique_ptr<juce::FileChooser> fileChooser;

    // Right sidebar: Master Bus
    juce::Label masterTitleLabel;
    RotaryKnob masterGainKnob;
    RotaryKnob masterPunchKnob;
    RotaryKnob masterToneKnob;
    RotaryKnob masterReverbMixKnob;
    RotaryKnob masterReverbSizeKnob;

    AboutPanel aboutPanel;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DonKeySalsaAudioProcessorEditor)
};

} // namespace donkey
