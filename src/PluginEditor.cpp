#include "PluginEditor.h"
#include "BinaryData.h"
#include <algorithm>

namespace donkey
{

//==============================================================================
SalsaPadComponent::SalsaPadComponent(int idx, const PadDef& def)
    : padIndex(idx), padDef(def)
{
    setRepaintsOnMouseActivity(true);
}

void SalsaPadComponent::setPadDefinition(const PadDef& def)
{
    padDef = def;
    repaint();
}

void SalsaPadComponent::setSelected(bool shouldBeSelected)
{
    if (selected != shouldBeSelected)
    {
        selected = shouldBeSelected;
        repaint();
    }
}

void SalsaPadComponent::triggerFlash(float intensity)
{
    flashLevel = std::max(flashLevel, juce::jlimit(0.25f, 1.0f, intensity));
    repaint();
}

void SalsaPadComponent::decayFlash()
{
    if (flashLevel > 0.01f)
    {
        flashLevel *= 0.72f;
        if (flashLevel < 0.02f)
            flashLevel = 0.0f;
        repaint();
    }
}

void SalsaPadComponent::setCustomSampleLabel(const juce::String& name)
{
    if (customLabel != name)
    {
        customLabel = name;
        repaint();
    }
}

void SalsaPadComponent::mouseDown(const juce::MouseEvent& e)
{
    const float yRatio = 1.0f - juce::jlimit(0.0f, 1.0f, static_cast<float>(e.y) / static_cast<float>(std::max(1, getHeight())));
    const float velocity = juce::jlimit(0.45f, 1.0f, 0.95f - yRatio * 0.42f);
    triggerFlash(velocity);

    if (onTriggered)
        onTriggered(padIndex, velocity);
}

void SalsaPadComponent::paint(juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat().reduced(2.0f);
    const auto accent = palette::getSectionColour(padDef.section);

    auto bg = isMouseOver() ? palette::panelElevated.brighter(0.10f) : palette::bgDark.brighter(0.05f);
    const float fillAlpha = isMouseOver() ? 0.66f : 0.52f;
    bg = bg.withAlpha(juce::jlimit(0.50f, 0.88f, fillAlpha + flashLevel * 0.34f));
    if (flashLevel > 0.01f)
        bg = bg.interpolatedWith(accent.withAlpha(0.86f), flashLevel * 0.52f);

    g.setColour(bg);
    g.fillRoundedRectangle(bounds, 8.0f);

    auto stripe = bounds.withHeight(4.0f).reduced(6.0f, 0.0f);
    g.setColour(accent.withAlpha(0.85f + 0.15f * flashLevel));
    g.fillRoundedRectangle(stripe, 2.0f);

    if (selected)
    {
        g.setColour(palette::brassGold);
        g.drawRoundedRectangle(bounds, 8.0f, 2.0f);
    }
    else
    {
        g.setColour(palette::borderSubtle.brighter(0.15f).interpolatedWith(accent, flashLevel * 0.8f).withAlpha(0.85f));
        g.drawRoundedRectangle(bounds, 8.0f, 1.2f);
    }

    const bool compact = getHeight() < 70;
    auto inner = bounds.reduced(8.0f, compact ? 5.0f : 8.0f);

    auto topRow = inner.removeFromTop(compact ? 14.0f : 16.0f);
    g.setColour(palette::textPrimary.withAlpha(0.68f));
    g.setFont(juce::Font(juce::FontOptions(compact ? 10.0f : 10.5f, juce::Font::bold)));
    g.drawText(padDef.noteLabel, topRow, juce::Justification::centredLeft, false);

    if (padDef.chokeGroup > 0)
    {
        g.setColour(accent.withAlpha(0.92f));
        g.drawText("M" + juce::String(padDef.chokeGroup), topRow, juce::Justification::centredRight, false);
    }

    g.setColour(palette::textPrimary);
    g.setFont(juce::Font(juce::FontOptions(compact ? 12.5f : 14.0f, juce::Font::bold)));
    g.drawFittedText(padDef.displayName, inner.toNearestInt(), juce::Justification::centredLeft, 2);

    if (customLabel.isNotEmpty() && !compact)
    {
        auto bot = inner.removeFromBottom(13.0f);
        g.setColour(palette::brassGold);
        g.setFont(juce::Font(juce::FontOptions(10.0f)));
        g.drawText("WAV: " + customLabel, bot, juce::Justification::centredLeft, true);
    }
}

//==============================================================================
void StereoMeterComponent::setLevels(float l, float r)
{
    levelL = juce::jlimit(0.0f, 1.0f, l);
    levelR = juce::jlimit(0.0f, 1.0f, r);
    repaint();
}

void StereoMeterComponent::paint(juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();
    g.setColour(palette::bgDark);
    g.fillRoundedRectangle(bounds, 4.0f);
    g.setColour(palette::borderSubtle);
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

    auto inner = bounds.reduced(3.0f);
    const float barH = (inner.getHeight() - 2.0f) * 0.5f;

    auto drawChannel = [&](juce::Rectangle<float> r, float lvl) {
        g.setColour(palette::panelBg);
        g.fillRoundedRectangle(r, 2.0f);
        const float w = r.getWidth() * std::sqrt(lvl);
        if (w > 1.0f)
        {
            juce::Colour c = lvl > 0.88f ? palette::salsaRed
                           : (lvl > 0.65f ? palette::brassGold : palette::menorTeal);
            g.setColour(c);
            g.fillRoundedRectangle(r.withWidth(w), 2.0f);
        }
    };

    drawChannel(inner.removeFromTop(barH), levelL);
    inner.removeFromTop(2.0f);
    drawChannel(inner.removeFromTop(barH), levelR);
}

//==============================================================================
void DonKeySalsaAudioProcessorEditor::RotaryKnob::init(juce::Component& parent,
                                                       const juce::String& title,
                                                       juce::Colour accent)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 58, 16);
    slider.setColour(juce::Slider::rotarySliderFillColourId, accent);
    parent.addAndMakeVisible(slider);

    label.setText(title, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, palette::textMuted);
    label.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    parent.addAndMakeVisible(label);
}

