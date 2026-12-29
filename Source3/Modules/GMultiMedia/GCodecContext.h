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
        int CodecOpen2(const AVCodec *codec, AVDictionary **options);
        int CodecOpen2(const GCodec *codec, AVDictionary **options);
        void AddGlobalHeader();

    public:
        /*
         * FFmpeg Wrapper
         */

        int CodecOpen2(AVDictionary **options);
        int CodecOpen2();
        /*
         * 宽度
         */
        void SetWidth(int Width);
        int GetWidth() const;
        /*
         * 高度
         */
        void SetHeight(int Height);
        int GetHeight() const;
        /*
         * Codec ID
         */
        void SetCodecID( enum AVCodecID codec_id);
        enum AVCodecID GetCodecID() const;
        /*
         * B Frame
         */
        void SetMaxBFrames(int Count);
        int GetMaxBFrames() const;
        /*
         * B Decision
         */
        void SetMaxBDecision(int Count);
        int GetMaxBDecision() const;

        /*
         * TimeBase
         */
        void SetTimeBase(int TimeBase);
        void SetTimeBase(AVRational TimeBase);
        AVRational GetTimeBase();
        /*
         * FrameRate
         */
        void SetFrameRate(int Rate);
        AVRational GetFrameRate() const;
        /*
         * Sample Rate
         */
        void SetSampleRate(int Rate);
        int GetSampleRate() const;

        /*
         *  Pixel Format
         */
        void SetPixelFormat(AVPixelFormat Format);
        AVPixelFormat GetPixelFormat() const;
        /*
         *  Sample Format
         */
        void SetSampleFormat(AVSampleFormat Format);
        AVSampleFormat GetSampleFormat() const;
        /*
         * Frame Size
         */
        void SetFrameSize(int FrameSize);
        int GetFrameSize() const;
        /*
         * Bit Rate
         */
        void SetBitRate(int BitRate);
        int GetBitRate() const;
        /*
         * Gop Size
         */
        void SetGopSize(int Size);
        int GetGopSize() const;
        /*
         * Channel Layout
         */
        int ChannelLayoutCopy(const AVChannelLayout *src);
        AVChannelLayout *GetChannelLayout() const;
        /*
         * Config
         */
        int GetSupportedConfig(const AVCodec *codec, enum AVCodecConfig config,
                         unsigned flags, const void **out_configs,
                         int *out_num_configs);
        /*
         * AVCodecParameters
         */
        int CodecParametersToContext(const struct AVCodecParameters *par);
        /*
         * Supply a raw video or audio frame to the encoder.
         */
        int SendFrame(const AVFrame *Frame);
        int SendFrame(const GFrame *Frame);
        /*
         * Read encoded data from the encoder.
         */
        int ReceivePacket(AVPacket *Pkt);
        int ReceivePacket(GPacket *Pkt);
        /*
         * Supply raw packet data as input to a decoder.
         */
        int SendPacket(const GPacket *Packet);
        int SendPacket(const AVPacket *Packet);
        /*
         * Return decoded output data from a decoder or encoder
         */
        int ReceiveFrame(AVFrame *frame);
        int ReceiveFrame(GFrame *frame);
    private:
        AVCodecContext *Handle;
    };
}

