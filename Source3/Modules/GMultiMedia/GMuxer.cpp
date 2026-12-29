#include <GMultiMedia/GMuxer.h>

#include <GMultiMedia/GPacket.h>
#include <GMultiMedia/GFormatContext.h>

#include <GMultiMedia/GCodec.h>
#include <GMultiMedia/GFrame.h>

#include <GMath/Types/GTransform.h>



namespace GMultiMedia
{
    GMuxer::GMuxer(GObject* Parent) : GObject(Parent)
    {

    }

    GMuxer::~GMuxer()
    {
        delete FormatContext;
    }


    int GMuxer::AddVideoStream(int TimeBase)
    {
        GStream** Stream = &VideoStream;
        if (!Stream[0])
        {
            Stream[0] = new GStream;
            Stream[0]->NewStream(FormatContext);

            if (!Stream[0]->GetHandle())
                return -1;

            Stream[0]->SetTimeBase(TimeBase);
        }
        return 0;
    }

    int GMuxer::AddAudioStream(int TimeBase)
    {
        GStream** Stream = &AudioStream;
        if (!Stream[0])
        {
            Stream[0] = new GStream;
            Stream[0]->NewStream(FormatContext);

            if (!Stream[0]->GetHandle())
                return -1;

            Stream[0]->SetTimeBase(TimeBase);
        }
        return 0;
    }

    GStream *GMuxer::GetVideoStream()
    {
        return VideoStream;
    }

    GStream *GMuxer::GetAudioStream()
    {
        return AudioStream;
    }

    GCodec *GMuxer::GetVideoCodec()
    {
        return VideoEncoder->GetCodec();
    }

    GCodec *GMuxer::GetAudioCodec()
    {
        return AudioEncoder->GetCodec();
    }

    GCodecContext *GMuxer::GetVideoCodecContext()
    {
        return VideoEncoder->GetCodecContext();
    }

    GCodecContext *GMuxer::GetAudioCodecContext()
    {
        return AudioEncoder->GetCodecContext();
    }


    int GMuxer::AddAudioCodecContext(enum AVCodecID CodecID, int BitRate, int SampleRate, AVChannelLayout *Layout)
    {
        int ret = 0;

        if (AV_CODEC_ID_NONE == CodecID)
        {
            CodecID = FormatContext->GetHandle()->oformat->audio_codec;
        }
        /*
         * 不支持编码
         */
        if (0 == FormatContext->QueryCodec(CodecID, 0))
        {
            printf("Unsupported audio codec %d\n", CodecID);
            return -1;
        }

        AudioEncoder = new GEncoder(CodecID);
        if (!AudioEncoder)
            return -1;

        AudioEncoder->SetBitRate(BitRate);

        const void *codec_config;
        //c->SetBitRate(64000);
        int out_num_configs = 0;
        ret = AudioEncoder->GetSupportedConfig(NULL, AV_CODEC_CONFIG_SAMPLE_FORMAT,  0, &codec_config, &out_num_configs);
        if (ret < 0)
        {
            fprintf(stderr, "Failed to get supported sample formats\n");
            return -1;
        }

        const int *supported_sampleformats = (const int *)codec_config;
        for (int i = 0; i < out_num_configs; i++) {
            printf("supported_sampleformats %d\n", supported_sampleformats[i]);
        }
        //AudioEncoder->SetTimeBase(25);
        AudioEncoder->SetSampleFormat(codec_config ? *(const enum AVSampleFormat*)codec_config : AV_SAMPLE_FMT_FLTP);

        ret = AudioEncoder->GetSupportedConfig(NULL, AV_CODEC_CONFIG_SAMPLE_RATE,  0, &codec_config, &out_num_configs);
        if (ret < 0) {
            fprintf(stderr, "Failed to get supported sample rates\n");
            return -1;
        }
        if (codec_config) {
            const int *supported_samplerates = (const int *)codec_config;

            AudioEncoder->SetSampleRate(supported_samplerates[0]);
            for (int i = 0; i < out_num_configs; i++) {
                printf("supported_samplerates %d\n", supported_samplerates[i]);
                if (supported_samplerates[i] == SampleRate)
                    AudioEncoder->SetSampleRate(SampleRate);
            }
        } else {
            AudioEncoder->SetSampleRate(SampleRate);
        }

        /*
         * Encoder requires channel layout to be set
         */
        AudioEncoder->ChannelLayoutCopy(Layout);
        return 0;
    }

