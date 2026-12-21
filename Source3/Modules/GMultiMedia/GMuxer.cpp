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

    GStream* GMuxer::GetLastStream()
    {
        return Streams.Last();
    }
}