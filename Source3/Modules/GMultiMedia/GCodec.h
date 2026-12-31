#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GCore/GString.h>
extern "C" {
    #include <libavcodec/avcodec.h>
    #include <libavformat/avformat.h>
    #include <libavformat/avio.h>
    #include <libavdevice/avdevice.h>
    #include <libavfilter/avfilter.h>
}
using namespace GCore;

/*
 *  音频编码:
 *      AAC
 *      MP3
 *      Opus
 *      Vorbis
 *  视频编码:
 *      H264  AVC
 *      H265  HEVC
 *  MP4支持的编码:
 *      AAC
 *      MP3
 *      MP2
 *      MP1
 *      FLAC
 *      OPUS
 *      ALAC
 *
 *      H264
 *      H265
 * aac容器支持的编码
 *
 */
namespace GMultiMedia
{
    class GEXPORT GCodec : public GObject
    {
    public:
        GCodec(GObject* Parent = nullptr);
        ~GCodec();
        void FindEncoderByName(GString Name);
        void FindDecoderByName(GString Name);
        const AVCodec *GetHandle() const { return Handle; }
        int FindEncoder(enum AVCodecID id);
        int FindDecoder(enum AVCodecID id);
    private:
        const AVCodec *Handle = nullptr;
    };
}