    int GMuxer::AddVideoCodecContext(enum AVCodecID CodecID, int BitRate, int Width, int Height,
                   AVRational TimeBase, AVPixelFormat PixelFormat, int GopSize, int MaxBFrames, int MaxBDecision)
    {
        auto VideoCodecID = FormatContext->GetHandle()->oformat->video_codec;

        if (AV_CODEC_ID_NONE == CodecID)
        {
            CodecID = FormatContext->GetHandle()->oformat->video_codec;
        }
        /*
         * 不支持编码
         */
        if (0 == FormatContext->QueryCodec(CodecID, 0))
        {
            printf("Unsupported video codec %d\n", CodecID);
            return -1;
        }

        VideoEncoder = new GEncoder(VideoCodecID);
        if (!VideoEncoder)
            return -1;

        if (!VideoEncoder->GetCodecContext()->GetHandle())
            return -1;

        /* Resolution must be a multiple of two. */
        VideoEncoder->SetWidth(Width);
        VideoEncoder->SetHeight(Height);
        VideoEncoder->SetTimeBase(TimeBase);
        VideoEncoder->SetGopSize(GopSize);
        // 不设置会报错: Invalid video pixel format: -1
        VideoEncoder->SetPixelFormat(PixelFormat);

        if (VideoEncoder->GetCodecID() == AV_CODEC_ID_MPEG2VIDEO) {
            /* just for testing, we also add B-frames */
            VideoEncoder->SetMaxBFrames(MaxBFrames);
        }

        if (VideoEncoder->GetCodecID() == AV_CODEC_ID_MPEG1VIDEO) {
            /* Needed to avoid using macroblocks in which some coeffs overflow.
             * This does not happen with normal video, it just happens here as
             * the motion of the chroma plane does not match the luma plane. */
            VideoEncoder->SetMaxBDecision(MaxBDecision);
        }

        return 0;
    }

    int GMuxer::WriteVideoFrame(GFrame *frame)
    {
        /*
         * frame为空的时候, 还是要第用WriteFrame, ffmpeg需要, 不调用就会报错
         */
        if (!frame)
            return WriteFrame(VideoEncoder, FormatContext, VideoStream, nullptr, VideoPacket);
        return WriteFrame(VideoEncoder, FormatContext, VideoStream, frame, VideoPacket);
    }

    int GMuxer::WriteAudioFrame(GFrame *frame)
    {
        /*
         * frame为空的时候, 还是要第用WriteFrame, ffmpeg需要, 不调用就会报错
         */
        if (!frame)
            return WriteFrame(AudioEncoder, FormatContext, AudioStream, nullptr, AudioPacket);
        return WriteFrame(AudioEncoder, FormatContext, AudioStream, frame, AudioPacket);
    }

    int GMuxer::WriteFrame(GEncoder *Encoder, GFormatContext *fmt_ctx,  GStream *st, GFrame *frame, GPacket *pkt)
    {
        EncodedDataHandle handler = [fmt_ctx](GPacket *pkt) -> int {
            return fmt_ctx->InterleavedWriteFrame(pkt);
        };
        return Encoder->EncodeFrame(fmt_ctx, st, frame, pkt, handler);
    }

