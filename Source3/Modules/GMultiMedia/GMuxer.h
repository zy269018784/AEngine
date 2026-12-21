#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GCore/Container/GVector.h>
#include <GMultiMedia/GStream.h>
#include <GMultiMedia/GCodecContext.h>
extern "C" {
    #include <libavcodec/avcodec.h>
    #include <libavformat/avformat.h>
    #include <libavformat/avio.h>
    #include <libavdevice/avdevice.h>
    #include <libavfilter/avfilter.h>
}
using namespace GCore;
namespace GMultiMedia
{
    class GEXPORT GMuxer : public GObject
    {
    public:
        GMuxer(GObject* Parent = nullptr);
        ~GMuxer();
        //AVCodec *GetHandle() const { return Handle; }
        void AddStream(GStream* Stream);
        void AddCodecContext(GCodecContext* Obj);
    private:
        //AVCodec *Handle;
        GVector<GStream *> Streams;
        GVector<GCodecContext *> CodecContexts;
    };
}

