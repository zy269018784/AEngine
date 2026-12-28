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
    class GEXPORT GPacket : public GObject
    {
    public:
        GPacket(GObject* Parent = nullptr);
        ~GPacket();
        AVPacket *GetHandle() const { return Handle; }
        void Alloc();
        void Free();
        void RescaleTs(AVRational tb_src, AVRational tb_dst);
        void SetStreamIndex(int index);
        void Unref();
        void SetPos(int Pos);
    private:
        AVPacket *Handle = nullptr;
    };
}

