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
    class GPacket;
    class GEXPORT GFormatContext : public GObject
    {
    public:
        GFormatContext(GObject* Parent = nullptr);
        ~GFormatContext();
        AVFormatContext *GetHandle() const { return Handle; }

        int AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename);
        void Free();
        int WriteHeader(AVDictionary **options);
        int WriteTrailer();
        unsigned int GetNBStreams();

        int InterleavedWriteFrame(AVPacket *pkt);
        int InterleavedWriteFrame(GPacket *pkt);

        int AvioClosep();
    private:
        AVFormatContext *Handle;
    };
}

