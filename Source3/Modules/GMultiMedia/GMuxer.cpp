#include <GMultiMedia/GMuxer.h>

#include <GMultiMedia/GPacket.h>
#include <GMultiMedia/GFormatContext.h>

#include <GMultiMedia/GCodec.h>
#include <GMultiMedia/GFrame.h>

#include "GMath/Types/GTransform.h"



namespace GMultiMedia
{
    GMuxer::GMuxer(GObject* Parent) : GObject(Parent)
    {

    }

    GMuxer::~GMuxer()
    {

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
        return VideoCodec;
    }

    GCodec *GMuxer::GetAudioCodec()
    {
        return AudioCodec;
    }

    GCodecContext *GMuxer::GetVideoCodecContext()
    {
        return VideoCodecContext;
    }

    GCodecContext *GMuxer::GetAudioCodecContext()
    {
        return AudioCodecContext;
    }


    int GMuxer::AddAudioCodecContext(int BitRate, int SampleRate, AVChannelLayout *Layout)
    {
        int ret = 0;

        GCodecContext *Obj = nullptr;

        AudioEncoder = new GEncoder();
        if (!AudioEncoder)
            return -1;

        Obj = AudioEncoder->GetEncoderContext();
        if (!Obj)
            return -1;
        AudioCodecContext = Obj;

        Obj->Alloc(AudioCodec);

        if (!Obj->GetHandle())
            return -1;

        Obj->SetBitRate(BitRate);

        const void *codec_config;
        //c->SetBitRate(64000);
        int out_num_configs = 0;
        ret = Obj->GetSupportedConfig(NULL, AV_CODEC_CONFIG_SAMPLE_FORMAT,  0, &codec_config, &out_num_configs);
        if (ret < 0)
        {
            fprintf(stderr, "Failed to get supported sample formats\n");
            return -1;
        }

        const int *supported_sampleformats = (const int *)codec_config;
        for (int i = 0; i < out_num_configs; i++) {
            printf("supported_sampleformats %d\n", supported_sampleformats[i]);
        }

        Obj->SetSampleFormat(codec_config ? *(const enum AVSampleFormat*)codec_config : AV_SAMPLE_FMT_FLTP);

        ret = Obj->GetSupportedConfig(NULL, AV_CODEC_CONFIG_SAMPLE_RATE,  0, &codec_config, &out_num_configs);
        if (ret < 0) {
            fprintf(stderr, "Failed to get supported sample rates\n");
            return -1;
        }
        if (codec_config) {
            const int *supported_samplerates = (const int *)codec_config;

            Obj->SetSampleRate(supported_samplerates[0]);
            for (int i = 0; i < out_num_configs; i++) {
                printf("supported_samplerates %d\n", supported_samplerates[i]);
                if (supported_samplerates[i] == SampleRate)
                    Obj->SetSampleRate(SampleRate);
            }
        } else {
            Obj->SetSampleRate(SampleRate);
        }

        /*
         * Encoder requires channel layout to be set
         */
        Obj->ChannelLayoutCopy(Layout);
        return 0;
    }
#if 1
    int GMuxer::AddAudioCodecContext(const AVCodec *Codec, int BitRate, int SampleRate, AVChannelLayout *Layout)
    {
        int ret = 0;

        GCodecContext *Obj = nullptr;

        AudioEncoder = new GEncoder();
        if (!AudioEncoder)
            return -1;

        Obj = AudioEncoder->GetEncoderContext();
        if (!Obj)
            return -1;
        AudioCodecContext = Obj;

        Obj->Alloc(Codec);

        if (!Obj->GetHandle())
            return -1;

        Obj->SetBitRate(BitRate);

        const void *codec_config;
        //c->SetBitRate(64000);
        int out_num_configs = 0;
        ret = Obj->GetSupportedConfig(NULL, AV_CODEC_CONFIG_SAMPLE_FORMAT,  0, &codec_config, &out_num_configs);
        if (ret < 0)
        {
            fprintf(stderr, "Failed to get supported sample formats\n");
            return -1;
        }

        const int *supported_sampleformats = (const int *)codec_config;
        for (int i = 0; i < out_num_configs; i++) {
            printf("supported_sampleformats %d\n", supported_sampleformats[i]);
        }

        Obj->SetSampleFormat(codec_config ? *(const enum AVSampleFormat*)codec_config : AV_SAMPLE_FMT_FLTP);

        ret = Obj->GetSupportedConfig(NULL, AV_CODEC_CONFIG_SAMPLE_RATE,  0, &codec_config, &out_num_configs);
        if (ret < 0) {
            fprintf(stderr, "Failed to get supported sample rates\n");
            return -1;
        }
        if (codec_config) {
            const int *supported_samplerates = (const int *)codec_config;

            Obj->SetSampleRate(supported_samplerates[0]);
            for (int i = 0; i < out_num_configs; i++) {
                printf("supported_samplerates %d\n", supported_samplerates[i]);
                if (supported_samplerates[i] == SampleRate)
                    Obj->SetSampleRate(SampleRate);
            }
        } else {
            Obj->SetSampleRate(SampleRate);
        }

        /*
         * Encoder requires channel layout to be set
         */
        Obj->ChannelLayoutCopy(Layout);
        return 0;
    }
#endif
    int GMuxer::AddVideoCodecContext(int BitRate, int Width, int Height,
                   AVRational TimeBase, AVPixelFormat PixelFormat, int GopSize, int MaxBFrames, int MaxBDecision)
    {
        // return AddVideoCodecContext(VideoCodec->GetHandle(), VideoCodecID, BitRate, Width, Height, TimeBase, PixelFormat, GopSize, MaxBFrames, MaxBDecision);

        GCodecContext *Obj = nullptr;

        VideoEncoder = new GEncoder();
        if (!VideoEncoder)
            return -1;

        Obj = VideoEncoder->GetEncoderContext();
        if (!Obj)
            return -1;

        VideoCodecContext = Obj;

        Obj->Alloc(VideoCodec->GetHandle());

        if (!Obj->GetHandle())
            return -1;

        Obj->GetHandle()->codec_id = VideoCodecID;

        //Obj->SetBitRate(BitRate);
        /* Resolution must be a multiple of two. */
        Obj->SetWidth(Width);
        Obj->SetHeight(Height);
        Obj->SetTimeBase(TimeBase);
        Obj->SetGopSize(GopSize);
        // 不设置会报错: Invalid video pixel format: -1
        Obj->SetPixelFormat(PixelFormat);

        if (Obj->GetHandle()->codec_id == AV_CODEC_ID_MPEG2VIDEO) {
            /* just for testing, we also add B-frames */
            Obj->SetMaxBFrames(MaxBFrames);
        }

        if (Obj->GetHandle()->codec_id == AV_CODEC_ID_MPEG1VIDEO) {
            /* Needed to avoid using macroblocks in which some coeffs overflow.
             * This does not happen with normal video, it just happens here as
             * the motion of the chroma plane does not match the luma plane. */
            Obj->SetMaxBDecision(MaxBDecision);
        }

        //CodecContexts.Append(Obj);

        return 0;
    }
#if 1
    int GMuxer::AddVideoCodecContext(const AVCodec *Codec, enum AVCodecID codec_id, int BitRate, int Width, int Height,
           AVRational TimeBase, AVPixelFormat PixelFormat, int GopSize, int MaxBFrames, int MaxBDecision)
    {
       //GCodecContext *Obj = new GCodecContext();
       //if (!Obj)
       //    return -1;

        GCodecContext *Obj = nullptr;

        VideoEncoder = new GEncoder();
        if (!VideoEncoder)
            return -1;

        Obj = VideoEncoder->GetEncoderContext();
        if (!Obj)
            return -1;

        VideoCodecContext = Obj;

        Obj->Alloc(Codec);

        if (!Obj->GetHandle())
            return -1;

        Obj->GetHandle()->codec_id = codec_id;

        //Obj->SetBitRate(BitRate);
        /* Resolution must be a multiple of two. */
        Obj->SetWidth(Width);
        Obj->SetHeight(Height);
        Obj->SetTimeBase(TimeBase);
        Obj->SetGopSize(GopSize);
        // 不设置会报错: Invalid video pixel format: -1
        Obj->SetPixelFormat(PixelFormat);

        if (Obj->GetHandle()->codec_id == AV_CODEC_ID_MPEG2VIDEO) {
            /* just for testing, we also add B-frames */
            Obj->SetMaxBFrames(MaxBFrames);
        }

        if (Obj->GetHandle()->codec_id == AV_CODEC_ID_MPEG1VIDEO) {
            /* Needed to avoid using macroblocks in which some coeffs overflow.
             * This does not happen with normal video, it just happens here as
             * the motion of the chroma plane does not match the luma plane. */
            Obj->SetMaxBDecision(MaxBDecision);
        }

        return 0;
    }
#endif
    // GStream* GMuxer::GetLastStream()
    // {
    //     return nullptr;
    //     //return Streams.Last();
    // }

