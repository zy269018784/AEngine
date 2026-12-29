#include <GMultiMedia/GDeMuxer.h>

namespace GMultiMedia
{
    GDeMuxer::GDeMuxer(GObject* Parent) : GObject(Parent)
    {
        FormatContext = new GFormatContext();
    }

    GDeMuxer::~GDeMuxer()
    {
        CloseInput();
        delete FormatContext;
    }

    unsigned int GDeMuxer::GetNBStreams()
    {
        return FormatContext->GetNBStreams();
    }

    int GDeMuxer::OpenInput(const char *url, const AVInputFormat *fmt, AVDictionary **options)
    {
        return FormatContext->OpenInput(url, fmt, options);
    }

    void GDeMuxer::CloseInput()
    {
        return FormatContext->CloseInput();
    }

    int GDeMuxer::FindBestStream(enum AVMediaType type,
                      int wanted_stream_nb,
                      int related_stream,
                      const struct AVCodec **decoder_ret,
                      int flags)
    {
        return FormatContext->FindBestStream(type, wanted_stream_nb, related_stream, decoder_ret, flags);
    }

    int GDeMuxer::FormatFindStreamInfo(AVDictionary **options)
    {
        return FormatContext->FormatFindStreamInfo(options);
    }

    void GDeMuxer::DumpFormat(int index, const char *url, int is_output)
    {
        return FormatContext->DumpFormat(index, url, is_output);
    }

    int GDeMuxer::FindVideoStream()
    {
        VideoStreamIndex = FindBestStream(AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
        auto st = FormatContext->GetHandle()->streams[VideoStreamIndex];
        printf("debug 1\n");
        VideoDecoder = new GDecoder(st->codecpar->codec_id);

        /*
         * 拷贝流的参数到codec context
         */
        VideoDecoder->GetCodecContext()->CodecParametersToContext(st->codecpar);
        printf("time base %d %d\n",   VideoDecoder->GetCodecContext()->GetTimeBase().den, VideoDecoder->GetCodecContext()->GetTimeBase().num);
        // printf("FrameRate %d\n",   VideoDecoder->GetCodecContext()->GetFrameRate());
        VideoDecoder->GetCodecContext()->SetTimeBase(VideoDecoder->GetCodecContext()->GetFrameRate());
        VideoDecoder->CodecOpen2();
        return VideoStreamIndex;
    }

    int GDeMuxer::FindAudioStream()
    {
        int StreamIndex = FindBestStream(AVMEDIA_TYPE_AUDIO, -1, -1, NULL, 0);
        auto st = FormatContext->GetHandle()->streams[StreamIndex];
        AudioDecoder = new GDecoder(st->codecpar->codec_id);
        /*
         * 拷贝流的参数到codec context
         */
        AudioDecoder->GetCodecContext()->CodecParametersToContext(st->codecpar);
        AudioDecoder->CodecOpen2();
        auto cc = AudioDecoder->GetCodecContext();
        printf("AudioDecoder = %d %d\n", cc->GetSampleRate(), cc->GetSampleFormat());
        return StreamIndex;
    }

    int GDeMuxer::ReadFrame(GPacket *pkt)
    {
        return FormatContext->ReadFrame(pkt);
    }

    int GDeMuxer::SeekFrame(int stream_index, int64_t timestamp, int flags)
    {
        return FormatContext->SeekFrame(stream_index, timestamp, flags);
    }

    AVStream *GDeMuxer::GetStream(int Index) const
    {
        return FormatContext->GetStream(Index);
    }

    int GDeMuxer::SeekFile(int stream_index, int64_t min_ts, int64_t ts, int64_t max_ts, int flags)
    {
        return FormatContext->SeekFile(stream_index, min_ts, ts, max_ts, flags);
    }

    int GDeMuxer::AddVideoDecoder()
    {
        int StreamIndex = -1;
        enum AVCodecID CodecID;
        GDecoder *Decoder = nullptr;

        for (int i = 0; i < FormatContext->GetNBStreams(); i++)
        {
            AVStream *st = FormatContext->GetStream(i);
            if (st->codecpar->codec_type == AVMEDIA_TYPE_VIDEO)
            {
                StreamIndex = st->index;
                CodecID = st->codecpar->codec_id;
                Decoder = new GDecoder(CodecID);

                /*
                 * 拷贝流的参数到codec context
                 */
                Decoder->GetCodecContext()->CodecParametersToContext(st->codecpar);
                Decoder->GetCodecContext()->SetTimeBase(Decoder->GetCodecContext()->GetFrameRate());
                /*
                 * 打开编码器
                 */
                if (0 != Decoder->CodecOpen2())
                {
                    fprintf(stderr, "GDecoder::CodecOpen2() failed\n");
                }

                Decoders[StreamIndex] = new GDecoder(CodecID);
                VideoDecoders[StreamIndex] = new GDecoder(CodecID);
            }
        }

        return 0;
    }

    int GDeMuxer::AddAudioDecoder()
    {
        int StreamIndex = -1;
        enum AVCodecID CodecID;
        GDecoder *Decoder = nullptr;

        for (int i = 0; i < FormatContext->GetNBStreams(); i++)
        {
            AVStream *st = FormatContext->GetStream(i);
            if (st->codecpar->codec_type == AVMEDIA_TYPE_AUDIO)
            {
                StreamIndex = st->index;
                CodecID = st->codecpar->codec_id;

                Decoder = new GDecoder(CodecID);

                /*
                 * 拷贝流的参数到codec context
                 */
                Decoder->GetCodecContext()->CodecParametersToContext(st->codecpar);
                /*
                 * 打开编码器
                 */
                if (0 != Decoder->CodecOpen2())
                {
                    fprintf(stderr, "GDecoder::CodecOpen2() failed\n");
                }

                AudioDecoders[StreamIndex] = new GDecoder(CodecID);
                Decoders[StreamIndex] = new GDecoder(CodecID);
            }
        }
        return 0;
    }

    GDecoder *GDeMuxer::GetVideoDecoder(int StreamIndex) const
    {
        return VideoDecoders[StreamIndex];
    }

    GDecoder *GDeMuxer::GetAudioDecoder(int StreamIndex) const
    {
        return AudioDecoders[StreamIndex];
    }

    GDecoder *GDeMuxer::GetDecoder(int StreamIndex) const
    {
        return Decoders[StreamIndex];
    }
}