void DonKeySalsaAudioProcessorEditor::RotaryKnob::layout(juce::Rectangle<int> area)
{
    label.setBounds(area.removeFromTop(15));
    slider.setBounds(area);
}

//==============================================================================
DonKeySalsaAudioProcessorEditor::DonKeySalsaAudioProcessorEditor(DonKeySalsaAudioProcessor& p)
    : AudioProcessorEditor(&p),
      audioProcessor(p),
      padDefs(p.getSamplerEngine().getPadDefinitions()),
      lastPresetRevision(p.getPresetRevision())
{
    setLookAndFeel(&lookAndFeel);

    for (int i = 0; i < DonKeySamples::namedResourceListSize; ++i)
    {
        const juce::String origName(DonKeySamples::originalFilenames[i]);
        if (origName == "don-key-icon-256.png")
        {
            int sz = 0;
            if (const char* data = DonKeySamples::getNamedResource(DonKeySamples::namedResourceList[i], sz))
                brandLogo = juce::ImageCache::getFromMemory(data, static_cast<size_t>(sz));
        }
        else if (origName == "salsa-studio-bg.jpg")
        {
            int sz = 0;
            if (const char* data = DonKeySamples::getNamedResource(DonKeySamples::namedResourceList[i], sz))
                studioBackground = juce::ImageCache::getFromMemory(data, static_cast<size_t>(sz));
        }
    }

    // Preset selector
    presetLabel.setText("PRESET", juce::dontSendNotification);
    presetLabel.setColour(juce::Label::textColourId, palette::brassGold);
    presetLabel.setFont(juce::Font(juce::FontOptions(11.5f, juce::Font::bold)));
    addAndMakeVisible(presetLabel);

    juce::StringArray presetItems;
    for (const char* name : getPresetNames())
        presetItems.add(name);
    presetCombo.addItemList(presetItems, 1);
    presetCombo.setColour(juce::ComboBox::outlineColourId, palette::brassGold.withAlpha(0.65f));
    addAndMakeVisible(presetCombo);
    presetAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.getAPVTS(), "kit_preset", presetCombo);

    // Groove controls
    grooveButton.setClickingTogglesState(true);
    grooveButton.setToggleState(audioProcessor.isGroovePlaying(), juce::dontSendNotification);
    grooveButton.setColour(juce::TextButton::buttonOnColourId, palette::congaOrange);
    grooveButton.setColour(juce::TextButton::textColourOnId, palette::textPrimary);
    grooveButton.onClick = [this] {
        const bool play = grooveButton.getToggleState();
        audioProcessor.setGroovePlaying(play);
        grooveButton.setButtonText(play ? "STOP" : "GROOVE");
    };
    grooveButton.setButtonText(audioProcessor.isGroovePlaying() ? "STOP" : "GROOVE");
    addAndMakeVisible(grooveButton);

    grooveCombo.addItemList({ "Tumbao Clasico", "Mambo Timbal", "Son Montuno" }, 1);
    addAndMakeVisible(grooveCombo);
    grooveAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.getAPVTS(), "groove_pattern", grooveCombo);

    bpmSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    bpmSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 44, 20);
    addAndMakeVisible(bpmSlider);
    bpmAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.getAPVTS(), "groove_bpm", bpmSlider);

    bpmLabel.setText("BPM", juce::dontSendNotification);
    bpmLabel.setColour(juce::Label::textColourId, palette::textMuted);
    bpmLabel.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    addAndMakeVisible(bpmLabel);

    midiModeCombo.addItemList({ "Dual (Pads + GM)", "Pads (C1-G2)", "GM Latin" }, 1);
    addAndMakeVisible(midiModeCombo);
    midiModeAtt = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        audioProcessor.getAPVTS(), "midi_mode", midiModeCombo);

    midiModeLabel.setText("MIDI", juce::dontSendNotification);
    midiModeLabel.setColour(juce::Label::textColourId, palette::textMuted);
    midiModeLabel.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    addAndMakeVisible(midiModeLabel);

    addAndMakeVisible(outputMeter);

    aboutButton.onClick = [this] {
        aboutPanel.setBounds(getLocalBounds());
        aboutPanel.toFront(true);
        aboutPanel.setVisible(true);
    };
    addAndMakeVisible(aboutButton);

    // 20 Salsa Pads
    for (int i = 0; i < kNumTotalPads; ++i)
    {
        auto pad = std::make_unique<SalsaPadComponent>(i, padDefs[static_cast<size_t>(i)]);
        pad->onTriggered = [this](int idx, float vel) {
            audioProcessor.triggerPadFromUI(idx, vel);
            selectPad(idx);
        };
        addAndMakeVisible(*pad);
        padComponents[static_cast<size_t>(i)] = std::move(pad);
    }

    // Inspector section
    inspectorTitleLabel.setFont(juce::Font(juce::FontOptions(15.0f, juce::Font::bold)));
    inspectorTitleLabel.setColour(juce::Label::textColourId, palette::textPrimary);
    addAndMakeVisible(inspectorTitleLabel);

    inspectorSubtitleLabel.setFont(juce::Font(juce::FontOptions(11.5f)));
    inspectorSubtitleLabel.setColour(juce::Label::textColourId, palette::textMuted);
    addAndMakeVisible(inspectorSubtitleLabel);

    padTuneKnob.init(*this, "Afinacion (st)", palette::brassGold);
    padGainKnob.init(*this, "Nivel (dB)", palette::congaOrange);
    padPanKnob.init(*this, "Paneo", palette::menorTeal);
    padDecayKnob.init(*this, "Decay", palette::campanaAmber);
    padReverbKnob.init(*this, "Envio Rev", palette::salsaRed);

    loadWavButton.onClick = [this] { openCustomSampleChooser(); };
    addAndMakeVisible(loadWavButton);

    resetPadButton.onClick = [this] {
        audioProcessor.resetPadToDefault(selectedPadIndex);
        refreshInspectorInfo();
    };
    addAndMakeVisible(resetPadButton);

    // Master Bus section
    masterTitleLabel.setText("MASTER SALSA BUS", juce::dontSendNotification);
    masterTitleLabel.setFont(juce::Font(juce::FontOptions(13.0f, juce::Font::bold)));
    masterTitleLabel.setColour(juce::Label::textColourId, palette::brassGold);
    addAndMakeVisible(masterTitleLabel);

    masterGainKnob.init(*this, "Master", palette::brassGold);
    masterPunchKnob.init(*this, "Punch", palette::congaOrange);
    masterToneKnob.init(*this, "Brillo", palette::menorTeal);
    masterReverbMixKnob.init(*this, "Reverb", palette::campanaAmber);
    masterReverbSizeKnob.init(*this, "Sala", palette::salsaRed);

    auto& apvts = audioProcessor.getAPVTS();
    masterGainKnob.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, "master_gain", masterGainKnob.slider);
    masterPunchKnob.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, "punch", masterPunchKnob.slider);
    masterToneKnob.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, "tone", masterToneKnob.slider);
    masterReverbMixKnob.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, "reverb_mix", masterReverbMixKnob.slider);
    masterReverbSizeKnob.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, "reverb_size", masterReverbSizeKnob.slider);

    syncFromPresetRevision();
    selectPad(0);

    addChildComponent(aboutPanel);

    setResizable(true, true);
    setResizeLimits(860, 580, 1280, 860);
    setSize(980, 660);

    startTimerHz(30);
}

