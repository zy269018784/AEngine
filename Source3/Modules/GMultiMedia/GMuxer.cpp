#include <GMultiMedia/GMuxer.h>

namespace GMultiMedia
{
    GMuxer::GMuxer(GObject* Parent) : GObject(Parent)
    {

    }

    GMuxer::~GMuxer()
    {

    }

    int GMuxer::AddStream(GFormatContext *Obj)
    {
        GStream* Stream = new GStream;
        Stream->NewStream(Obj);
        if (!Stream->GetHandle())
            return -1;
        Streams.Append(Stream);
        return 0;
    }

    void GMuxer::AddStream(GStream* Stream)
    {
        Streams.Append(Stream);
    }

    void GMuxer::AddCodecContext(GCodecContext* Obj)
    {
        CodecContexts.Append(Obj);
    }

    int GMuxer::AddCodecContext(const AVCodec *Codec)
    {
        GCodecContext *Obj = new GCodecContext();
        if (!Obj)
            return -1;

        Obj->Alloc(Codec);

        if (!Obj->GetHandle())
            return -1;

        CodecContexts.Append(Obj);
        return 0;
    }

    int GMuxer::AddVideoCodecContext(const AVCodec *Codec, int BitRate, int Width, int Height,
           AVRational TimeBase, AVPixelFormat PixelFormat, int GopSize, int MaxBFrames, int MaxBDecision)
    {
        return 0;
    }

    GStream* GMuxer::GetLastStream()
    {
        return Streams.Last();
    }

    GCodecContext* GMuxer::GetLastCodecContext()
    {
        return CodecContexts.Last();
    }
}