    //int GMuxer::WriteVideoFrame(AVFrame *frame)
    //{
    //   //if (!frame)
    //   //    return 0;
    //    return WriteFrame(FormatContext, VideoCodecContext, VideoStream, frame, VideoPacket);
    //}

    int GMuxer::WriteVideoFrame(GFrame *frame)
    {
        /*
         * frame为空的时候, 还是要第用WriteFrame, ffmpeg需要, 不调用就会报错
         */
        if (!frame)
            return WriteFrame(VideoEncoder, FormatContext, VideoCodecContext, VideoStream, nullptr, VideoPacket);
        return WriteFrame(VideoEncoder, FormatContext, VideoCodecContext, VideoStream, frame, VideoPacket);
    }

    //int GMuxer::WriteAudioFrame(AVFrame *frame)
    //{
    //    return WriteFrame(FormatContext, AudioCodecContext, AudioStream, frame, AudioPacket);
    //}

    int GMuxer::WriteAudioFrame(GFrame *frame)
    {
        /*
         * frame为空的时候, 还是要第用WriteFrame, ffmpeg需要, 不调用就会报错
         */
        if (!frame)
            return WriteFrame(AudioEncoder, FormatContext, AudioCodecContext, AudioStream, nullptr, AudioPacket);
        return WriteFrame(AudioEncoder, FormatContext, AudioCodecContext, AudioStream, frame, AudioPacket);
    }

