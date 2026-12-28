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
        this->SrcFile = SrcFile;
        this->DstFile = DstFile;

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

        av_dump_format(Muxer->GetFormatContext()->GetHandle(), 0, DstFile.ConstStr(), 1);

        GPacket *pkt = new GPacket();

        ret = Muxer->AvioOpen(this->DstFile.ConstStr(), 1);
        if (ret < 0) {
            fprintf(stderr, "AvioOpen filed\n");
            return -1;
        }

        ret = Muxer->WriteHeader(nullptr);
        if (ret < 0) {
            fprintf(stderr, "Error occurred when opening output file\n");
            return -1;
        }
        Demuxer->SeekFile(0, INT64_MIN, 0, INT64_MAX, 0);
        Demuxer->SeekFile(1, INT64_MIN, 0, INT64_MAX, 0);
       // Demuxer->SeekFrame(-1, 0, AVSEEK_FLAG_BACKWARD);
        while (1) {
            AVStream *in_stream, *out_stream;

            ret = Demuxer->ReadFrame(pkt->GetHandle());
            if (AVERROR_EOF == ret)
            {
                printf("end of file\n");
                break;
            }
            else if (ret < 0)
            {
                fprintf(stderr, "Error Read Frame: %d\n", ret);
                break;
            }
            in_stream  = Demuxer->GetStream(pkt->GetHandle()->stream_index);
            if (pkt->GetHandle()->stream_index >= stream_mapping_size ||
                stream_mapping[pkt->GetHandle()->stream_index] < 0)
            {
                pkt->Unref();
                continue;
            }

            pkt->GetHandle()->stream_index = stream_mapping[pkt->GetHandle()->stream_index];
            out_stream = Muxer->GetStream(pkt->GetHandle()->stream_index);

            /* copy packet */
            pkt->RescaleTs(in_stream->time_base, out_stream->time_base);

            pkt->SetPos(-1);

            ret = Muxer->InterleavedWriteFrame(pkt->GetHandle());
            /* pkt is now blank (av_interleaved_write_frame() takes ownership of
             * its contents and resets pkt), so that no unreferencing is necessary.
             * This would be different if one used av_write_frame(). */
            if (ret < 0) {
                fprintf(stderr, "Error muxing packet\n");
                break;
            }
        }

        ret = Muxer->WriteTrailer();

        Muxer->AvioClosep();

        return 0;
    }

    int GRemuxer::Remux(GString DstFile)
    {
        this->DstFile = DstFile;
        if (Muxer)
        {
            delete Muxer;
            Muxer = nullptr;
        }
        Muxer = new GMuxer(this);

        InitMuxer(DstFile);

        InitStream();

        Remux();

        delete Muxer;
        Muxer = nullptr;

        return 0;
    }

    int GRemuxer::Begin(GString SrcFile)
    {
        if (Demuxer)
        {
            delete Demuxer;
            Demuxer = nullptr;
        }

        Demuxer = new GDeMuxer(this);

        int Ret = 0;
        Ret = InitDemuxer(SrcFile);
        if (Ret < 0)
        {
            fprintf(stderr, "Init Demuxer Failed");
            return -1;
        }
        return 0;
    }

    int GRemuxer::End()
    {
        delete Demuxer;
        Demuxer = nullptr;
        return 0;
    }
}