#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GMultiMedia/GFrame.h>
#include <GMultiMedia/GPacket.h>
#include <GMultiMedia/GCodecContext.h>
#include <GMultiMedia/GFormatContext.h>
#include <GMultiMedia/GStream.h>
#include <GMultiMedia/GCodec.h>
#include <functional>
using namespace GCore;
namespace GMultiMedia
{
    using EncodedDataHandle = std::function<int(GPacket*)>;
    class GEXPORT GEncoder : public GObject
    {
    public:
        GEncoder(enum AVCodecID InCodecID, GObject* Parent = nullptr);
        ~GEncoder();
        GCodec *GetCodec() const { return Codec; }
        GCodecContext *GetCodecContext() const { return CodecContext; }
        GPacket *GetPacket() const { return Packet; }

        int EncodeOneFrame(GStream* st, GFrame* frame, GPacket* pkt, EncodedDataHandle Callback);
        int EncodeFrame(GStream *st, GFrame *frame, GPacket *pkt, EncodedDataHandle Callback);
        void AddGlobalHeader();
    public:
        /*
         * GCodecContext Wrapper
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
        GCodecContext *CodecContext = nullptr;
        GCodec *Codec = nullptr;
        /*
         * 编码后的数据
         */
        GPacket *Packet = nullptr;
    };
}

