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
    using DecodedDataHandle = std::function<int(GPacket*)>;
    class GEXPORT GEncoder : public GObject
    {
    public:
        GEncoder(enum AVCodecID InCodecID, GObject* Parent = nullptr);
        ~GEncoder();
        GCodec *GetCodec() const { return Codec; }
        GCodecContext *GetCodecContext() { return CodecContext; }
        int EncodeFrame(GFormatContext *FormatContext, GStream *st, GFrame *frame, GPacket *pkt, DecodedDataHandle Callback);
        int CodecOpen2(AVDictionary **options);
        int CodecOpen2();
        /*
         * 获取video 宽度
         */
        int GetWidth() const;
        /*
         * 获取video 高度
         */
        int GetHeight() const;
        /*
         * 获取video 像素格式
         */
        enum AVPixelFormat GetPixelFormat() const;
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
    private:
        GCodecContext *CodecContext = nullptr;
        enum AVCodecID CodecID;
        GCodec *Codec = nullptr;
    };
}

