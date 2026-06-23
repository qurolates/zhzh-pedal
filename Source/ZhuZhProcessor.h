#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class ZhuZhDSPChannel
{
public:
    void prepare(double sampleRate);
    void reset();
    float processSample(float input);

    void setDrive(float v) { drive = v; }

private:
    float drive = 0.3f;
    double sampleRate = 44100.0;

    juce::dsp::IIR::Filter<float> hpfInput;
    juce::dsp::IIR::Filter<float> lpfInter;
    juce::dsp::IIR::Filter<float> lpfOutput;
    juce::dsp::IIR::Filter<float> hpfOutput;

    static inline float fastTanh(float x)
    {
        if (x > 3.0f) return 1.0f;
        if (x < -3.0f) return -1.0f;
        return x * (27.0f + x * x) / (27.0f + 9.0f * x * x);
    }

    static inline float compensateLevel(float d)
    {
        return 1.0f / (1.0f + d * 0.5f);
    }
};

//==============================================================================
class ZhuZhAudioProcessor : public juce::AudioProcessor
{
public:
    ZhuZhAudioProcessor();
    ~ZhuZhAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioParameterFloat* driveParam;

private:
    ZhuZhDSPChannel dspL, dspR;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ZhuZhAudioProcessor)
};
