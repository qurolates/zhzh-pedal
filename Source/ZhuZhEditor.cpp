#include "ZhuZhProcessor.h"
#include "ZhuZhEditor.h"
#include "BinaryData.h"

ZhuZhAudioProcessorEditor::ZhuZhAudioProcessorEditor (ZhuZhAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setSize (300, 400);

    driveSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    driveSlider.setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
    driveSlider.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFE85D2A));
    driveSlider.setColour (juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xFF555555));
    driveSlider.setColour (juce::Slider::thumbColourId, juce::Colours::white.withAlpha(0.9f));
    driveSlider.setColour (juce::Slider::backgroundColourId, juce::Colour(0xFF1A1A1A));
    addAndMakeVisible (driveSlider);

    driveAttachment = std::make_unique<juce::SliderParameterAttachment>
        (*audioProcessor.driveParam, driveSlider, nullptr);

    driveLabel.setText ("Drive", juce::dontSendNotification);
    driveLabel.setFont (juce::Font ("Arial", 14.0f, juce::Font::bold));
    driveLabel.setJustificationType (juce::Justification::centred);
    driveLabel.setColour (juce::Label::textColourId, juce::Colour(0xFFE0E0E0));
    driveLabel.setColour (juce::Label::backgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (driveLabel);
}

ZhuZhAudioProcessorEditor::~ZhuZhAudioProcessorEditor() {}

void ZhuZhAudioProcessorEditor::paint (juce::Graphics& g)
{
    auto bgImage = juce::ImageFileFormat::loadFrom (
        BinaryData::design_jpg, BinaryData::design_jpgSize);

    if (bgImage.isValid())
    {
        g.drawImage (bgImage, getLocalBounds().toFloat(),
                     juce::RectanglePlacement::stretchToFit);
    }
    else
    {
        g.fillAll (juce::Colour(0xFF1A1A1A));
    }
}

void ZhuZhAudioProcessorEditor::resized()
{
    int knobSize = 120;
    int labelH = 24;
    int centerX = (getWidth() - knobSize) / 2;
    int topY = (getHeight() - knobSize - labelH) / 2;

    driveLabel.setBounds (centerX, topY, knobSize, labelH);
    driveSlider.setBounds (centerX, topY + labelH + 8, knobSize, knobSize);
}
