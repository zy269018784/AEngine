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
        int GetWidth() const;
        int GetHeight() const;
        enum AVPixelFormat GetPixelFormat() const;
    private:
        GCodecContext *CodecContext = nullptr;
        enum AVCodecID CodecID;
        GCodec *Codec = nullptr;
    };
}

