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
        int Ret = 0;
        int stream_index = 0;

        stream_mapping_size = Demuxer->GetFormatContext()->GetHandle()->nb_streams;
        stream_mapping = (int *)av_calloc(stream_mapping_size, sizeof(*stream_mapping));
        if (!stream_mapping)
        {
            return -1;
        }


        for (int i = 0; i < Demuxer->GetFormatContext()->GetHandle()->nb_streams; i++)
        {
            AVStream *in_stream = Demuxer->GetFormatContext()->GetHandle()->streams[i];
            printf("stream index = %d\n", in_stream->index);

            AVCodecParameters *in_codecpar = in_stream->codecpar;

            if (in_codecpar->codec_type != AVMEDIA_TYPE_AUDIO &&
                in_codecpar->codec_type != AVMEDIA_TYPE_VIDEO &&
                in_codecpar->codec_type != AVMEDIA_TYPE_SUBTITLE) {
                stream_mapping[i] = -1;
                continue;
                }
            stream_mapping[i] = stream_index++;

            GStream *stream = Muxer->NewStream();
            if (!stream) {
                fprintf(stderr, "Failed allocating output stream\n");
                return AVERROR_UNKNOWN;
            }
            stream->CodecParametersCopy(in_codecpar);

            stream->GetHandle()->codecpar->codec_tag = 0;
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

    int GRemuxer::Remux()
    {
        int ret = 0;
        auto pkt = av_packet_alloc();

        Muxer->WriteHeader(nullptr);

        while (1) {
            AVStream *in_stream, *out_stream;

            ret = Demuxer->ReadFrame(pkt);
           // ret = av_read_frame(ifmt_ctx, pkt);
            if (ret < 0)
                break;

           // in_stream  = Demuxer->GetFormatContext()->GetHandle()->streams[pkt->stream_index];
            in_stream  = Demuxer->GetStream(pkt->stream_index);
            if (pkt->stream_index >= stream_mapping_size ||
                stream_mapping[pkt->stream_index] < 0) {
                av_packet_unref(pkt);
                continue;
                }

            pkt->stream_index = stream_mapping[pkt->stream_index];
            //out_stream = Muxer->GetFormatContext()->GetHandle()->streams[pkt->stream_index];
            out_stream = Muxer->GetStream(pkt->stream_index);
          //  log_packet(ifmt_ctx, pkt, "in");

            /* copy packet */
            av_packet_rescale_ts(pkt, in_stream->time_base, out_stream->time_base);
            pkt->pos = -1;
          //  log_packet(ofmt_ctx, pkt, "out");
            ret = Muxer->GetFormatContext()->InterleavedWriteFrame(pkt);
          //  ret = av_interleaved_write_frame(ofmt_ctx, pkt);
            /* pkt is now blank (av_interleaved_write_frame() takes ownership of
             * its contents and resets pkt), so that no unreferencing is necessary.
             * This would be different if one used av_write_frame(). */
            if (ret < 0) {
                fprintf(stderr, "Error muxing packet\n");
                break;
            }
        }

        Muxer->WriteTrailer();

        return 0;
    }
}