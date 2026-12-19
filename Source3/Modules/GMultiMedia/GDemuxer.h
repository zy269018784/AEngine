#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>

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
    class GEXPORT GDeMuxer : public GObject
    {
    public:
        GDeMuxer(GObject* Parent = nullptr);
        ~GDeMuxer();
        AVCodec *GetHandle() const { return Handle; }
    private:
        AVCodec *Handle;
    };
}

