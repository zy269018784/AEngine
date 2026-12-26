#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GMultiMedia/GDemuxer.h>
#include <GMultiMedia/GMuxer.h>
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
    private:
        GDeMuxer *Demuxer = nullptr;
        GMuxer *Muxer = nullptr;
    };
}