DonKeySalsaAudioProcessorEditor::~DonKeySalsaAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel(nullptr);
}

void DonKeySalsaAudioProcessorEditor::syncFromPresetRevision()
{
    lastPresetRevision = audioProcessor.getPresetRevision();
    padDefs = audioProcessor.getSamplerEngine().getPadDefinitions();

    const auto& engine = audioProcessor.getSamplerEngine();
    for (int i = 0; i < kNumTotalPads; ++i)
    {
        padComponents[static_cast<size_t>(i)]->setPadDefinition(padDefs[static_cast<size_t>(i)]);
        padComponents[static_cast<size_t>(i)]->setCustomSampleLabel(
            engine.hasCustomSample(i) ? engine.getCustomSampleName(i) : juce::String());
    }

    const bool isFullKit = (audioProcessor.getActivePresetIndex() == static_cast<int>(KitPreset::SalsaFullKit));
    grooveCombo.setEnabled(isFullKit);
    grooveCombo.setAlpha(isFullKit ? 1.0f : 0.45f);

    refreshInspectorInfo();
}

void DonKeySalsaAudioProcessorEditor::selectPad(int padIndex)
{
    selectedPadIndex = juce::jlimit(0, kNumTotalPads - 1, padIndex);
    for (int i = 0; i < kNumTotalPads; ++i)
        padComponents[static_cast<size_t>(i)]->setSelected(i == selectedPadIndex);

    padTuneKnob.attachment.reset();
    padGainKnob.attachment.reset();
    padPanKnob.attachment.reset();
    padDecayKnob.attachment.reset();
    padReverbKnob.attachment.reset();

    auto& apvts = audioProcessor.getAPVTS();
    padTuneKnob.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, DonKeySalsaAudioProcessor::getPadParamId(selectedPadIndex, "tune"), padTuneKnob.slider);
    padGainKnob.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, DonKeySalsaAudioProcessor::getPadParamId(selectedPadIndex, "gain"), padGainKnob.slider);
    padPanKnob.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, DonKeySalsaAudioProcessor::getPadParamId(selectedPadIndex, "pan"), padPanKnob.slider);
    padDecayKnob.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, DonKeySalsaAudioProcessor::getPadParamId(selectedPadIndex, "decay"), padDecayKnob.slider);
    padReverbKnob.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        apvts, DonKeySalsaAudioProcessor::getPadParamId(selectedPadIndex, "rev"), padReverbKnob.slider);

    refreshInspectorInfo();
}

