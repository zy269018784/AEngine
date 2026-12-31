#include <GMultiMedia/GRemuxer.h>
#include <GMultiMedia/GDecoder.h>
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

        /*
         * 创建解码器
         * 目前给每个流都创建一个编码器, 后期改为需要转码的流创建编码器
         */
        Demuxer->AddVideoDecoder();
        Demuxer->AddAudioDecoder();

        Demuxer->DumpFormat(0, SrcFile.ConstStr(), 0);

        return 0;
    }

    int GRemuxer::InitMuxer(GString DstFile, enum AVCodecID VideoCodecID, enum AVCodecID AudioCodecID)
    {
        int Ret = 0;

        Ret = AllocOutputContext2(nullptr, nullptr, DstFile.ConstStr());
        if (Ret < 0)
        {
            fprintf(stderr, "'%s' Could not found stream", DstFile.ConstStr());
            return -1;
        }

        Muxer->PrintSupportedCodecs();

        if (Muxer->QueryCodec(VideoCodecID, 0) == 0)
        {
            fprintf(stderr, "VideoCode '%d' not support\n", VideoCodecID);
            return -1;
        }

        if (Muxer->QueryCodec(AudioCodecID, 0) == 0)
        {
            fprintf(stderr, "AudioCodec '%d' not support\n", VideoCodecID);
            return -1;
        }

        /*
         * 遍历流
         */
        for (int i = 0; i < Demuxer->GetNBStreams(); i++)
        {
            AVStream *stream = Demuxer->GetStream(i);
            int StreamIndex = stream->index;
            auto CodecID = stream->codecpar->codec_id;
            /*
             * 默认为NONE, 说明StreamIndex这个流不需要转码.
             */
            SrcStreamIndex2DstCodecID[StreamIndex] = AV_CODEC_ID_NONE;
            printf("==========Sstream->codecpar->codec_id =%s, VideoCodecID = %s, AudioCodecID = %s\n",
avcodec_get_name(stream->codecpar->codec_id),
avcodec_get_name(VideoCodecID), avcodec_get_name(AudioCodecID));
            if (AVMEDIA_TYPE_AUDIO == stream->codecpar->codec_type)
            {
                if (AudioCodecID != stream->codecpar->codec_id)
                {
                    Transcodes.Append(std::make_pair(stream->codecpar->codec_id, AudioCodecID));
                    /*
                     * 添加音频编码器
                     */
                    Muxer->AddAudioEncoder(AudioCodecID,
                        stream->codecpar->bit_rate,
                        stream->codecpar->sample_rate,
                        &stream->codecpar->ch_layout);

                    SrcStreamIndex2DstCodecID[StreamIndex] = AudioCodecID;



                }
                if (Transcodes.GetSize() > 0)
                    printf("Audio Transcodes %d %d\n", Transcodes.Last().first, Transcodes.Last().second);
            }
            else if (AVMEDIA_TYPE_VIDEO == stream->codecpar->codec_type)
            {
                if (VideoCodecID != stream->codecpar->codec_id)
                {
                    Transcodes.Append(std::make_pair(stream->codecpar->codec_id, VideoCodecID));
                    /*
                     * 添加视频编码器
                     */
                    AVRational TimeBase = { 1, stream->codecpar->framerate.num };
                    Muxer->AddVideoEncoder(VideoCodecID,
                        stream->codecpar->bit_rate,
                        stream->codecpar->width,
                        stream->codecpar->height,
                        TimeBase,
                        (AVPixelFormat)stream->codecpar->format,
                        12);
                    printf("video stream frame rate %d %d, %d %d\n", stream->codecpar->framerate.den,
                        stream->codecpar->framerate.num,
                        stream->time_base.den, stream->time_base.num);

                    SrcStreamIndex2DstCodecID[StreamIndex] = VideoCodecID;
                }
                if (Transcodes.GetSize() > 0)
                    printf("Video Transcodes %d %d\n", Transcodes.Last().first, Transcodes.Last().second);
            }
            printf("StreamIndex = %d, SrcStreamIndex2DstCodecID[StreamIndex] =%s, %s\n",  StreamIndex,
                avcodec_get_name(SrcStreamIndex2DstCodecID[StreamIndex]),
                avcodec_get_name(stream->codecpar->codec_id));
        }
        return 0;
    }

    int GRemuxer::InitStream()
    {
        int Ret = 0;
        int stream_index = 0;

        stream_mapping_size = Demuxer->GetNBStreams();
        stream_mapping = (int *)av_calloc(stream_mapping_size, sizeof(*stream_mapping));
        if (!stream_mapping)
        {
            return -1;
        }


        for (int i = 0; i < Demuxer->GetNBStreams(); i++)
        {
            AVStream *in_stream = Demuxer->GetStream(i);

            AVCodecParameters *in_codecpar = in_stream->codecpar;

            if (in_codecpar->codec_type != AVMEDIA_TYPE_AUDIO &&
                in_codecpar->codec_type != AVMEDIA_TYPE_VIDEO &&
                in_codecpar->codec_type != AVMEDIA_TYPE_SUBTITLE)
            {
                    stream_mapping[i] = -1;
                    continue;
            }

           //if (AVMEDIA_TYPE_VIDEO == in_codecpar->codec_type && Muxer->HasVideoCodec())
           //{
           //    printf("skip video\n");
           //    stream_mapping[i] = -1;
           //    continue;
           //}
            /*
             * i是src stream index, stream_mapping[i]是dst stream index
             */
            printf("src stream index = %d, dst stream index = %d\n", i, stream_index);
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

    int GRemuxer::Remux()
    {
        int ret = 0;

        av_dump_format(Muxer->GetFormatContext()->GetHandle(), 0, DstFile.ConstStr(), 1);

       // GPacket *pkt = new GPacket();

        std::unique_ptr<GPacket> pkt(new GPacket());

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
            AVStream *InStream, *OutStream;
            int SrcStreamIndex = -1;
            int DstStreamIndex = -1;

            ret = Demuxer->ReadFrame(pkt.get());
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
            SrcStreamIndex = pkt->GetStreamIndex();

            InStream  = Demuxer->GetStream(SrcStreamIndex);
            if (SrcStreamIndex >= stream_mapping_size ||
                stream_mapping[SrcStreamIndex] < 0)
            {
                pkt->Unref();
                continue;
            }

            DstStreamIndex = stream_mapping[SrcStreamIndex];

            pkt->SetStreamIndex(DstStreamIndex);

            OutStream = Muxer->GetStream(DstStreamIndex)->GetHandle();

            /* copy packet */
            pkt->RescaleTs(InStream->time_base, OutStream->time_base);
            //printf("InStream->time_base %d %d OutStream->time_base %d %d\n", InStream->time_base.den, InStream->time_base.num, OutStream->time_base.den, OutStream->time_base.num);

            pkt->SetPos(-1);

            ret = Muxer->InterleavedWriteFrame(pkt.get());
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

    int GRemuxer::RemuxTranscode()
    {
        int ret = 0;
        int64_t VideoPts = 0;
        int64_t AudioPts = 0;

        av_dump_format(Muxer->GetFormatContext()->GetHandle(), 0, DstFile.ConstStr(), 1);

        std::unique_ptr<GPacket> pkt(new GPacket());

        ret = Muxer->AvioOpen(this->DstFile.ConstStr(), 1);
        if (ret < 0) {
            fprintf(stderr, "AvioOpen filed\n");
            return -1;
        }
        Demuxer->SeekFile(0, INT64_MIN, 0, INT64_MAX, 0);
        Demuxer->SeekFile(1, INT64_MIN, 0, INT64_MAX, 0);
        // Demuxer->SeekFrame(-1, 0, AVSEEK_FLAG_BACKWARD);



        EncodedDataHandle EncodedDataCallback = [](GPacket* Pkt) -> int {
            return 0;
            if (!Pkt)
                return -1;
            // 处理编码数据
            return 0;
        };

        ret = Muxer->WriteHeader(nullptr);
        if (ret < 0) {
            fprintf(stderr, "Error occurred when opening output file\n");
            return -1;
        }

        while (1) {
            AVStream *InStream, *OutStream;
            int SrcStreamIndex = -1;
            int DstStreamIndex = -1;
            GDecoder *Decoder = nullptr;
            GEncoder *Encoder = nullptr;
            GFrame *Frame = nullptr;
            enum AVCodecID DstCodecID = AV_CODEC_ID_NONE;
   //         av_packet_unref(pkt.get()->GetHandle());
           // pkt->Unref();
            ret = Demuxer->ReadFrame(pkt.get());
            if (AVERROR_EOF == ret) {
                printf("end of file\n");
                break;
            } else if (ret < 0) {
                fprintf(stderr, "Error Read Frame: %d\n", ret);
                break;
            }
            SrcStreamIndex = pkt->GetStreamIndex();
            printf("pkt StreamIndex = %d\n", SrcStreamIndex);

            InStream = Demuxer->GetStream(SrcStreamIndex);
            if (SrcStreamIndex >= stream_mapping_size ||
                stream_mapping[SrcStreamIndex] < 0) {
                pkt->Unref();
                printf("pkt->Unref()===========\n");
                continue;
            }

            /*
             * 获取目标编码ID
             */
            DstCodecID = SrcStreamIndex2DstCodecID[SrcStreamIndex];
            printf("DstCodecID %s\n", avcodec_get_name(DstCodecID));

            /*
             * 需要转码
             */
            if (AV_CODEC_ID_NONE != DstCodecID) {
                printf("need transcode\n");
                /*
                 * 获取流的解码器
                 */
                Decoder = Demuxer->GetDecoder(SrcStreamIndex);
                /*
                 * 解码
                 */
                DecodedDataHandle DecodedDataCallback = [this, SrcStreamIndex](GFrame* Frame) -> int {
                    printf("DecodedDataCallback: Frame = %p\n", Frame);
                    if (!Frame)
                        return -1;
                    /*
                     * 目标流索引
                     */
                    int DstStreamIndex = stream_mapping[SrcStreamIndex];

                    printf("DecodedDataCallback: DstStreamIndex = %d\n", DstStreamIndex);

                    return 0;
                };
                DstStreamIndex = stream_mapping[SrcStreamIndex];
               // pkt->SetStreamIndex(DstStreamIndex);

                /* copy packet */
              //  pkt->RescaleTs(InStream->time_base, OutStream->time_base);

              //  pkt->SetPos(-1);
                printf("DecodePacket start Decoder %p\n", Decoder);
                Decoder->DecodePacket(pkt.get(), DecodedDataCallback);
              //  pkt.get()->GetHandle()->;
                printf("DecodePacket end %d\n",  pkt.get()->GetHandle()->stream_index);
                break;
                /*
                 * 目标流索引
                 */
                DstStreamIndex = stream_mapping[SrcStreamIndex];
                /*
                 * 获取目标流
                 */
                OutStream = Muxer->GetStream(DstStreamIndex)->GetHandle();

                if (InStream->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
                    Encoder = Muxer->GetVideoEncoder(DstCodecID);
                } else if (InStream->codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
                    Encoder = Muxer->GetAudioEncoder(DstCodecID);
                }

                if (Encoder) {
                    /*
                     * Frame是解码后的数据
                     */
                    Frame = Decoder->GetFrame();
                    if (!Frame) {
                        fprintf(stderr, "Frame is nullptr\n");
                        return -1;
                    }

                    /*
                     * 强制设置帧的 PTS，编码器需要有效时间戳
                     */
                    if (InStream->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
                        Frame->SetPTS(VideoPts++);
                    } else if (InStream->codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
                        Frame->SetPTS(AudioPts++);
                    }

                    /*
                     * 把Frame转码后保存到pkt
                     */
                    printf("%s DstStreamIndex = %d, %p %p %p\n",
                        avcodec_get_name(Encoder->GetCodecID()),
                        DstStreamIndex,
                        Muxer->GetStream(DstStreamIndex),
                        Frame,
                         Encoder->GetPacket());
                    Encoder->EncodeFrame(Muxer->GetStream(DstStreamIndex), Frame, Encoder->GetPacket(), EncodedDataCallback);
                    Encoder->GetPacket()->SetStreamIndex(DstStreamIndex);

                    if (Encoder->GetPacket()->GetPts() == AV_NOPTS_VALUE) {
                        Encoder->GetPacket()->SetPts(Frame->GetPTS());
                    }
                    if (Encoder->GetPacket()->GetDts() == AV_NOPTS_VALUE) {
                        Encoder->GetPacket()->SetDts(Frame->GetPTS());
                    }

                    /* copy packet */
                    Encoder->GetPacket()->RescaleTs(InStream->time_base, OutStream->time_base);

                    Encoder->GetPacket()->SetPos(-1);

                    ret = Muxer->InterleavedWriteFrame(Encoder->GetPacket());
                    /* pkt is now blank (av_interleaved_write_frame() takes ownership of
                     * its contents and resets pkt), so that no unreferencing is necessary.
                     * This would be different if one used av_write_frame(). */
                    if (ret < 0) {
                        fprintf(stderr, "Error muxing packet\n");
                        break;
                    }
                }
            }
            /*
             * 不需要转码直接写
             */
            else {
                //printf("not need transcode\n");
                DstStreamIndex = stream_mapping[SrcStreamIndex];
                pkt->SetStreamIndex(DstStreamIndex);

                OutStream = Muxer->GetStream(DstStreamIndex)->GetHandle();

                /* copy packet */
                pkt->RescaleTs(InStream->time_base, OutStream->time_base);

                pkt->SetPos(-1);

                ret = Muxer->InterleavedWriteFrame(pkt.get());
                /* pkt is now blank (av_interleaved_write_frame() takes ownership of
                 * its contents and resets pkt), so that no unreferencing is necessary.
                 * This would be different if one used av_write_frame(). */
                if (ret < 0) {
                    fprintf(stderr, "Error muxing packet\n");
                    break;
                }
            }
        }

        ret = Muxer->WriteTrailer();
        Muxer->AvioClosep();

        return 0;
    }
    int GRemuxer::Remux(GString DstFile, enum AVCodecID VideoCodecID, enum AVCodecID AudioCodecID)
    {
        int Ret = 0;
        this->DstFile = DstFile;
        if (Muxer)
        {
            delete Muxer;
            Muxer = nullptr;
        }
        Muxer = new GMuxer(this);

        Ret = InitMuxer(DstFile, VideoCodecID, AudioCodecID);
        if (Ret < 0)
            return Ret;

        InitStream();

     //   Remux();
        RemuxTranscode();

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