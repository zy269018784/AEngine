#include <GMultiMedia/GStream.h>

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
            Handle = avformat_new_stream(oc, NULL);
    }
}