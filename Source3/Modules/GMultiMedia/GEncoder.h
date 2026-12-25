#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GMultiMedia/GFrame.h>
#include <GMultiMedia/GPacket.h>
#include <GMultiMedia/GCodecContext.h>
#include <GMultiMedia/GFormatContext.h>
#include <GMultiMedia/GStream.h>
#include <functional>
using namespace GCore;
namespace GMultiMedia
{
    using DecodedDataHandle = std::function<int(GPacket*)>;
    class GEXPORT GEncoder : public GObject
    {
    public:
        GEncoder(GObject* Parent = nullptr);
        ~GEncoder();
        AVCodec *GetHandle() const { return Handle; }
        GCodecContext *GetEncoderContext() { return CodecContext; }
        int EncodeFrame(GFormatContext *FormatContext, GStream *st, GFrame *frame, GPacket *pkt, DecodedDataHandle Callback);
        int CodecOpen2(const GCodec *codec, AVDictionary **options);
    private:
        AVCodec *Handle;
        GCodecContext *CodecContext = nullptr;
    };
}

