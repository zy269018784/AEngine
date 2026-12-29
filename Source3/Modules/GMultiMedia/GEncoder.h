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
        GPacket *GetPacket() const { return Packet; }
        GCodecContext *GetCodecContext() { return CodecContext; }
        int EncodeFrame(GFormatContext *FormatContext, GStream *st, GFrame *frame, GPacket *pkt, EncodedDataHandle Callback);
        int CodecOpen2(AVDictionary **options);
        int CodecOpen2();
        void AddGlobalHeader();
        AVRational GetTimeBase();
        /*
         *  设置video 像素格式
         *  encoding: Set by user.
         *  decoding: Set by user if known, overridden by libavcodec while
         *             parsing the data.
         */
        void SetPixelFormat(AVPixelFormat Format);
        /*
         * 获取video 像素格式
         */
        enum AVPixelFormat GetPixelFormat() const;

        void SetFrameRate(int Rate);
        /*
         * 设置video 宽度
         */
        void SetWidth(int Width);
        /*
         * 获取video 宽度
         */
        int GetWidth() const;
        /*
         * 设置video 高度
         */
        void SetHeight(int Height);
        /*
         * 获取video 高度
         */
        int GetHeight() const;
        void SetTimeBase(int TimeBase);
        void SetTimeBase(AVRational TimeBase);
        void SetMaxBFrames(int Count);
        void SetMaxBDecision(int Count);
        void SetGopSize(int Size);
        enum AVCodecID GetCodecID() const;

        /*
         * 获取audio 样本格式
         */
        enum AVSampleFormat GetSampleFormat() const;
        /*
         * 获取audio 样本率
         */
        int GetSampleRate() const;
        /*
         * 获取audio 通道布局
         */
        AVChannelLayout *GetChannelLayout() const;
        /*
         * 设置audio 比特率
         */
        void SetBitRate(int Rate);
        /*
         * 设置audio 样本格式
         */
        void SetSampleFormat(AVSampleFormat Format);
        /*
         * 设置audio 样本率
         */
        void SetSampleRate(int Rate);

        int GetSupportedConfig(const AVCodec *codec, enum AVCodecConfig config,
                                 unsigned flags, const void **out_configs,
                                 int *out_num_configs);

        int ChannelLayoutCopy(const AVChannelLayout *src);
    private:
        GCodecContext *CodecContext = nullptr;
        enum AVCodecID CodecID;
        GCodec *Codec = nullptr;
        GPacket *Packet = nullptr;
    };
}

