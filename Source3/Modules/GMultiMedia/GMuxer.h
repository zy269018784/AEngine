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
        int AddStream(int TimeBase);
        int AddVideoStream(int TimeBase);
        int AddAudioStream(int TimeBase);
        GStream *GetVideoStream();
        GStream *GetAudioStream();
        void AddCodecContext(GCodecContext* Obj);
        int AddCodecContext(const AVCodec *Codec);
        int AddVideoCodecContext(const AVCodec *Codec, enum AVCodecID codec_id, int BitRate, int Width, int Height,
            AVRational TimeBase, AVPixelFormat PixelFormat, int GopSize, int MaxBFrames, int MaxBDecision);
        int AddAudioCodecContext(const AVCodec *Codec, int BitRate, int SampleRate, AVChannelLayout *Layout);
        GStream* GetLastStream();
        GCodecContext* GetLastCodecContext();
        int WriteFrame(GFormatContext *fmt_ctx, GCodecContext *c, GStream *st, AVFrame *frame, GPacket *pkt);
        int AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename);
        GFormatContext *GetGFormatContext();
        int WriteHeader(AVDictionary **options);
        int WriteTrailer();
    private:
        //AVCodec *Handle;
        //GVector<GStream *> Streams;
        GVector<GCodecContext *> CodecContexts;
        GFormatContext *FormatContext = nullptr;

        GStream *VideoStream = nullptr;
        GStream *AudioStream = nullptr;
        GCodecContext *VideoCodecContext = nullptr;
        GFormatContext *AudioFormatContext = nullptr;
    };
}

