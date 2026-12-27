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

    int GRemuxer::InitDemuxer(GString SrcFile)
    {
        int stream_index = 0;

        /*
         * 视频流
         */
        stream_index = FindVideoStream();
        printf("video stream index is %d\n", stream_index);

        /*
         * 音频流
         */
        //stream_index = FindAudioStream();
        printf("audio stream index is %d\n", stream_index);
        return 0;
    }

    int GRemuxer::InitMuxer(GString DstFile)
    {
        printf("InitMuxer start\n");
        Muxer->AllocOutputContext2(NULL, NULL, DstFile.ConstStr());
        int Width = Demuxer->GetVideoDecoder()->GetCodecContext()->GetWidth();
        int Height = Demuxer->GetVideoDecoder()->GetCodecContext()->GetHeight();
        int BitRate = Demuxer->GetVideoDecoder()->GetCodecContext()->GetBitRate();
        int FrameRate = Demuxer->GetVideoDecoder()->GetCodecContext()->GetFrameRate().num;
        auto PixelFormat = Demuxer->GetVideoDecoder()->GetCodecContext()->GetPixelFormat();
        int AudioBitRate = Demuxer->GetVideoDecoder()->GetCodecContext()->GetBitRate();
        int SampleRate = Demuxer->GetVideoDecoder()->GetCodecContext()->GetSampleRate();
        printf("InitMuxer  FrameRate %d\n", FrameRate);
        printf("InitMuxer  AudioBitRate %d\n", AudioBitRate);
        printf("InitMuxer  SampleRate %d\n", SampleRate);
        printf("InitVideo\n");
        if (Muxer->HasVideoCodec()) {
            Muxer->InitVideo(BitRate, Width, Height, FrameRate, PixelFormat, 12,  2, 2);
            have_video = 1;
            encode_video = 1;
        }
        printf("InitAudio\n");
        if (Muxer->HasAudioCodec()) {
            AVChannelLayout CL = AV_CHANNEL_LAYOUT_STEREO;
            Muxer->InitAudio(AudioBitRate, SampleRate, &CL, FrameRate);
            have_audio = 1;
            encode_audio = 1;
        }
        printf("InitMuxer end\n");
        return 0;
    }


    void GRemuxer::Init(GString SrcFile, GString DstFile)
    {
        OpenInput(SrcFile.ConstStr(), NULL, NULL);


        /*
         * 查找流信息
         */
        FormatFindStreamInfo(NULL);

        InitDemuxer(SrcFile);
        InitMuxer(DstFile);

        auto frame = av_frame_alloc();
        GPacket *pkt = new GPacket();
        pkt->Alloc();

        int ret = 0;
        AVDictionary *opt = NULL;

        ret = Muxer->AvioOpen(DstFile.ConstStr(), AVIO_FLAG_WRITE);
        while (encode_video || encode_audio) {
            Demuxer->ReadFrame(pkt->GetHandle());
            if (pkt->GetHandle()->stream_index == Demuxer->GetVideoStreamIndex())
            {
               // printf("pkt->pts %ld\n", pkt->GetHandle()->pts);
                /* select the stream to encode */
                if (encode_video &&
                    (!encode_audio || Muxer->IsVideoNext())) {
                    //encode_video = !write_video_frame(&video_st);

                    Demuxer->GetVideoDecoder()->DecodePacket(pkt, {});
                    Muxer->GetVideoFrame2(Demuxer->GetVideoDecoder()->GetFrame());
                    encode_video = !Muxer->WriteVideoFrame(Muxer->GetVideoFrame());
                    } else {
                        // encode_audio = !write_audio_frame(&audio_st);
                    }
            }
        }
        ret = Muxer->WriteHeader(&opt);

        Muxer->WriteTrailer();



        //return;
        //auto frame = av_frame_alloc();
        //auto pkt = av_packet_alloc();
        //while (Demuxer->ReadFrame(pkt) >= 0)
        //{
        //  //  printf("pkt stream_index = %d\n", pkt->stream_index);
        //}
    }
}