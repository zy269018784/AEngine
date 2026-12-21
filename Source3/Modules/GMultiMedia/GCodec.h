#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GCore/GString.h>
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
    class GEXPORT GCodec : public GObject
    {
    public:
        GCodec(GObject* Parent = nullptr);
        ~GCodec();
        void FindEncoderByName(GString Name);
        const AVCodec *GetHandle() const { return Handle; }
        int FindEncoder(enum AVCodecID id);
    private:
        const AVCodec *Handle;
    };
}