void DonKeySalsaAudioProcessorEditor::refreshInspectorInfo()
{
    if (selectedPadIndex < 0 || selectedPadIndex >= static_cast<int>(padDefs.size()))
        return;

    const auto& def = padDefs[static_cast<size_t>(selectedPadIndex)];
    const auto& engine = audioProcessor.getSamplerEngine();

    inspectorTitleLabel.setText(def.displayName, juce::dontSendNotification);

    juce::String info = "Nota MIDI: " + juce::String(def.noteLabel);
    if (engine.hasCustomSample(selectedPadIndex))
    {
        info += "  |  Custom: " + engine.getCustomSampleName(selectedPadIndex);
        padComponents[static_cast<size_t>(selectedPadIndex)]->setCustomSampleLabel(
            engine.getCustomSampleName(selectedPadIndex));
    }
    else
    {
        const int count = engine.getLoadedSampleCountForPad(selectedPadIndex);
        info += "  |  " + juce::String(count) + " muestras CC0";
        padComponents[static_cast<size_t>(selectedPadIndex)]->setCustomSampleLabel({});
    }

    if (def.chokeGroup > 0)
        info += "  |  Mute Grp " + juce::String(def.chokeGroup);

    inspectorSubtitleLabel.setText(info, juce::dontSendNotification);
}

