
#include "PluginEditor.h"
#include <cmath>

namespace
{
    juce::Colour bg       { 0xff111318 };
    juce::Colour panel    { 0xff1b1f27 };
    juce::Colour accent   { 0xff8ca5ff };
    juce::Colour mutedTxt { 0xffaab2c0 };
}

MoranMovieAudioProcessorEditor::MoranMovieAudioProcessorEditor (MoranMovieAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (720, 520);
    setResizable (true, true);
    setResizeLimits (420, 340, 1800, 1300);

    titleLabel.setText ("MORANMOVIE", juce::dontSendNotification);
    titleLabel.setFont (juce::Font (22.0f, juce::Font::bold));
    titleLabel.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (titleLabel);

    for (auto* b : { &openButton, &playButton, &stopButton, &muteButton, &fullScreenButton })
    {
        b->setColour (juce::TextButton::buttonColourId, panel);
        b->setColour (juce::TextButton::textColourOffId, juce::Colours::white);
        addAndMakeVisible (*b);
    }

    openButton.onClick = [this] { chooseVideo(); };

    playButton.setEnabled (false);
    stopButton.setEnabled (false);
    muteButton.setEnabled (false);

    playButton.onClick = [this]
    {
        statusLabel.setText (
            "La reproducción FFmpeg todavía está en desarrollo.",
            juce::dontSendNotification);
    };

    stopButton.onClick = [this]
    {
        statusLabel.setText (
            "La reproducción FFmpeg todavía está en desarrollo.",
            juce::dontSendNotification);
    };

    muteButton.onClick = [this]
    {
        muted = ! muted;
        muteButton.setButtonText (muted ? "AUDIO: OFF" : "AUDIO: ON");
    };

    fullScreenButton.onClick = [this]
    {
        statusLabel.setText (
            "La pantalla completa independiente todavía está pendiente.",
            juce::dontSendNotification);
    };

    scaleLabel.setText ("ESCALA", juce::dontSendNotification);
    scaleLabel.setColour (juce::Label::textColourId, mutedTxt);
    addAndMakeVisible (scaleLabel);

    scaleMenu.addItem ("50%", 1);
    scaleMenu.addItem ("75%", 2);
    scaleMenu.addItem ("100%", 3);
    scaleMenu.addItem ("125%", 4);
    scaleMenu.addItem ("150%", 5);
    scaleMenu.addItem ("200%", 6);
    scaleMenu.addItem ("Ajustar a ventana", 7);
    scaleMenu.setSelectedId (3, juce::dontSendNotification);
    scaleMenu.onChange = [this] { applyScaleChoice(); };
    addAndMakeVisible (scaleMenu);

    currentTimeLabel.setText ("00:00:00", juce::dontSendNotification);
    durationLabel.setText ("DURACIÓN  00:00:00", juce::dontSendNotification);

    for (auto* l : { &currentTimeLabel, &durationLabel })
    {
        l->setColour (juce::Label::textColourId, juce::Colours::white);
        l->setFont (juce::Font (16.0f, juce::Font::bold));
        addAndMakeVisible (*l);
    }

    statusLabel.setText (
        "Abrí un archivo de video para comenzar.",
        juce::dontSendNotification);
    statusLabel.setColour (juce::Label::textColourId, mutedTxt);
    addAndMakeVisible (statusLabel);

    positionSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    positionSlider.setRange (0.0, 1.0, 0.001);
    positionSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    positionSlider.setColour (juce::Slider::thumbColourId, accent);
    positionSlider.setColour (juce::Slider::trackColourId, accent);
    positionSlider.setEnabled (false);
    addAndMakeVisible (positionSlider);

    startTimerHz (10);
}

MoranMovieAudioProcessorEditor::~MoranMovieAudioProcessorEditor()
{
    stopTimer();
}

void MoranMovieAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (bg);

    g.setColour (panel);
    g.fillRoundedRectangle (
        getLocalBounds().toFloat().reduced (10.0f), 12.0f);

    g.setColour (accent);
    g.fillRoundedRectangle (
        juce::Rectangle<float> (20.0f, 58.0f, 4.0f, 28.0f), 2.0f);

    auto videoArea = getLocalBounds().reduced (20);
    videoArea.removeFromTop (48);
    videoArea.removeFromBottom (156);
    videoArea.removeFromBottom (40);

    g.setColour (juce::Colour (0xff090b0f));
    g.fillRoundedRectangle (videoArea.toFloat(), 6.0f);

    g.setColour (mutedTxt);
    g.setFont (juce::Font (15.0f));
    g.drawFittedText (
        "MORANMOVIE  |  MOTOR FFmpeg",
        videoArea,
        juce::Justification::centred,
        1);
}

