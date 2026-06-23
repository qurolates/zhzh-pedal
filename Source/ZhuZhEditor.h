#pragma once

#include "ZhuZhProcessor.h"

class ZhuZhAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    ZhuZhAudioProcessorEditor (ZhuZhAudioProcessor&);
    ~ZhuZhAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    ZhuZhAudioProcessor& audioProcessor;

    juce::Slider driveSlider;
    juce::Label driveLabel;

    std::unique_ptr<juce::SliderParameterAttachment> driveAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ZhuZhAudioProcessorEditor)
};
