
#pragma once

#include <JuceHeader.h>

extern "C"
{
    #include <libavformat/avformat.h>
}

class MoranMovieVideoEngine final
{
public:
    MoranMovieVideoEngine();
    ~MoranMovieVideoEngine();

    bool openFile (const juce::File& file, juce::String& errorMessage);
    void close();

    bool isOpen() const;
    double getDurationSeconds() const;

    int getVideoWidth() const;
    int getVideoHeight() const;

private:
    AVFormatContext* formatContext = nullptr;

    int videoStreamIndex = -1;
    int audioStreamIndex = -1;

    double durationSeconds = 0.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MoranMovieVideoEngine)
};