    int GMuxer::AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename)
    {
        int ret = -1;
        if (!FormatContext)
        {
            FormatContext = new GFormatContext();
            ret = FormatContext->AllocOutputContext2(oformat, format_name, filename);
            printf("muxer AllocOutputContext2 %d codec = %d\n", FormatContext->GetHandle()->nb_streams, FormatContext->GetHandle()->oformat->audio_codec);
            for (int i = 0; i < FormatContext->GetHandle()->nb_streams; i++)
            {
                printf("codec_id = %d\n", FormatContext->GetHandle()->streams[i]->codecpar->codec_id);
            }

            //int su = avformat_query_codec(FormatContext->GetHandle()->oformat, AV_CODEC_ID_MP3, 0);
            //printf("support mp3 %d\n", su);
            return ret;
        }
        return ret;
    }

    GFormatContext *GMuxer::GetFormatContext()
    {
        return FormatContext;
    }

    int GMuxer::WriteHeader(AVDictionary **options)
    {
        return FormatContext->WriteHeader(options);
    }

    int GMuxer::WriteTrailer()
    {
        return FormatContext->WriteTrailer();
    }

    int GMuxer::AllocVideoFrame()
    {
        VideoFrame =  AllocFrame(VideoEncoder->GetPixelFormat(),
                                    VideoEncoder->GetWidth(),
                                    VideoEncoder->GetHeight());
        return 0;
    }

    int GMuxer::AllocVideoTmpFrame(enum AVPixelFormat PixelFormat)
    {
        VideoTmpFrame =  AllocFrame(PixelFormat,
                                    VideoEncoder->GetWidth(),
                                    VideoEncoder->GetHeight());
        return 0;
    }

    int GMuxer::AllocAudioFrame(int nb_samples)
    {
        AudioFrame = GMuxer::AllocAudioFrame(AudioEncoder->GetSampleFormat(),
                                             AudioEncoder->GetChannelLayout(),
                                             AudioEncoder->GetSampleRate(),
                                             nb_samples);
        return 0;
    }

    int GMuxer::AllocAudioTmpFrame(enum AVSampleFormat SampleFormat, int nb_samples)
    {
        AudioTmpFrame = GMuxer::AllocAudioFrame(SampleFormat,
                                                AudioEncoder->GetChannelLayout(),
                                                AudioEncoder->GetCodecContext()->GetSampleRate(),
                                                nb_samples);
        return 0;
    }

    GFrame* GMuxer::GetVideoFrame()
    {
        return VideoFrame;
    }

    GFrame* GMuxer::GetAudioFrame()
    {
        return AudioFrame;
    }

    GFrame* GMuxer::GetVideoTmpFrame()
    {
        return VideoTmpFrame;
    }


    GFrame* GMuxer::GetAudioTmpFrame()
    {
        return AudioTmpFrame;
    }

    int GMuxer::AllocVideoPacket()
    {
        if (!VideoPacket)
        {
            VideoPacket = new GPacket();
            VideoPacket->Alloc();
            return 0;
        }
        return -1;
    }

    GPacket *GMuxer::GetVideoPacket()
    {
        return VideoPacket;
    }

    int GMuxer::AllocAudioPacket()
    {
        if (!AudioPacket)
        {
            AudioPacket = new GPacket();
            AudioPacket->Alloc();
            return 0;
        }
        return -1;
    }

    GPacket *GMuxer::GetAudioPacket()
    {
        return AudioPacket;
    }

    GFrame *GMuxer::AllocFrame()
    {
        return AllocFrame(VideoEncoder->GetPixelFormat(),
                          VideoEncoder->GetWidth(),
                          VideoEncoder->GetHeight());
    }

    GFrame *GMuxer::AllocFrame(enum AVPixelFormat pix_fmt, int width, int height)
    {
        GFrame *frame = new GFrame();
        int ret = 0;

        frame->Alloc();
        if (!frame)
            return NULL;

        frame->SetPixelFormat(pix_fmt);
        frame->SetWidth(width);
        frame->SetHeight(height);

        /* allocate the buffers for the frame data */
        ret = frame->GetBuffer(0);
        if (ret < 0) {
            fprintf(stderr, "Could not allocate frame data.\n");
            return nullptr;
        }

        return frame;
    }

    GFrame *GMuxer::AllocAudioFrame(enum AVSampleFormat sample_fmt,
                                  const AVChannelLayout *channel_layout,
                                  int sample_rate, int nb_samples)
    {
        GFrame *frame = new GFrame();
        frame->Alloc();
        if (!frame) {
            fprintf(stderr, "Error allocating an audio frame\n");
            return nullptr;
        }
        frame->SetSampleFormat(sample_fmt);
        frame->ChannelLayoutCopy(channel_layout);
        frame->SetSampleRate(sample_rate);
        frame->SetNBSamples(nb_samples);

        if (nb_samples) {
            if (frame->GetBuffer() < 0) {
                fprintf(stderr, "Error allocating an audio buffer\n");
                return nullptr;
            }
        }

        return frame;
    }

    int GMuxer::OpenVideoCodec()
    {
        return VideoEncoder->CodecOpen2();
    }

    int GMuxer::OpenAudioCodec()
    {
        return AudioEncoder->CodecOpen2();
    }

    GSwrContext *GMuxer::GetSwrContext()
    {
        return SwrContext;
    }

    GSwsContext *GMuxer::GetSwsContext()
    {
        return SwsContext;
    }

    int GMuxer::AllocSwsContext()
    {
        SwsContext = new GSwsContext();
        //SwsContext->Alloc();
        return 0;
    }

    int GMuxer::AllocSwrContext()
    {
        SwrContext = new GSwrContext();
        SwrContext->Alloc();
        return 0;
    }

    GInt64 GMuxer::GetVideoNextPts()
    {
        return VideoNextPts;
    }

    GInt64 GMuxer::GetAudioNextPts()
    {
        return AudioNextPts;
    }

    void GMuxer::SetVideoNextPts(GInt64 pts)
    {
        VideoNextPts = pts;
    }

    void GMuxer::SetAudioNextPts(GInt64 pts)
    {
        AudioNextPts = pts;
    }

    void GMuxer::AddVideoNextPts(GInt64 pts)
    {
        VideoNextPts += pts;
    }

    void GMuxer::AddAudioNextPts(GInt64 pts)
    {
        AudioNextPts += pts;
    }

    GBool GMuxer::HasMoreVideoFrames(GInt64 ts_b)
    {
        AVRational tb_b = { 1, 1 };
        if (av_compare_ts(GetVideoNextPts(), VideoEncoder->GetTimeBase(), ts_b, tb_b) > 0)
            return false;
        return true;
    }

    GBool GMuxer::HasMoreAudioFrames(GInt64 ts_b)
    {
        AVRational tb_b = { 1, 1 };
        if (av_compare_ts(GetAudioNextPts(), AudioEncoder->GetTimeBase(), ts_b, tb_b) > 0)
            return false;
        return true;
    }

    GBool GMuxer::IsVideoNext()
    {
        if (av_compare_ts(GetVideoNextPts(), VideoEncoder->GetTimeBase(),
                          GetAudioNextPts(), VideoEncoder->GetTimeBase()) <= 0)
            return true;
        return false;
    }

    int GMuxer::SwrConvertAudio(int out_count)
    {
        return SwrContext->SwrConvert(AudioFrame->GetHandle()->data, out_count,
                         (const uint8_t **)AudioTmpFrame->GetHandle()->data, AudioTmpFrame->GetHandle()->nb_samples);
    }


    GBool GMuxer::NeedGlobalHeader()
    {
        return FormatContext->NeedGlobalHeader();
    }

    GBool GMuxer::HasVideoCodec()
    {
        return FormatContext->HasVideoCodec();
    }

    GBool GMuxer::HasAudioCodec()
    {
        return FormatContext->HasAudioCodec();
    }

    int GMuxer::InitVideo(enum AVCodecID CodecID, int BitRate, int Width, int Height,  int FrameRate, AVPixelFormat PixelFormat, int GopSize, int MaxBFrames, int MaxBDecision)
    {
        int ret = 0;
        /*
         * 1. 分配Packet
         */
        AllocVideoPacket();
        if (!GetVideoPacket()) {
            fprintf(stderr, "Could not allocate AVPacket\n");
            return -1;
        }

        /*
         * 2. 分配Stream
         */
        if (AddVideoStream(FrameRate))
        {
            fprintf(stderr, "Could not allocate stream\n");
            return -1;
        }

        /*
         * 3. 分配CodecContext
         */
        if (AddVideoCodecContext(CodecID, BitRate, Width, Height, GetVideoStream()->GetTimeBase(), PixelFormat, GopSize,  MaxBFrames, MaxBDecision))
        {
            fprintf(stderr, "Could not alloc an encoding context\n");
            return -1;
        }

        /*
         * 4. global header
         */
        VideoAddGlobalHeader();

        /*
         * 5. 打开codec
         */
        ret = OpenVideoCodec();
        if (ret < 0) {
            // fprintf(stderr, "Could not open video codec: %s\n", av_err2str(ret));
            return -1;
        }

        /*
        * 5. 分配Frame
        */
        AllocVideoFrame();
        /* allocate and init a reusable frame */
        if (!GetVideoFrame()) {
            fprintf(stderr, "Could not allocate video frame\n");
            return -1;
        }

        /*
         * 6. 分配Tmp Frame
         */
        /* If the output format is not YUV420P, then a temporary YUV420P
         * picture is needed too. It is then converted to the required
         * output format. */
        if (VideoEncoder->GetPixelFormat() != PixelFormat) {
            AllocVideoTmpFrame(PixelFormat);
            if (!GetVideoTmpFrame()) {
                fprintf(stderr, "Could not allocate temporary video frame\n");
                return -1;
            }
        }

        /*
         * 7. 拷贝流参数到muxer
         */
        ret = GetVideoStream()->CodecParametersFromContext(GetVideoCodecContext());
        if (ret < 0) {
            fprintf(stderr, "Could not copy the stream parameters\n");
            return -1;
        }
        return 0;
    }

    int GMuxer::InitAudio(enum AVCodecID CodecID, int BitRate, int SampleRate, AVChannelLayout *Layout, int FrameRate)
    {
        int ret = 0;
        int nb_samples = 0;

        /*
         * 1. 分配Packet
         */
        AllocAudioPacket();
        if (!GetAudioPacket()) {
            fprintf(stderr, "Could not allocate AVPacket\n");
            return -1;
        }

        /*
         * 2. 分配Stream
         */
        if (AddAudioStream(FrameRate))
        {
            fprintf(stderr, "Could not allocate stream\n");
            return -1;
        }

        /*
         * 3. 分配CodecContext
         */
        AVChannelLayout CL = AV_CHANNEL_LAYOUT_STEREO;
        if (AddAudioCodecContext(CodecID, BitRate, SampleRate, &CL))
        {
            fprintf(stderr, "Could not alloc an encoding context\n");
            return -1;
        }

        /*
         * 4. global header
         */
        AudioAddGlobalHeader();

        /*
         * 5. 打开codec
         */
        ret = OpenAudioCodec();
        if (ret < 0) {
            //fprintf(stderr, "Could not open audio codec: %s\n", av_err2str(ret));
            return -1;
        }

        //根据编码器是否支持可变帧大小走不同分支。
        if (GetAudioCodecContext()->GetHandle()->codec->capabilities & AV_CODEC_CAP_VARIABLE_FRAME_SIZE)
            nb_samples = 10000;
        else
            nb_samples = GetAudioCodecContext()->GetFrameSize();

        /*
        * 5. 分配Frame
        */
        AllocAudioFrame(nb_samples);
        /*
         * 6. 分配Tmp Frame
         */
        AllocAudioTmpFrame(AV_SAMPLE_FMT_S16, nb_samples);

        /*
         * 7. 拷贝流参数到muxer
         */
        ret = GetAudioStream()->CodecParametersFromContext(GetAudioCodecContext()->GetHandle());
        if (ret < 0) {
            fprintf(stderr, "Could not copy the stream parameters\n");
            return -1;
        }


        /*
        * 8. 分配SwrContext
        */
        AllocSwrContext();
        if (!GetSwrContext()->GetHandle()) {
            fprintf(stderr, "Could not allocate resampler context\n");
            return -1;
        }

        /* set options */
        av_opt_set_chlayout  (GetSwrContext()->GetHandle(), "in_chlayout",        AudioEncoder->GetChannelLayout(),      0);
        av_opt_set_int       (GetSwrContext()->GetHandle(), "in_sample_rate",     AudioEncoder->GetSampleRate(),    0);
        av_opt_set_sample_fmt(GetSwrContext()->GetHandle(), "in_sample_fmt",      AV_SAMPLE_FMT_S16, 0);
        av_opt_set_chlayout  (GetSwrContext()->GetHandle(), "out_chlayout",       AudioEncoder->GetChannelLayout(),      0);
        av_opt_set_int       (GetSwrContext()->GetHandle(), "out_sample_rate",    AudioEncoder->GetSampleRate(),    0);
        av_opt_set_sample_fmt(GetSwrContext()->GetHandle(), "out_sample_fmt",     AudioEncoder->GetSampleFormat(),     0);

        /* initialize the resampling context */
        if ((ret = GetSwrContext()->Init()) < 0) {
            fprintf(stderr, "Failed to initialize the resampling context\n");
            return -1;
        }
        return 0;
    }

    void GMuxer::AudioAddGlobalHeader()
    {
        /* Some formats want stream headers to be separate. */
        if (NeedGlobalHeader())
        {
            if (AudioEncoder->GetCodecContext())
                AudioEncoder->AddGlobalHeader();
        }
        else
            printf("do not need global header\n");
    }

    void GMuxer::VideoAddGlobalHeader()
    {
        /* Some formats want stream headers to be separate. */
        if (NeedGlobalHeader())
        {
            printf("need global header\n");
            if (VideoEncoder->GetCodecContext())
                VideoEncoder->AddGlobalHeader();
        }
        else
            printf("do not need global header\n");
    }

    void GMuxer::Free()
    {
        delete VideoEncoder;
        delete AudioEncoder;

        VideoFrame->Free();
        VideoPacket->Free();
        VideoTmpFrame->Free();
        SwsContext->Free();

        AudioFrame->Free();
        AudioPacket->Free();
        AudioTmpFrame->Free();
        SwrContext->Free();

        FormatContext->Free();
    }

    int GMuxer::AvioOpen(const char *filename, int flags)
    {
        int ret = 0;
        auto fmt = FormatContext->GetHandle()->oformat;

        if (!(fmt->flags & AVFMT_NOFILE)) {
            ret = FormatContext->AvioOpen(filename, AVIO_FLAG_WRITE);
        }
        return ret;
    }

    int GMuxer::AvioClosep()
    {
        int ret = 0;
        auto fmt = FormatContext->GetHandle()->oformat;
        if (!(fmt->flags & AVFMT_NOFILE))
            ret = FormatContext->AvioClosep();
        return ret;
    }

    GFrame *GMuxer::GetVideoFrame2(GFrame *frame)
    {
        GFrame *VideoFrame = GetVideoFrame();

        /* check if we want to generate more frames */
        if (!HasMoreVideoFrames(10))
        {
            printf("return NULL;\n");
            return NULL;
        }

        /* when we pass a frame to the encoder, it may keep a reference to it
        * internally; make sure we do not overwrite it here */
        if (VideoFrame->MakeWritable() < 0)
        {
            printf("return nullptr;\n");
            return nullptr;
        }

        av_frame_ref(VideoFrame->GetHandle(), frame->GetHandle());

        VideoFrame->SetPTS(GetVideoNextPts());

        AddVideoNextPts(1);

        return VideoFrame;
    }

    GStream *GMuxer::NewStream()
    {
        GStream *stream = FormatContext->NewStream();

        Streams.Append(stream);

        return stream;
    }

    AVStream *GMuxer::GetStream(int Index) const
    {
        return FormatContext->GetStream(Index);
    }

    GStream *GMuxer::GetGStream(int Index) const
    {
        return Streams[Index];
    }

    int GMuxer::InterleavedWriteFrame(GPacket *pkt)
    {
        return FormatContext->InterleavedWriteFrame(pkt);
    }

    int GMuxer::AddVideoEncoder(enum AVCodecID CodecID, int BitRate, int Width, int Height,
                   AVRational TimeBase, AVPixelFormat PixelFormat, int GopSize)
    {
        GEncoder *Encoder = new GEncoder(CodecID);
        Encoder->SetBitRate(BitRate);
        Encoder->SetWidth(Width);
        Encoder->SetHeight(Height);
        Encoder->SetTimeBase(TimeBase);
        Encoder->SetGopSize(GopSize);
        Encoder->SetPixelFormat(PixelFormat);
        printf("AddVideoEncoder CodecID=%d /%d, BitRate=%d, Width=%d, Height=%d, TimeBase=%d/%d, PixelFormat=%d, GopSize=%d\n",
         (int)CodecID, (int)Encoder->GetCodecID(),
         BitRate, Width, Height,
         TimeBase.num, TimeBase.den,
         (int)PixelFormat, GopSize);
        printf("MaxBFrames = %d, MaxBDecision =  %d\n", Encoder->GetCodecContext()->GetMaxBFrames(), Encoder->GetCodecContext()->GetMaxBDecision());
        if (CodecID == AV_CODEC_ID_MPEG2VIDEO) {
            /* just for testing, we also add B-frames */
            VideoEncoder->SetMaxBFrames(Encoder->GetCodecContext()->GetMaxBFrames());
        }

        if (CodecID == AV_CODEC_ID_MPEG1VIDEO) {
            /* Needed to avoid using macroblocks in which some coeffs overflow.
             * This does not happen with normal video, it just happens here as
             * the motion of the chroma plane does not match the luma plane. */
            VideoEncoder->SetMaxBDecision(Encoder->GetCodecContext()->GetMaxBDecision());
        }

        Encoder->CodecOpen2();
        VideoEncoders[CodecID] = Encoder;
        return 0;
    }

    int GMuxer::AddAudioEncoder(enum AVCodecID CodecID, int BitRate, int SampleRate, AVChannelLayout *Layout)
    {
        int ret = 0;
        GEncoder *Encoder = new GEncoder(CodecID);

        printf("AddAudioEncoder CodecID=%d, BitRate=%d, SampleRate=%d, nb_channels=%d\n", (int)CodecID, BitRate, SampleRate, Layout->nb_channels);

        Encoder->SetBitRate(BitRate);

        const void *codec_config;
        //c->SetBitRate(64000);
        int out_num_configs = 0;
        ret = Encoder->GetSupportedConfig(NULL, AV_CODEC_CONFIG_SAMPLE_FORMAT,  0, &codec_config, &out_num_configs);
        if (ret < 0)
        {
            fprintf(stderr, "Failed to get supported sample formats\n");
            return -1;
        }

        const int *supported_sampleformats = (const int *)codec_config;
        for (int i = 0; i < out_num_configs; i++) {
            printf("supported_sampleformats %d\n", supported_sampleformats[i]);
        }
        //Encoder->SetTimeBase(25);
        Encoder->SetSampleFormat(codec_config ? *(const enum AVSampleFormat*)codec_config : AV_SAMPLE_FMT_FLTP);

        ret = Encoder->GetSupportedConfig(NULL, AV_CODEC_CONFIG_SAMPLE_RATE,  0, &codec_config, &out_num_configs);
        if (ret < 0) {
            fprintf(stderr, "Failed to get supported sample rates\n");
            return -1;
        }
        if (codec_config) {
            const int *supported_samplerates = (const int *)codec_config;

            Encoder->SetSampleRate(supported_samplerates[0]);
            for (int i = 0; i < out_num_configs; i++) {
                printf("supported_samplerates %d\n", supported_samplerates[i]);
                if (supported_samplerates[i] == SampleRate)
                    Encoder->SetSampleRate(SampleRate);
            }
        } else {
            Encoder->SetSampleRate(SampleRate);
        }

        /*
         * Encoder requires channel layout to be set
         */
        Encoder->ChannelLayoutCopy(Layout);

        Encoder->CodecOpen2();
        AudioEncoders[CodecID] = Encoder;
        return 0;
    }

    GEncoder *GMuxer::GetVideoEncoder(enum AVCodecID CodecID)
    {
        return VideoEncoders[CodecID];
    }

    GEncoder* GMuxer::GetAudioEncoder(enum AVCodecID CodecID)
    {
        return AudioEncoders[CodecID];
    }
}