void MoranMovieAudioProcessorEditor::resized()
{
    auto r = getLocalBounds().reduced (20);

    auto header = r.removeFromTop (38);
    titleLabel.setBounds (header.removeFromLeft (240));
    openButton.setBounds (header.removeFromRight (130));

    r.removeFromTop (10);

    auto footer = r.removeFromBottom (116);

    auto timeRow = footer.removeFromTop (25);
    currentTimeLabel.setBounds (timeRow.removeFromLeft (130));
    durationLabel.setBounds (timeRow.removeFromRight (190));

    positionSlider.setBounds (footer.removeFromTop (22).reduced (0, 2));

    footer.removeFromTop (7);

    auto controls = footer.removeFromTop (32);
    playButton.setBounds (controls.removeFromLeft (76));
    controls.removeFromLeft (8);
    stopButton.setBounds (controls.removeFromLeft (76));
    controls.removeFromLeft (8);
    muteButton.setBounds (controls.removeFromLeft (100));
    controls.removeFromLeft (8);
    fullScreenButton.setBounds (controls.removeFromLeft (165));

    footer.removeFromTop (4);
    statusLabel.setBounds (footer);

    r.removeFromTop (2);

    auto scaleRow = r.removeFromBottom (30);
    scaleLabel.setBounds (scaleRow.removeFromLeft (65));
    scaleMenu.setBounds (scaleRow.removeFromLeft (180));
}

void MoranMovieAudioProcessorEditor::chooseVideo()
{
    auto chooser = std::make_shared<juce::FileChooser> (
        "Elegir video",
        juce::File{},
        "*.mp4;*.mov;*.avi;*.mkv;*.wmv;*.webm;*.m4v;*.mpg;*.mpeg;*.3gp;*.mxf");

    juce::Component::SafePointer<MoranMovieAudioProcessorEditor> safeThis (this);

    chooser->launchAsync (
        juce::FileBrowserComponent::openMode
        | juce::FileBrowserComponent::canSelectFiles,

        [safeThis, chooser] (const juce::FileChooser& fc)
        {
            if (safeThis == nullptr)
                return;

            auto file = fc.getResult();

            if (file.existsAsFile())
            {
                safeThis->currentFile = file;

                safeThis->statusLabel.setText (
                    "Archivo seleccionado: "
                    + safeThis->currentFile.getFileName()
                    + ". La integración de FFmpeg continúa en desarrollo.",
                    juce::dontSendNotification);
            }
        });
}

juce::String MoranMovieAudioProcessorEditor::formatTime (double seconds)
{
    if (! std::isfinite (seconds) || seconds < 0.0)
        seconds = 0.0;

    const auto total = static_cast<int64_t> (seconds);
    const auto h = total / 3600;
    const auto m = (total / 60) % 60;
    const auto s = total % 60;

    return juce::String::formatted (
        "%02lld:%02lld:%02lld",
        (long long) h,
        (long long) m,
        (long long) s);
}

void MoranMovieAudioProcessorEditor::timerCallback()
{
    updateTimeLabels();
}

void MoranMovieAudioProcessorEditor::updateTimeLabels()
{
    currentTimeLabel.setText (
        formatTime (0.0),
        juce::dontSendNotification);

    durationLabel.setText (
        "DURACIÓN  " + formatTime (0.0),
        juce::dontSendNotification);
}

void MoranMovieAudioProcessorEditor::applyScaleChoice()
{
    const int id = scaleMenu.getSelectedId();

    const double factor =
        id == 1 ? 0.50 :
        id == 2 ? 0.75 :
        id == 3 ? 1.0 :
        id == 4 ? 1.25 :
        id == 5 ? 1.50 :
        id == 6 ? 2.0 : 1.0;

    if (id == 7)
    {
        setSize (720, 520);
        return;
    }

    setSize (
        juce::jlimit (420, 1800, juce::roundToInt (720 * factor)),
        juce::jlimit (340, 1300, juce::roundToInt (520 * factor)));
}
