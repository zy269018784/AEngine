#include <GMultiMedia/GDeMuxer.h>

namespace GMultiMedia
{
    GDeMuxer::GDeMuxer(GObject* Parent) : GObject(Parent)
    {
        VideoCodecContext = new GCodecContext();
        AudioCodecContext = new GCodecContext();
        FormatContext = new GFormatContext();
    }

    GDeMuxer::~GDeMuxer()
    {
        delete VideoCodecContext;
        delete AudioCodecContext;
        delete FormatContext;
    }

    int GDeMuxer::OpenInput(const char *url, const AVInputFormat *fmt, AVDictionary **options)
    {
        return FormatContext->OpenInput(url, fmt, options);
    }

    int GDeMuxer::FindBestStream(enum AVMediaType type,
                      int wanted_stream_nb,
                      int related_stream,
                      const struct AVCodec **decoder_ret,
                      int flags)
    {
        return FormatContext->FindBestStream(type, wanted_stream_nb, related_stream, decoder_ret, flags);
    }

    int GDeMuxer::FormatFindStreamInfo(AVDictionary **options)
    {
        return FormatContext->FormatFindStreamInfo(options);
    }


    int GDeMuxer::FindVideoStream()
    {
        int StreamIndex = FindBestStream(AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);

        return StreamIndex;
    }

    int GDeMuxer::FindAudioStream()
    {
        int StreamIndex = FindBestStream(AVMEDIA_TYPE_AUDIO, -1, -1, NULL, 0);

        return StreamIndex;
    }
}