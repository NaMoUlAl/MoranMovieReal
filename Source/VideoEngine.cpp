
#include "VideoEngine.h"

extern "C"
{
    #include <libavutil/error.h>
    #include <libavutil/mathematics.h>
}

MoranMovieVideoEngine::MoranMovieVideoEngine() = default;

MoranMovieVideoEngine::~MoranMovieVideoEngine()
{
    close();
}

bool MoranMovieVideoEngine::openFile (const juce::File& file,
                                      juce::String& errorMessage)
{
    close();

    if (! file.existsAsFile())
    {
        errorMessage = "El archivo no existe.";
        return false;
    }

    const auto path = file.getFullPathName();
    const auto* filename = path.toRawUTF8();

    int result = avformat_open_input (&formatContext, filename, nullptr, nullptr);

    if (result < 0)
    {
        char errorBuffer[AV_ERROR_MAX_STRING_SIZE] {};
        av_strerror (result, errorBuffer, sizeof (errorBuffer));

        errorMessage = "FFmpeg no pudo abrir el archivo: "
                     + juce::String (errorBuffer);
        close();
        return false;
    }

    result = avformat_find_stream_info (formatContext, nullptr);

    if (result < 0)
    {
        errorMessage = "No se pudo leer la información del video.";
        close();
        return false;
    }

    videoStreamIndex = av_find_best_stream (
        formatContext, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);

    if (videoStreamIndex < 0)
    {
        errorMessage = "El archivo no contiene una pista de video compatible.";
        close();
        return false;
    }

    audioStreamIndex = av_find_best_stream (
        formatContext, AVMEDIA_TYPE_AUDIO, -1, -1, nullptr, 0);

    if (formatContext->duration != AV_NOPTS_VALUE)
        durationSeconds = static_cast<double> (formatContext->duration)
                        / AV_TIME_BASE;
    else
    {
        const auto* stream = formatContext->streams[videoStreamIndex];

        durationSeconds = stream->duration == AV_NOPTS_VALUE
                        ? 0.0
                        : stream->duration
                            * av_q2d (stream->time_base);
    }

    errorMessage.clear();
    return true;
}

void MoranMovieVideoEngine::close()
{
    if (formatContext != nullptr)
        avformat_close_input (&formatContext);

    formatContext = nullptr;
    videoStreamIndex = -1;
    audioStreamIndex = -1;
    durationSeconds = 0.0;
}

bool MoranMovieVideoEngine::isOpen() const
{
    return formatContext != nullptr && videoStreamIndex >= 0;
}

double MoranMovieVideoEngine::getDurationSeconds() const
{
    return durationSeconds;
}

int MoranMovieVideoEngine::getVideoWidth() const
{
    if (! isOpen())
        return 0;

    return formatContext->streams[videoStreamIndex]->codecpar->width;
}

int MoranMovieVideoEngine::getVideoHeight() const
{
    if (! isOpen())
        return 0;

    return formatContext->streams[videoStreamIndex]->codecpar->height;
}
