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
    class GEXPORT GFormatContext : public GObject
    {
    public:
        GFormatContext(GObject* Parent = nullptr);
        ~GFormatContext();
        AVFormatContext *GetHandle() const { return Handle; }
    private:
        AVFormatContext *Handle;
    };
}

