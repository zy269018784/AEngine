#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GCore/GString.h>
#include <GMultiMedia/GPacket.h>
#include <GMultiMedia/GCodecContext.h>
#include <GMultiMedia/GCodec.h>
#include <GMultiMedia/GFrame.h>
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
        void FindEncoderByName(GString Name);
        const AVCodec *GetHandle() const { return Handle; }
        int FindEncoder(enum AVCodecID id);
        GCodecContext *GetCodecContext() const { return CodecContext; }
        GFrame *GetFrame() const { return Frame; }
        int DecodePacket(GPacket *pkt, DecodedDataHandle Callback);

        int CodecOpen2(AVDictionary **options);
        int CodecOpen2();

        void SetTimeBase(int TimeBase);
        void SetTimeBase(AVRational TimeBase);
        AVRational GetTimeBase();
        AVRational GetFrameRate();

        int CodecParametersToContext(const struct AVCodecParameters *par);
    private:
        const AVCodec *Handle;
        GCodec *Codec = nullptr;
        enum AVCodecID CodecID;
        GCodecContext *CodecContext = nullptr;
        GFrame *Frame = nullptr;
    };
}

