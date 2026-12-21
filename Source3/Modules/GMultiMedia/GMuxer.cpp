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

    int GMuxer::AddAudioCodecContext(const AVCodec *Codec, int BitRate)
    {
        GCodecContext *Obj = new GCodecContext();
        if (!Obj)
            return -1;

        Obj->Alloc(Codec);

        if (!Obj->GetHandle())
            return -1;

        CodecContexts.Append(Obj);

        Obj->SetBitRate(BitRate);

        return 0;
    }

    int GMuxer::AddVideoCodecContext(const AVCodec *Codec, enum AVCodecID codec_id, int BitRate, int Width, int Height,
           AVRational TimeBase, AVPixelFormat PixelFormat, int GopSize, int MaxBFrames, int MaxBDecision)
    {
        GCodecContext *Obj = new GCodecContext();
        if (!Obj)
            return -1;

        Obj->Alloc(Codec);

        if (!Obj->GetHandle())
            return -1;

        Obj->GetHandle()->codec_id = codec_id;

        Obj->SetBitRate(BitRate);
        /* Resolution must be a multiple of two. */
        Obj->SetWidth(Width);
        Obj->SetHeight(Height);
        Obj->SetTimeBase(TimeBase);
        Obj->SetGopSize(GopSize);
        Obj->SetPixelFormat(PixelFormat);
        if (Obj->GetHandle()->codec_id == AV_CODEC_ID_MPEG2VIDEO) {
            /* just for testing, we also add B-frames */
            Obj->SetMaxBFrames(MaxBFrames);
        }
        if (Obj->GetHandle()->codec_id == AV_CODEC_ID_MPEG1VIDEO) {
            /* Needed to avoid using macroblocks in which some coeffs overflow.
             * This does not happen with normal video, it just happens here as
             * the motion of the chroma plane does not match the luma plane. */
            Obj->SetMaxBDecision(MaxBDecision);
        }


        CodecContexts.Append(Obj);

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