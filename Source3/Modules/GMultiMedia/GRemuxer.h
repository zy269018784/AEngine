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
        /*
         * 打开输出文件
         */
        int OpenInput(const char *url, const AVInputFormat *fmt, AVDictionary **options);
        /*
         * 分配输出上下文
         */
        int AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename);
        int FormatFindStreamInfo(AVDictionary **options);
        int Init(GString SrcFile, GString DstFile);
        int InitDemuxer(GString SrcFile);
        int InitMuxer(GString DstFile);
        int InitStream();
        int Remux();

        int Remux(GString DstFile);

        int Begin(GString SrcFile);

        int End();
    private:
    public:
        GDeMuxer *Demuxer = nullptr;
        GMuxer *Muxer = nullptr;
        //GFrame *frame = nullptr;
        GPacket *pkt = nullptr;

        int have_video = 0;
        int have_audio = 0;
        int encode_video = 0;
        int encode_audio = 0;

        int *stream_mapping = NULL;
        int stream_mapping_size = 0;

        GString SrcFile;
        GString DstFile;
    };
}

