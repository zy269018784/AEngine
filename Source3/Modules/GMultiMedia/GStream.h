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
    class GFormatContext;
    class GCodecContext;
    class GEXPORT GStream : public GObject
    {
    public:
        GStream(GObject* Parent = nullptr);
        ~GStream();
        AVStream *GetHandle() const { return Handle; }
        void NewStream(AVFormatContext *oc);
        void NewStream(GFormatContext *oc);

        void SetID(int id);
        void SetTimeBase(int TimeBase);
        void SetTimeBase(AVRational TimeBase);
        int CodecParametersFromContext(const AVCodecContext *codec);
        int CodecParametersFromContext(const GCodecContext *codec);
        int GetIndex();
        AVRational GetTimeBase();
        int GetTimeBase2();

        int CodecParametersCopy(const AVCodecParameters *src);
    private:
        AVStream *Handle = nullptr;
        int TimeBase = 0;
    };
}

