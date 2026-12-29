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
    class GFrame;
    class GPacket;
    class GCodec;
    class GEXPORT GCodecContext : public GObject
    {
    public:
        GCodecContext(GObject* Parent = nullptr);
        ~GCodecContext();
        AVCodecContext *GetHandle() const { return Handle; }

        void Alloc(GCodec *codec);
        void Alloc(const AVCodec *codec);
        void Alloc(const GCodec *codec);
        void Free();
        int GetWidth();
        int GetHeight();
        enum AVPixelFormat  GetPixelFormat();
        void SetCodecID( enum AVCodecID codec_id);
        enum AVCodecID GetCodecID() const;
        void SetTimeBase(int TimeBase);
        void SetTimeBase(AVRational TimeBase);
        AVRational GetTimeBase();
        AVRational GetFrameRate();
        void SetFrameRate(int Rate);
        void SetBitRate(int BitRate);
        int GetBitRate() const;
        void SetSampleRate(int Rate);
        int GetSampleRate();
        void SetWidth(int Width);
        void SetHeight(int Height);
        void SetMaxBFrames(int Count);
        int GetMaxBFrames() const;
        void SetMaxBDecision(int Count);
        int GetMaxBDecision() const;
        void SetGopSize(int Size);
        /*
         *  encoding: Set by user.
         *  decoding: Set by user if known, overridden by libavcodec while
         *             parsing the data.
         */
        void SetPixelFormat(AVPixelFormat Format);
        void SetSampleFormat(AVSampleFormat Format);
        int CodecOpen2(const AVCodec *codec, AVDictionary **options);
        int CodecOpen2(const GCodec *codec, AVDictionary **options);
        /*
         * Supply a raw video or audio frame to the encoder.
         */
        int SendFrame(const AVFrame *Frame);
        int SendFrame(const GFrame *Frame);

        int SendPacket(const GPacket *avpkt);
        int ReceiveFrame(GFrame *frame);

        /*
         * Read encoded data from the encoder.
         */
        int ReceivePacket(AVPacket *Pkt);
        int ReceivePacket(GPacket *Pkt);
        int GetSupportedConfig(const AVCodec *codec, enum AVCodecConfig config,
                                 unsigned flags, const void **out_configs,
                                 int *out_num_configs);
        int ChannelLayoutCopy(const AVChannelLayout *src);
        AVChannelLayout *GetChannelLayout();

        int GetFrameSize();

        enum AVSampleFormat GetSampleFormat();

        void AddGlobalHeader();

        int CodecParametersToContext(const struct AVCodecParameters *par);
    private:
        AVCodecContext *Handle;
    };
}

