#include <GMultiMedia/GStream.h>

#include <GMultiMedia/GFormatContext.h>

#include "GCodecContext.h"

namespace GMultiMedia
{
    GStream::GStream(GObject* Parent) : GObject(Parent)
    {

    }

    GStream::~GStream()
    {

    }

    void GStream::NewStream(AVFormatContext *oc)
    {
        if (!Handle)
        {
            Handle = avformat_new_stream(oc, NULL);
            SetID(oc->nb_streams - 1);
        }
    }

    void GStream::NewStream(GFormatContext *oc)
    {
        NewStream(oc->GetHandle());
        SetID(oc->GetNBStreams() - 1);
    }

    void GStream::SetID(int id)
    {
        Handle->id = id;
    }

    void GStream::SetTimeBase(int TimeBase)
    {
        Handle->time_base.num = 1;
        Handle->time_base.den = TimeBase;
    }

    void GStream::SetTimeBase(AVRational TimeBase)
    {
        Handle->time_base = TimeBase;
    }

    int GStream::CodecParametersFromContext(const AVCodecContext *codec)
    {
        return avcodec_parameters_from_context(Handle->codecpar, codec);
    }

    int GStream::CodecParametersFromContext(const GCodecContext *codec)
    {
        return avcodec_parameters_from_context(Handle->codecpar, codec->GetHandle());
    }

    int GStream::GetIndex()
    {
        return Handle->index;
    }

    AVRational GStream::GetTimeBase()
    {
        return Handle->time_base;
    }

    int GStream::GetTimeBase2()
    {
        return TimeBase;
    }

    int GStream::CodecParametersCopy(const AVCodecParameters *src)
    {
        return avcodec_parameters_copy(Handle->codecpar, src);
    }
}
