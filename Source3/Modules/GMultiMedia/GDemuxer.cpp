#include <GMultiMedia/GDeMuxer.h>

namespace GMultiMedia
{
    GDeMuxer::GDeMuxer(GObject* Parent) : GObject(Parent)
    {
        VideoCodecContext = new GCodecContext();
        AudioCodecContext = new GCodecContext();
    }

    GDeMuxer::~GDeMuxer()
    {
        delete VideoCodecContext;
        delete AudioCodecContext;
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
}