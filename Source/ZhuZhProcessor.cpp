#include "ZhuZhProcessor.h"
#include "ZhuZhEditor.h"

//==============================================================================
void ZhuZhDSPChannel::prepare(double sr)
{
    sampleRate = sr;

    *hpfInput.coefficients = *juce::dsp::IIR::Coefficients<float>::makeHighPass(sampleRate, 5.0);
    *lpfInter.coefficients = *juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, 12000.0);
    *lpfOutput.coefficients = *juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, 7000.0);
    *hpfOutput.coefficients = *juce::dsp::IIR::Coefficients<float>::makeHighPass(sampleRate, 20.0);
    *lowMidCut.coefficients = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(sampleRate, 75.0, 0.7f, 0.4f);
}

void ZhuZhDSPChannel::reset()
{
    hpfInput.reset();
    lpfInter.reset();
    lpfOutput.reset();
    hpfOutput.reset();
    lowMidCut.reset();
}

float ZhuZhDSPChannel::processSample(float input)
{
    float x = input;

    // STAGE 1 — IC1 input amplifier
    x = hpfInput.processSample(x);
    float gain = 1.0f + drive * 50.0f;
    x *= gain;

    // INTER-STAGE — RC filter (noise suppression)
    x = lpfInter.processSample(x);

    // STAGE 2 — IC2 output amplifier (hard saturation)
    x = fastTanh(x);
    x = fastTanh(x * 1.8f);
    x = fastTanh(x * 1.3f);

    // OUTPUT — tone shaping and DC block
    x = lpfOutput.processSample(x);
    x = hpfOutput.processSample(x);
    x = lowMidCut.processSample(x);
    x *= 0.25f;

    return x;
}

//==============================================================================
ZhuZhAudioProcessor::ZhuZhAudioProcessor()
    : AudioProcessor (BusesProperties()
          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
          .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    driveParam = new juce::AudioParameterFloat(
        juce::ParameterID("drive", 1), "Drive",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.3f);
    addParameter(driveParam);
}

ZhuZhAudioProcessor::~ZhuZhAudioProcessor() {}

//==============================================================================
const juce::String ZhuZhAudioProcessor::getName() const { return JucePlugin_Name; }
bool ZhuZhAudioProcessor::acceptsMidi() const { return false; }
bool ZhuZhAudioProcessor::producesMidi() const { return false; }
bool ZhuZhAudioProcessor::isMidiEffect() const { return false; }
double ZhuZhAudioProcessor::getTailLengthSeconds() const { return 0.0; }
int ZhuZhAudioProcessor::getNumPrograms() { return 1; }
int ZhuZhAudioProcessor::getCurrentProgram() { return 0; }
void ZhuZhAudioProcessor::setCurrentProgram(int) {}
const juce::String ZhuZhAudioProcessor::getProgramName(int) { return {}; }
void ZhuZhAudioProcessor::changeProgramName(int, const juce::String&) {}

bool ZhuZhAudioProcessor::hasEditor() const { return true; }
juce::AudioProcessorEditor* ZhuZhAudioProcessor::createEditor()
{
    return new ZhuZhAudioProcessorEditor(*this);
}

bool ZhuZhAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
        && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainInputChannelSet() == layouts.getMainOutputChannelSet();
}

//==============================================================================
void ZhuZhAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);
    dspL.prepare(sampleRate);
    dspR.prepare(sampleRate);
    dspL.reset();
    dspR.reset();
}

void ZhuZhAudioProcessor::releaseResources() {}

void ZhuZhAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    float drive = driveParam->get();
    dspL.setDrive(drive);
    dspR.setDrive(drive);

    auto numSamples = buffer.getNumSamples();
    auto* chL = buffer.getWritePointer(0);
    auto* chR = buffer.getWritePointer(1);

    for (int i = 0; i < numSamples; ++i)
    {
        chL[i] = dspL.processSample(chL[i]);
        chR[i] = dspR.processSample(chR[i]);
    }
}

//==============================================================================
void ZhuZhAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    juce::MemoryOutputStream stream(destData, true);
    stream.writeFloat(driveParam->get());
}

void ZhuZhAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    juce::MemoryInputStream stream(data, static_cast<size_t>(sizeInBytes), false);
    driveParam->setValueNotifyingHost(driveParam->convertTo0to1(stream.readFloat()));
}
