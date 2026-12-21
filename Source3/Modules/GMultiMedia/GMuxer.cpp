#include <GMultiMedia/GMuxer.h>

namespace GMultiMedia
{
    GMuxer::GMuxer(GObject* Parent) : GObject(Parent)
    {

    }

    GMuxer::~GMuxer()
    {

    }

    void GMuxer::AddStream(GStream* Stream)
    {
        Streams.Append(Stream);
    }

    void GMuxer::AddCodecContext(GCodecContext* Obj)
    {
        CodecContexts.Append(Obj);
    }
}