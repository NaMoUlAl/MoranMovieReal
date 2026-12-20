#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "VideoEngine.h"

class MoranMovieAudioProcessorEditor final : public juce::AudioProcessorEditor,
                                             private juce::Timer
{
public:
    explicit MoranMovieAudioProcessorEditor (MoranMovieAudioProcessor&);
    ~MoranMovieAudioProcessorEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void chooseVideo();
    void updateTimeLabels();
    static juce::String formatTime (double seconds);
    void applyScaleChoice();

    MoranMovieAudioProcessor& processor;
    MoranMovieVideoEngine videoEngine;
    juce::TextButton openButton { "ABRIR VIDEO" }, playButton { "PLAY" }, stopButton { "STOP" }, muteButton { "AUDIO: ON" }, fullScreenButton { "PANTALLA COMPLETA" };
    juce::Slider positionSlider;
    juce::ComboBox scaleMenu;
    juce::Label titleLabel, currentTimeLabel, durationLabel, scaleLabel, statusLabel;
    juce::File currentFile;
    bool isSeeking = false;
    bool muted = false;
    bool pausedByUser = false;
    double pausedPosition = 0.0;
    bool fullScreen = false;
    std::unique_ptr<juce::DocumentWindow> fullScreenWindow;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MoranMovieAudioProcessorEditor)
};
