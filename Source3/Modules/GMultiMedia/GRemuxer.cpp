#include <GMultiMedia/GRemuxer.h>

namespace GMultiMedia
{
    GRemuxer::GRemuxer(GObject* Parent) : GObject(Parent)
    {
        Demuxer = new GDeMuxer(this);
        Muxer = new GMuxer(this);
    }

    GRemuxer::~GRemuxer()
    {
        delete Demuxer;
        delete Muxer;
    }

    int GRemuxer::OpenInput(const char *url, const AVInputFormat *fmt, AVDictionary **options)
    {
        return Demuxer->OpenInput(url, fmt, options);
    }

    int GRemuxer::FormatFindStreamInfo(AVDictionary **options)
    {
        return Demuxer->FormatFindStreamInfo(options);
    }

    int GRemuxer::FindVideoStream()
    {
        return Demuxer->FindVideoStream();
    }

    int GRemuxer::FindAudioStream()
    {
        return Demuxer->FindAudioStream();
    }

    void GRemuxer::Init()
    {
        int stream_index = 0;

        /*
         * 查找流信息
         */
        FormatFindStreamInfo(NULL);
        /*
         * 视频流
         */
        stream_index = FindVideoStream();
        printf("video stream index is %d\n", stream_index);

        /*
         * 音频流
         */
        stream_index = FindAudioStream();
        printf("audio stream index is %d\n", stream_index);

        auto frame = av_frame_alloc();
        auto pkt = av_packet_alloc();
        while (Demuxer->GetFormatContext()->ReadFrame(pkt) >= 0)
        {
            printf("pkt stream_index = %d\n", pkt->stream_index);
        }
    }
}