void DonKeySalsaAudioProcessorEditor::openCustomSampleChooser()
{
    fileChooser = std::make_unique<juce::FileChooser>(
        "Selecciona un sample WAV / AIFF / FLAC para " + juce::String(padDefs[static_cast<size_t>(selectedPadIndex)].displayName),
        juce::File {},
        "*.wav;*.aif;*.aiff;*.flac");

    const int targetPad = selectedPadIndex;
    fileChooser->launchAsync(juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                             [this, targetPad](const juce::FileChooser& fc) {
                                 const auto file = fc.getResult();
                                 if (file.existsAsFile())
                                 {
                                     juce::String err;
                                     if (audioProcessor.loadCustomSample(targetPad, file, err))
                                     {
                                         if (targetPad == selectedPadIndex)
                                             refreshInspectorInfo();
                                         else
                                             padComponents[static_cast<size_t>(targetPad)]->setCustomSampleLabel(
                                                 file.getFileNameWithoutExtension());
                                     }
                                 }
                             });
}

void DonKeySalsaAudioProcessorEditor::timerCallback()
{
    if (audioProcessor.getPresetRevision() != lastPresetRevision)
        syncFromPresetRevision();

    auto& engine = audioProcessor.getSamplerEngine();
    for (int i = 0; i < kNumTotalPads; ++i)
    {
        const float hit = engine.consumePadActivity(i);
        if (hit > 0.0f)
            padComponents[static_cast<size_t>(i)]->triggerFlash(hit);
        else
            padComponents[static_cast<size_t>(i)]->decayFlash();
    }

    outputMeter.setLevels(engine.getMasterPeakLeft(), engine.getMasterPeakRight());
}

void DonKeySalsaAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(palette::bgDark);

    const auto bounds = getLocalBounds();
    auto header = bounds.withHeight(86);

    // Studio salsa instruments background across the main workspace
    if (studioBackground.isValid())
    {
        auto bgArea = bounds.withTrimmedTop(header.getBottom()).withTrimmedBottom(24).toFloat();
        g.setOpacity(0.86f);
        g.drawImage(studioBackground, bgArea, juce::RectanglePlacement::fillDestination);
        g.setOpacity(1.0f);

        // Soft dark vignette so instruments glow warmly while pad & footer text stays crisp
        g.setColour(palette::bgDark.withAlpha(0.26f));
        g.fillRect(bgArea);

        juce::ColourGradient edgeFade(palette::bgDark.withAlpha(0.55f), 0.0f, bgArea.getY(),
                                      palette::bgDark.withAlpha(0.08f), 0.0f, bgArea.getCentreY(), false);
        g.setGradientFill(edgeFade);
        g.fillRect(bgArea.withHeight(44.0f));
    }

    juce::ColourGradient hdrGrad(palette::panelBg.brighter(0.06f).withAlpha(0.96f), 0.0f, 0.0f,
                                 palette::bgDark.withAlpha(0.96f), 0.0f, static_cast<float>(header.getBottom()), false);
    g.setGradientFill(hdrGrad);
    g.fillRect(header);
    g.setColour(palette::borderSubtle);
    g.drawLine(0.0f, static_cast<float>(header.getBottom()),
               static_cast<float>(getWidth()), static_cast<float>(header.getBottom()), 1.0f);

    // Official Don-Key burrito logo + Title + Author/Version
    if (brandLogo.isValid())
    {
        g.drawImage(brandLogo, juce::Rectangle<float>(14.0f, 10.0f, 44.0f, 44.0f),
                    juce::RectanglePlacement::centred);
    }

    g.setColour(palette::textPrimary);
    g.setFont(juce::Font(juce::FontOptions(19.5f, juce::Font::bold)));
    g.drawText("DON-KEY SALSA PERC", 66, 11, 240, 24, juce::Justification::centredLeft, false);

    g.setColour(palette::brassGold);
    g.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    g.drawText("by Manuel Camargo  •  v" + juce::String(JucePlugin_VersionString),
               66, 34, 240, 16, juce::Justification::centredLeft, false);

    // Right sidebar panel backgrounds (higher opacity for crisp knob readability)
    const int sidebarW = 296;
    auto sidebar = getLocalBounds().withTrimmedTop(92).withTrimmedBottom(26).removeFromRight(sidebarW).reduced(10, 4);
    const int inspectorH = static_cast<int>(sidebar.getHeight() * 0.56f);
    auto inspectorBox = sidebar.removeFromTop(inspectorH);
    sidebar.removeFromTop(8);
    auto masterBox = sidebar;

    auto drawPanel = [&](juce::Rectangle<int> area) {
        g.setColour(palette::panelBg.withAlpha(0.84f));
        g.fillRoundedRectangle(area.toFloat(), 10.0f);
        g.setColour(palette::borderSubtle);
        g.drawRoundedRectangle(area.toFloat(), 10.0f, 1.0f);
    };
    drawPanel(inspectorBox);
    drawPanel(masterBox);

    // Footer credit bar
    auto footer = getLocalBounds().removeFromBottom(24);
    g.setColour(palette::bgDark.withAlpha(0.88f));
    g.fillRect(footer);
    g.setColour(palette::textMuted.withAlpha(0.90f));
    g.setFont(juce::Font(juce::FontOptions(10.5f)));
    g.drawText("© 2026 Manuel Camargo  •  Don-Key Plugins  •  Open Source GPLv3  •  Muestras CC0 (VCSL & Virtuosity Drums)",
               footer.reduced(14, 0), juce::Justification::centredLeft, false);
}

void DonKeySalsaAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();

    // 2-row clean header (86 px)
    auto header = area.removeFromTop(86).reduced(12, 8);
    auto topRow = header.removeFromTop(38);
    header.removeFromTop(4);
    auto botRow = header;

    // Top row: Brand/Title on left, Preset + MIDI + Meter on right
    topRow.removeFromLeft(316);
    outputMeter.setBounds(topRow.removeFromRight(76).reduced(0, 6));
    topRow.removeFromRight(10);
    midiModeCombo.setBounds(topRow.removeFromRight(130).reduced(0, 5));
    midiModeLabel.setBounds(topRow.removeFromRight(34).reduced(0, 5));
    topRow.removeFromRight(12);

    presetLabel.setBounds(topRow.removeFromLeft(54).reduced(0, 5));
    presetCombo.setBounds(topRow.reduced(0, 5));

    // Second row: Groove audition bar + Creditos button on right
    aboutButton.setBounds(botRow.removeFromRight(84).reduced(0, 2));
    grooveButton.setBounds(botRow.removeFromLeft(82).reduced(0, 2));
    botRow.removeFromLeft(8);
    grooveCombo.setBounds(botRow.removeFromLeft(160).reduced(0, 2));
    botRow.removeFromLeft(12);
    bpmLabel.setBounds(botRow.removeFromLeft(32).reduced(0, 2));
    bpmSlider.setBounds(botRow.removeFromLeft(170).reduced(0, 2));

    // Footer
    area.removeFromBottom(24);

    // Right Sidebar
    const int sidebarW = 296;
    auto sidebar = area.removeFromRight(sidebarW).reduced(10, 8);

    const int inspectorH = static_cast<int>(sidebar.getHeight() * 0.56f);
    auto inspectorArea = sidebar.removeFromTop(inspectorH).reduced(12, 10);
    inspectorTitleLabel.setBounds(inspectorArea.removeFromTop(20));
    inspectorSubtitleLabel.setBounds(inspectorArea.removeFromTop(16));
    inspectorArea.removeFromTop(8);

    auto inspButtons = inspectorArea.removeFromBottom(26);
    loadWavButton.setBounds(inspButtons.removeFromLeft(inspButtons.getWidth() / 2 - 4));
    inspButtons.removeFromLeft(8);
    resetPadButton.setBounds(inspButtons);
    inspectorArea.removeFromBottom(6);

    auto inspRow1 = inspectorArea.removeFromTop(inspectorArea.getHeight() / 2);
    const int w3 = inspRow1.getWidth() / 3;
    padTuneKnob.layout(inspRow1.removeFromLeft(w3));
    padGainKnob.layout(inspRow1.removeFromLeft(w3));
    padPanKnob.layout(inspRow1);

    const int w2 = inspectorArea.getWidth() / 2;
    padDecayKnob.layout(inspectorArea.removeFromLeft(w2));
    padReverbKnob.layout(inspectorArea);

    sidebar.removeFromTop(8);
    auto masterArea = sidebar.reduced(12, 10);
    masterTitleLabel.setBounds(masterArea.removeFromTop(18));
    masterArea.removeFromTop(6);

    auto mastRow1 = masterArea.removeFromTop(masterArea.getHeight() / 2);
    const int mw3 = mastRow1.getWidth() / 3;
    masterGainKnob.layout(mastRow1.removeFromLeft(mw3));
    masterPunchKnob.layout(mastRow1.removeFromLeft(mw3));
    masterToneKnob.layout(mastRow1);

    const int mw2 = masterArea.getWidth() / 2;
    masterReverbMixKnob.layout(masterArea.removeFromLeft(mw2));
    masterReverbSizeKnob.layout(masterArea);

    // Main Pads Area (4x4 grid + 4 extra strip at bottom)
    auto padsArea = area.reduced(12, 8);
    auto extraStrip = padsArea.removeFromBottom(62);
    padsArea.removeFromBottom(8);

    const int cellW = padsArea.getWidth() / 4;
    const int cellH = padsArea.getHeight() / 4;
    for (int r = 0; r < 4; ++r)
    {
        for (int c = 0; c < 4; ++c)
        {
            const int idx = r * 4 + c;
            padComponents[static_cast<size_t>(idx)]->setBounds(
                padsArea.getX() + c * cellW,
                padsArea.getY() + r * cellH,
                cellW,
                cellH);
        }
    }

    const int extraW = extraStrip.getWidth() / 4;
    for (int c = 0; c < kNumExtraPads; ++c)
    {
        const int idx = kNumMainPads + c;
        padComponents[static_cast<size_t>(idx)]->setBounds(
            extraStrip.getX() + c * extraW,
            extraStrip.getY(),
            extraW,
            extraStrip.getHeight());
    }

    aboutPanel.setBounds(getLocalBounds());
}

} // namespace donkey
