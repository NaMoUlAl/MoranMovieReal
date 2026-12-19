#include "PluginProcessor.h"
#include "PluginEditor.h"

MoranMovieAudioProcessor::MoranMovieAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{}

bool MoranMovieAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& mainIn = layouts.getMainInputChannelSet();
    const auto& mainOut = layouts.getMainOutputChannelSet();
    return mainIn == mainOut && (mainOut == juce::AudioChannelSet::mono()
                              || mainOut == juce::AudioChannelSet::stereo());
}

void MoranMovieAudioProcessor::processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&)
{
    // MoranMovie is an audio-transparent insert: it does not alter Ableton's audio.
}

juce::AudioProcessorEditor* MoranMovieAudioProcessor::createEditor()
{
    return new MoranMovieAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MoranMovieAudioProcessor();
}
