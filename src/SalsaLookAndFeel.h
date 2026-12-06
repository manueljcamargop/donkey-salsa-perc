#pragma once

#include "PadDefinitions.h"
#include <juce_gui_basics/juce_gui_basics.h>

namespace donkey
{

namespace palette
{
    inline const juce::Colour bgDark        { 0xFF15110F };
    inline const juce::Colour panelBg       { 0xFF201A17 };
    inline const juce::Colour panelElevated { 0xFF29221E };
    inline const juce::Colour borderSubtle  { 0xFF3D322B };
    inline const juce::Colour textPrimary   { 0xFFF5ECE4 };
    inline const juce::Colour textMuted     { 0xFFA6988D };
    inline const juce::Colour brassGold     { 0xFFE5A93B };
    inline const juce::Colour salsaRed      { 0xFFD94A4A };
    inline const juce::Colour congaOrange   { 0xFFE06D3B };
    inline const juce::Colour campanaAmber  { 0xFFD9872C };
    inline const juce::Colour menorTeal     { 0xFF39A69E };

    inline juce::Colour getSectionColour(PadSection s)
    {
        switch (s)
        {
            case PadSection::Congas:   return congaOrange;
            case PadSection::Timbales: return brassGold;
            case PadSection::Campanas: return campanaAmber;
            case PadSection::Bongo:    return salsaRed;
            case PadSection::Menor:    return menorTeal;
        }
        return brassGold;
    }
} // namespace palette

class SalsaLookAndFeel : public juce::LookAndFeel_V4
{
public:
    SalsaLookAndFeel()
    {
        setColour(juce::ResizableWindow::backgroundColourId, palette::bgDark);
        setColour(juce::ComboBox::backgroundColourId, palette::panelElevated);
        setColour(juce::ComboBox::textColourId, palette::textPrimary);
        setColour(juce::ComboBox::outlineColourId, palette::borderSubtle);
        setColour(juce::ComboBox::arrowColourId, palette::brassGold);
        setColour(juce::PopupMenu::backgroundColourId, palette::panelBg);
        setColour(juce::PopupMenu::textColourId, palette::textPrimary);
        setColour(juce::PopupMenu::highlightedBackgroundColourId, palette::brassGold.withAlpha(0.25f));
        setColour(juce::TextButton::buttonColourId, palette::panelElevated);
        setColour(juce::TextButton::buttonOnColourId, palette::brassGold);
        setColour(juce::TextButton::textColourOffId, palette::textPrimary);
        setColour(juce::TextButton::textColourOnId, palette::bgDark);
        setColour(juce::Slider::textBoxTextColourId, palette::textPrimary);
        setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    }

    void drawRotarySlider(juce::Graphics& g,
                          int x, int y, int width, int height,
                          float sliderPosProportional,
                          float rotaryStartAngle,
                          float rotaryEndAngle,
                          juce::Slider& slider) override
    {
        const auto bounds = juce::Rectangle<float>(static_cast<float>(x), static_cast<float>(y),
                                                   static_cast<float>(width), static_cast<float>(height)).reduced(4.0f);
        const float radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.5f;
        const float cx = bounds.getCentreX();
        const float cy = bounds.getCentreY();
        const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        const auto accent = slider.findColour(juce::Slider::rotarySliderFillColourId).isTransparent()
            ? palette::brassGold
            : slider.findColour(juce::Slider::rotarySliderFillColourId);

        // Background arc
        juce::Path trackArc;
        trackArc.addCentredArc(cx, cy, radius - 2.0f, radius - 2.0f, 0.0f,
                               rotaryStartAngle, rotaryEndAngle, true);
        g.setColour(palette::borderSubtle);
        g.strokePath(trackArc, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // Active value arc
        juce::Path valueArc;
        valueArc.addCentredArc(cx, cy, radius - 2.0f, radius - 2.0f, 0.0f,
                               rotaryStartAngle, angle, true);
        g.setColour(accent);
        g.strokePath(valueArc, juce::PathStrokeType(3.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // Inner knob body
        const float innerR = radius * 0.68f;
        juce::ColourGradient grad(palette::panelElevated.brighter(0.14f), cx, cy - innerR,
                                  palette::bgDark, cx, cy + innerR, false);
        g.setGradientFill(grad);
        g.fillEllipse(cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f);

        g.setColour(palette::borderSubtle.brighter(0.2f));
        g.drawEllipse(cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f, 1.0f);

        // Pointer tick
        juce::Path pointer;
        pointer.addRoundedRectangle(-1.3f, -innerR + 2.5f, 2.6f, innerR * 0.48f, 1.0f);
        pointer.applyTransform(juce::AffineTransform::rotation(angle).translated(cx, cy));
        g.setColour(palette::textPrimary);
        g.fillPath(pointer);
    }
};

} // namespace donkey