    int GMuxer::WriteFrame(GEncoder *Encoder, GFormatContext *fmt_ctx, GCodecContext *c, GStream *st, GFrame *frame, GPacket *pkt)
    {
       // printf("c = %p\n", c);
        printf("Encoder = %p\n", Encoder);
#if 1
        DecodedDataHandle handler = [fmt_ctx](GPacket *pkt) -> int {
            return fmt_ctx->InterleavedWriteFrame(pkt);
        };
      //  printf("debug 1\n");
        return Encoder->EncodeFrame(fmt_ctx, st, frame, pkt, handler);
      //  printf("debug 2\n");
#endif
        int ret;

        // send the frame to the encoder
        ret = c->SendFrame(frame);
        if (ret < 0) {
            fprintf(stderr, "Error sending a frame to the encoder: %d\n", ret);
            return -1;

        }

        while (ret >= 0) {
            // Read encoded data from the encoder.
            ret = c->ReceivePacket(pkt);
            if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF)
                break;
            else if (ret < 0) {
                return -1;
            }

            /* rescale output packet timestamp values from codec to stream timebase */
            pkt->RescaleTs(c->GetTimeBase(), st->GetTimeBase());
            pkt->SetStreamIndex(st->GetIndex());

            /* Write the compressed frame to the media file. */
            //log_packet(fmt_ctx->GetHandle(), pkt->GetHandle());

            ret = fmt_ctx->InterleavedWriteFrame(pkt);
            // ret = av_interleaved_write_frame(fmt_ctx->GetHandle(), pkt->GetHandle());
            /* pkt is now blank (av_interleaved_write_frame() takes ownership of
             * its contents and resets pkt), so that no unreferencing is necessary.
             * This would be different if one used av_write_frame(). */
            if (ret < 0) {
                // fprintf(stderr, "Error while writing output packet: %s\n", av_err2str(ret));
                return -1;
            }
        }

