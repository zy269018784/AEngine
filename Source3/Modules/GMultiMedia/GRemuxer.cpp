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

    int GRemuxer::AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename)
    {
        return Muxer->AllocOutputContext2(oformat, format_name, filename);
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
        int Ret = 0;

        Ret = OpenInput(SrcFile.ConstStr(), nullptr, nullptr);
        if (Ret < 0)
        {
            fprintf(stderr, "Could not open input file '%s'", SrcFile.ConstStr());
            return -1;
        }

        /*
         * 查找流信息
         */
        Ret = FormatFindStreamInfo(nullptr);
        if (Ret < 0)
        {
            fprintf(stderr, "'%s' Could not found stream", SrcFile.ConstStr());
            return -1;
        }

        Demuxer->DumpFormat(0, SrcFile.ConstStr(), 0);
#if 0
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
#endif

        return 0;
    }

    int GRemuxer::InitMuxer(GString DstFile)
    {
        int Ret = 0;

        Ret = AllocOutputContext2(nullptr, nullptr, DstFile.ConstStr());
        if (Ret < 0)
        {
            fprintf(stderr, "'%s' Could not found stream", DstFile.ConstStr());
            return -1;
        }
#if 0
        printf("InitMuxer start\n");
        Muxer->AllocOutputContext2(nullptr, nullptr, DstFile.ConstStr());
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
#endif
        return 0;
    }

    int GRemuxer::InitStream()
    {
        for (int i = 0; i < Demuxer->GetFormatContext()->GetHandle()->nb_streams; i++)
        {
            AVStream *in_stream = Demuxer->GetFormatContext()->GetHandle()->streams[i];
            printf("stream index = %d\n", in_stream->index);
        }
        return 0;
    }

    int GRemuxer::Init(GString SrcFile, GString DstFile)
    {
        int Ret = 0;
        Ret = InitDemuxer(SrcFile);
        if (Ret < 0)
        {
            fprintf(stderr, "Init Demuxer Failed");
            return -1;
        }
        Ret = InitMuxer(DstFile);
        if (Ret < 0)
        {
            fprintf(stderr, "Init Muxer Failed");
            return -1;
        }
        return 0;
    }
}