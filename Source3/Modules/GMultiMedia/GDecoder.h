#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GCore/GString.h>
#include <GMultiMedia/GPacket.h>
#include <GMultiMedia/GCodecContext.h>
#include <functional>

using namespace GCore;
namespace GMultiMedia
{
    using EncodedDataHandle = std::function<int(GFrame*)>;
    class GEXPORT GDecoder : public GObject
    {
    public:
        GDecoder(GObject* Parent = nullptr);
        ~GDecoder();
        void FindEncoderByName(GString Name);
        const AVCodec *GetHandle() const { return Handle; }
        int FindEncoder(enum AVCodecID id);
        GCodecContext *GetEncoderContext() const { return CodecContext; }

        int DecodePacket(GPacket *pkt, EncodedDataHandle Callback);
    private:
        const AVCodec *Handle;
        GCodecContext *CodecContext = nullptr;
    };
}