        return ret == AVERROR_EOF ? 1 : 0;
    }

    int GMuxer::AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename)
    {
        int ret = -1;
        if (!FormatContext)
        {
            FormatContext = new GFormatContext();
            ret = FormatContext->AllocOutputContext2(oformat, format_name, filename);
            if (!VideoCodec)
            {
                VideoCodecID = FormatContext->GetHandle()->oformat->video_codec;
                VideoCodec = new GCodec();
                VideoCodec->FindEncoder(VideoCodecID);
            }
            if (!AudioCodec)
            {
                AudioCodecID = FormatContext->GetHandle()->oformat->audio_codec;
                AudioCodec = new GCodec();
                AudioCodec->FindEncoder(AudioCodecID);
            }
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
        VideoFrame =  AllocFrame(VideoCodecContext->GetHandle()->pix_fmt,
                                    VideoCodecContext->GetHandle()->width,
                                    VideoCodecContext->GetHandle()->height);
        return 0;
    }

    int GMuxer::AllocVideoTmpFrame(enum AVPixelFormat PixelFormat)
    {
        VideoTmpFrame =  AllocFrame(PixelFormat,
                                    VideoCodecContext->GetHandle()->width,
                                    VideoCodecContext->GetHandle()->height);
        return 0;
    }

    int GMuxer::AllocAudioFrame(int nb_samples)
    {
        AudioFrame = GMuxer::AllocAudioFrame(AudioCodecContext->GetSampleFormat(),
                                             &AudioCodecContext->GetHandle()->ch_layout,
                                             AudioCodecContext->GetSampleRate(),
                                             nb_samples);
        return 0;
    }

    int GMuxer::AllocAudioTmpFrame(enum AVSampleFormat SampleFormat, int nb_samples)
    {
        AudioTmpFrame = GMuxer::AllocAudioFrame(SampleFormat,
                                                &AudioCodecContext->GetHandle()->ch_layout,
                                                AudioCodecContext->GetSampleRate(),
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
        int ret = 0;
        AVDictionary *opt_arg = nullptr;
        AVDictionary *opt = nullptr;
        av_dict_copy(&opt, opt_arg, 0);
        ret = VideoCodecContext->CodecOpen2(VideoCodec, &opt);
        av_dict_free(&opt);
        if (ret < 0) {
          //  fprintf(stderr, "Could not open video codec: %s\n", av_err2str(ret));
        }
        return ret;
    }

    int GMuxer::OpenAudioCodec()
    {
        int ret = 0;
        AVDictionary *opt_arg = nullptr;
        AVDictionary *opt = nullptr;
        av_dict_copy(&opt, opt_arg, 0);
        ret = AudioCodecContext->CodecOpen2(AudioCodec, &opt);
        av_dict_free(&opt);
        if (ret < 0) {
            //  fprintf(stderr, "Could not open video codec: %s\n", av_err2str(ret));
        }
        return ret;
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
        if (av_compare_ts(GetVideoNextPts(), GetVideoCodecContext()->GetTimeBase(), ts_b, tb_b) > 0)
            return false;
        return true;
    }

    GBool GMuxer::HasMoreAudioFrames(GInt64 ts_b)
    {
        AVRational tb_b = { 1, 1 };
        if (av_compare_ts(GetAudioNextPts(), GetAudioCodecContext()->GetTimeBase(), ts_b, tb_b) > 0)
            return false;
        return true;
    }

    GBool GMuxer::IsVideoNext()
    {
        if (av_compare_ts(GetVideoNextPts(), GetVideoCodecContext()->GetTimeBase(),
                          GetAudioNextPts(), GetAudioCodecContext()->GetTimeBase()) <= 0)
            return true;
        return false;
    }

    int GMuxer::SwrConvertAudio(int out_count)
    {
        return SwrContext->SwrConvert(AudioFrame->GetHandle()->data, out_count,
                         (const uint8_t **)AudioTmpFrame->GetHandle()->data, AudioTmpFrame->GetHandle()->nb_samples);
    }

    void GMuxer::AddGlobalHeader()
    {
        /* Some formats want stream headers to be separate. */
        if (NeedGlobalHeader())
        {
            printf("need global header\n");
            if (VideoCodecContext)
                VideoCodecContext->GetHandle()->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
            if (AudioCodecContext)
                AudioCodecContext->GetHandle()->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
        }
        else
            printf("do not need global header\n");
    }

    GBool GMuxer::NeedGlobalHeader()
    {
        if (FormatContext->GetHandle()->oformat->flags & AVFMT_GLOBALHEADER)
            return true;
        return false;
    }

    GBool GMuxer::HasVideoCodec()
    {
       if (FormatContext->GetHandle()->oformat->video_codec != AV_CODEC_ID_NONE)
           return true;
        return false;
    }

    GBool GMuxer::HasAudioCodec()
    {
        if (FormatContext->GetHandle()->oformat->audio_codec != AV_CODEC_ID_NONE)
            return true;
        return false;
    }

     int GMuxer::InitVideo(int BitRate, int Width, int Height,  int FrameRate, AVPixelFormat PixelFormat, int GopSize, int MaxBFrames, int MaxBDecision)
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
        if (AddVideoCodecContext(BitRate, Width, Height, GetVideoStream()->GetTimeBase(), PixelFormat, GopSize,  MaxBFrames, MaxBDecision))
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
        if (GetVideoCodecContext()->GetPixelFormat() != PixelFormat) {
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

    int GMuxer::InitAudio(int BitRate, int SampleRate, AVChannelLayout *Layout, int FrameRate)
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
        if (AddAudioCodecContext(64000, 44100, &CL))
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
        av_opt_set_chlayout  (GetSwrContext()->GetHandle(), "in_chlayout",       &GetAudioCodecContext()->GetHandle()->ch_layout,      0);
        av_opt_set_int       (GetSwrContext()->GetHandle(), "in_sample_rate",     GetAudioCodecContext()->GetSampleRate(),    0);
        av_opt_set_sample_fmt(GetSwrContext()->GetHandle(), "in_sample_fmt",      AV_SAMPLE_FMT_S16, 0);
        av_opt_set_chlayout  (GetSwrContext()->GetHandle(), "out_chlayout",       &GetAudioCodecContext()->GetHandle()->ch_layout,      0);
        av_opt_set_int       (GetSwrContext()->GetHandle(), "out_sample_rate",    GetAudioCodecContext()->GetSampleRate(),    0);
        av_opt_set_sample_fmt(GetSwrContext()->GetHandle(), "out_sample_fmt",     GetAudioCodecContext()->GetSampleFormat(),     0);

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
            if (AudioCodecContext)
                AudioCodecContext->GetHandle()->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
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
            if (VideoCodecContext)
                VideoCodecContext->GetHandle()->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
        }
        else
            printf("do not need global header\n");
    }

    void GMuxer::Free()
    {
        VideoCodecContext->Free();
        VideoFrame->Free();
        VideoPacket->Free();
        VideoTmpFrame->Free();
        SwsContext->Free();

        AudioCodecContext->Free();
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
}
