#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GCore/GString.h>
#include <GMultiMedia/GPacket.h>
#include <GMultiMedia/GCodecContext.h>
#include <GMultiMedia/GCodec.h>
#include <GMultiMedia/GFrame.h>
#include <GMultiMedia/GPacket.h>
#include <functional>

using namespace GCore;
namespace GMultiMedia
{
    using DecodedDataHandle = std::function<int(GFrame*)>;
    class GEXPORT GDecoder : public GObject
    {
    public:
        GDecoder(enum AVCodecID InCodecID, GObject* Parent = nullptr);
        ~GDecoder();
        GCodec *GetCodec() const { return Codec; }
        const AVCodec *GetHandle() const { return Handle; }
        GCodecContext *GetCodecContext() const { return CodecContext; }
        GFrame *GetFrame() const { return Frame; }

        void FindEncoderByName(GString Name);
        int FindEncoder(enum AVCodecID id);

        int DecodePacket(GPacket *pkt, DecodedDataHandle Callback);
        int DecodePacket2(GPacket *pkt, DecodedDataHandle Callback);
        int DecodeOnePacket(GPacket *pkt, DecodedDataHandle Callback);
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
        const AVCodec *Handle;
        GCodec *Codec = nullptr;
        enum AVCodecID CodecID;
        GCodecContext *CodecContext = nullptr;
        /*
         * 保存解码后的原始数据
         */
        GFrame *Frame = nullptr;
    };
}

