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
        int OpenInput(const char *url, const AVInputFormat *fmt, AVDictionary **options);
        int FormatFindStreamInfo(AVDictionary **options);
        int FindVideoStream();
        int FindAudioStream();
        void Init(GString SrcFile, GString DstFile);
        int InitDemuxer(GString SrcFile);
        int InitMuxer(GString DstFile);

    private:
        GDeMuxer *Demuxer = nullptr;
        GMuxer *Muxer = nullptr;
        //GFrame *frame = nullptr;
        GPacket *pkt = nullptr;

        int have_video = 0;
        int have_audio = 0;
        int encode_video = 0;
        int encode_audio = 0;
    };
}

