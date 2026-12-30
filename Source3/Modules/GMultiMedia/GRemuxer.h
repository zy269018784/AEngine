#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GCore/GString.h>
#include <GMultiMedia/GDemuxer.h>
#include <GMultiMedia/GMuxer.h>
#include <GMultiMedia/GFrame.h>
#include <GMultiMedia/GPacket.h>
using namespace GCore;
using namespace GMultiMedia;
namespace GMultiMedia
{

    class GEXPORT GRemuxer : public GObject
    {
    public:
        GRemuxer(GObject* Parent = nullptr);
        ~GRemuxer();
        int Remux(GString DstFile, enum AVCodecID VideoCodecID, enum AVCodecID AudioCodecID);

        int Begin(GString SrcFile);

        int End();
    private:
        /*
         * 打开输出文件
         */
        int OpenInput(const char *url, const AVInputFormat *fmt, AVDictionary **options);
        /*
         * 分配输出上下文
         */
        int AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename);
        int FormatFindStreamInfo(AVDictionary **options);
        int InitDemuxer(GString SrcFile);
        int InitMuxer(GString DstFile, enum AVCodecID VideoCodecID, enum AVCodecID AudioCodecID);
        int InitStream();
        int Remux();
        int RemuxTranscode();
    private:
        GDeMuxer *Demuxer = nullptr;
        GMuxer *Muxer = nullptr;
        GPacket *pkt = nullptr;
        /*
         * 源流到目标流的映射
         * 源有3个流, 不要流1
         * 源流 0 映射到 目标流0
         * 目标没有源流1
         * 源流 2 映射到 目标流1
         */
        int *stream_mapping = NULL;
        int stream_mapping_size = 0;

        GString SrcFile;
        GString DstFile;

        /*
         * 编码从 src 转到 dst
         */
        GVector<std::pair<enum AVCodecID, enum AVCodecID>> Transcodes;
        /*
         * first:  源流的索引
         * second: 目标编码ID
         */
        GMap<int, enum AVCodecID> SrcStreamIndex2DstCodecID;
    };
}

