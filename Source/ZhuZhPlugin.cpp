#include "ZhuZhProcessor.h"

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ZhuZhAudioProcessor();
}
