
/**
 * @file libavformat muxing API usage example
 * @example mux.c
 *
 * Generate a synthetic audio and video signal and mux them to a media file in
 * any supported libavformat format. The default codecs are used.
 */
 
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include <GMultiMedia/GCodecContext.h>
#include <GMultiMedia/GFormatContext.h>
#include <GMultiMedia/GCodec.h>
#include <GMultiMedia/GFrame.h>
#include <GMultiMedia/GPacket.h>
#include <GMultiMedia/GEncoder.h>
#include <GMultiMedia/GDecoder.h>
#include <GMultiMedia/GMuxer.h>
#include <GMultiMedia/GStream.h>
#include <GMultiMedia/GSwsContext.h>
#include <GMultiMedia/GSwrContext.h>
#include <GMultiMedia/GMuxer.h>

using namespace GMultiMedia;

extern  "C" {
    #include <libavutil/avassert.h>
    #include <libavutil/channel_layout.h>
    #include <libavutil/opt.h>
    #include <libavutil/mathematics.h>
    #include <libavutil/timestamp.h>
    #include <libavcodec/avcodec.h>
    #include <libavformat/avformat.h>
    #include <libswscale/swscale.h>
    #include <libswresample/swresample.h>
 }
 
#define STREAM_DURATION   10.0
#define STREAM_FRAME_RATE 25 /* 25 images/s */
#define STREAM_PIX_FMT    AV_PIX_FMT_YUV420P /* default pix_fmt */
 
#define SCALE_FLAGS SWS_BICUBIC
 
// a wrapper around a single output AVStream
typedef struct OutputStream {
    GStream *st;
    GCodecContext *enc;
 
    /* pts of the next frame that will be generated */
    int64_t next_pts;
    int samples_count;
 
    GFrame *frame;
    GFrame *tmp_frame;

    GPacket *tmp_pkt;

    float t, tincr, tincr2;

    GSwsContext *sws_ctx;
    GSwrContext *swr_ctx;
} OutputStream;

static GMuxer *Muxer = NULL;

static void log_packet(const AVFormatContext *fmt_ctx, const AVPacket *pkt)
{
    AVRational *time_base = &fmt_ctx->streams[pkt->stream_index]->time_base;

    //printf("pts:%s pts_time:%s dts:%s dts_time:%s duration:%s duration_time:%s stream_index:%d\n",
    //       av_ts2str(pkt->pts), av_ts2timestr(pkt->pts, time_base),
    //       av_ts2str(pkt->dts), av_ts2timestr(pkt->dts, time_base),
    //       av_ts2str(pkt->duration), av_ts2timestr(pkt->duration, time_base),
    //       pkt->stream_index);
}

static int write_frame(GFormatContext *fmt_ctx, GCodecContext *c,
                       GStream *st, AVFrame *frame, GPacket *pkt)
{
    int ret;

    // send the frame to the encoder
    ret = c->SendFrame(frame);
    if (ret < 0) {
        return -1;
      // fprintf(stderr, "Error sending a frame to the encoder: %s\n",
      //         av_err2str(ret));
    }

    while (ret >= 0) {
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
        log_packet(fmt_ctx->GetHandle(), pkt->GetHandle());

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

/* Add an output stream. */
static int add_stream(OutputStream *ost, GFormatContext *oc,
                       const AVCodec **codec,
                       enum AVCodecID codec_id)
{
    AVRational ra;
    int ret;

    /* find the encoder */
    *codec = avcodec_find_encoder(codec_id);
    if (!(*codec)) {
        fprintf(stderr, "Could not find encoder for '%s'\n",
                avcodec_get_name(codec_id));
        return -1;
    }
    GCodecContext *c = nullptr;
   //if (Muxer->AddCodecContext(*codec))
   //{
   //    fprintf(stderr, "Could not alloc an encoding context\n");
   //    return -1;
   //}
   //c = Muxer->GetLastCodecContext();

    ost->tmp_pkt = new GPacket();
    ost->tmp_pkt->Alloc();
    if (!ost->tmp_pkt) {
        fprintf(stderr, "Could not allocate AVPacket\n");
        return -1;
    }

    if (Muxer->AddStream(oc))
    {
        fprintf(stderr, "Could not allocate stream\n");
        return -1;
    }
    ost->st = Muxer->GetLastStream();

    switch ((*codec)->type) {
    case AVMEDIA_TYPE_AUDIO: {
        if (Muxer->AddCodecContext(*codec))
        {
            fprintf(stderr, "Could not alloc an encoding context\n");
            return -1;
        }
        c = Muxer->GetLastCodecContext();

        const void *codec_config;
        c->SetBitRate(64000);
       int out_num_configs = 0;
        ret = c->GetSupportedConfig(NULL, AV_CODEC_CONFIG_SAMPLE_FORMAT,  0, &codec_config, &out_num_configs);
        if (ret < 0) {
            fprintf(stderr, "Failed to get supported sample formats\n");
            return -1;
        }

        const int *supported_sampleformats = (const int *)codec_config;
        for (int i = 0; i < out_num_configs; i++) {
            printf("supported_sampleformats %d\n", supported_sampleformats[i]);
        }

        c->SetSampleFormat(codec_config ? *(const enum AVSampleFormat*)codec_config : AV_SAMPLE_FMT_FLTP);
        ret = c->GetSupportedConfig(NULL, AV_CODEC_CONFIG_SAMPLE_RATE,  0, &codec_config, &out_num_configs);
        if (ret < 0) {
            fprintf(stderr, "Failed to get supported sample rates\n");
            return -1;
        }
        if (codec_config) {
            const int *supported_samplerates = (const int *)codec_config;

            c->SetSampleRate(supported_samplerates[0]);
           for (int i = 0; i < out_num_configs; i++) {
                printf("supported_samplerates %d\n", supported_samplerates[i]);
                if (supported_samplerates[i] == 44100)
                    c->SetSampleRate(44100);
            }
        } else {
            c->SetSampleRate(44100);
        }

        AVChannelLayout CL = AV_CHANNEL_LAYOUT_STEREO;
        c->ChannelLayoutCopy(&CL);

        ra = { 1, STREAM_FRAME_RATE };
        ost->st->SetTimeBase(ra);
        break;
    }

    case AVMEDIA_TYPE_VIDEO:

        ost->st->SetTimeBase(STREAM_FRAME_RATE);

        //if (Muxer->AddCodecContext(*codec))
        if (Muxer->AddVideoCodecContext(*codec, codec_id, 400000, 352, 288,
            ost->st->GetTimeBase(), STREAM_PIX_FMT, 12,  2, 2))
        {
            fprintf(stderr, "Could not alloc an encoding context\n");
            return -1;
        }


        c = Muxer->GetLastCodecContext();

#if 0

        c->GetHandle()->codec_id = codec_id;

        c->SetBitRate(400000);
        /* Resolution must be a multiple of two. */
        c->SetWidth(352);
        c->SetHeight(288);
        c->SetTimeBase(ost->st->GetTimeBase());
        c->SetGopSize(12);
        c->SetPixelFormat(STREAM_PIX_FMT);
        if (c->GetHandle()->codec_id == AV_CODEC_ID_MPEG2VIDEO) {
            /* just for testing, we also add B-frames */
            c->SetMaxBFrames(2);
        }
        if (c->GetHandle()->codec_id == AV_CODEC_ID_MPEG1VIDEO) {
            /* Needed to avoid using macroblocks in which some coeffs overflow.
             * This does not happen with normal video, it just happens here as
             * the motion of the chroma plane does not match the luma plane. */
            c->SetMaxBDecision(2);
        }
#endif

        break;

    default:
        break;
    }

    ost->enc = c;

    /* Some formats want stream headers to be separate. */
    if (oc->GetHandle()->oformat->flags & AVFMT_GLOBALHEADER)
        c->GetHandle()->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;

    return 0;
}

/**************************************************************/
/* audio output */

static GFrame *alloc_audio_frame(enum AVSampleFormat sample_fmt,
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

static int open_audio(GFormatContext *oc, const AVCodec *codec,
                       OutputStream *ost, AVDictionary *opt_arg)
{
    GCodecContext *c;
    int nb_samples;
    int ret;
    AVDictionary *opt = NULL;

    c = ost->enc;

    /* open it */
    av_dict_copy(&opt, opt_arg, 0);
    ret = c->CodecOpen2(codec, &opt);
    av_dict_free(&opt);
    if (ret < 0) {
        //fprintf(stderr, "Could not open audio codec: %s\n", av_err2str(ret));
        return -1;
    }

    /* init signal generator */
    ost->t     = 0;
    ost->tincr = 2 * M_PI * 110.0 / c->GetHandle()->sample_rate;
    /* increment frequency by 110 Hz per second */
    ost->tincr2 = 2 * M_PI * 110.0 / c->GetHandle()->sample_rate / c->GetHandle()->sample_rate;

    //根据编码器是否支持可变帧大小走不同分支。
    if (c->GetHandle()->codec->capabilities & AV_CODEC_CAP_VARIABLE_FRAME_SIZE)
        nb_samples = 10000;
    else
        nb_samples = c->GetFrameSize();

    ost->frame     = alloc_audio_frame(c->GetHandle()->sample_fmt, &c->GetHandle()->ch_layout,
                                       c->GetHandle()->sample_rate, nb_samples);
    ost->tmp_frame = alloc_audio_frame(AV_SAMPLE_FMT_S16, &c->GetHandle()->ch_layout,
                                       c->GetHandle()->sample_rate, nb_samples);

    /* copy the stream parameters to the muxer */
    //ret = avcodec_parameters_from_context(ost->st->GetHandle()->codecpar, c->GetHandle());
    ret = ost->st->CodecParametersFromContext(c->GetHandle());
    if (ret < 0) {
        fprintf(stderr, "Could not copy the stream parameters\n");
        return -1;
    }

    /* create resampler context */
    ost->swr_ctx = new GSwrContext();
    ost->swr_ctx->Alloc();
    if (!ost->swr_ctx) {
        fprintf(stderr, "Could not allocate resampler context\n");
        return -1;
    }

    /* set options */
    av_opt_set_chlayout  (ost->swr_ctx->GetHandle(), "in_chlayout",       &c->GetHandle()->ch_layout,      0);
    av_opt_set_int       (ost->swr_ctx->GetHandle(), "in_sample_rate",     c->GetHandle()->sample_rate,    0);
    av_opt_set_sample_fmt(ost->swr_ctx->GetHandle(), "in_sample_fmt",      AV_SAMPLE_FMT_S16, 0);
    av_opt_set_chlayout  (ost->swr_ctx->GetHandle(), "out_chlayout",      &c->GetHandle()->ch_layout,      0);
    av_opt_set_int       (ost->swr_ctx->GetHandle(), "out_sample_rate",    c->GetHandle()->sample_rate,    0);
    av_opt_set_sample_fmt(ost->swr_ctx->GetHandle(), "out_sample_fmt",     c->GetHandle()->sample_fmt,     0);

    /* initialize the resampling context */
    if ((ret = ost->swr_ctx->Init()) < 0) {
   // if ((ret = swr_init(ost->swr_ctx->GetHandle())) < 0) {
        fprintf(stderr, "Failed to initialize the resampling context\n");
        return -1;
    }

    return 0;
}

/* Prepare a 16 bit dummy audio frame of 'frame_size' samples and
 * 'nb_channels' channels. */
static AVFrame *get_audio_frame(OutputStream *ost)
{
    AVFrame *frame = ost->tmp_frame->GetHandle();
    int j, i, v;
    int16_t *q = (int16_t*)frame->data[0];
    AVRational ra = { 1, 1 };
    /* check if we want to generate more frames */
    if (av_compare_ts(ost->next_pts, ost->enc->GetHandle()->time_base,
                      STREAM_DURATION, ra) > 0)
        return NULL;

    for (j = 0; j <frame->nb_samples; j++) {
        v = (int)(sin(ost->t) * 10000);
        for (i = 0; i < ost->enc->GetHandle()->ch_layout.nb_channels; i++)
            *q++ = v;
        ost->t     += ost->tincr;
        ost->tincr += ost->tincr2;
    }

    frame->pts = ost->next_pts;
    ost->next_pts  += frame->nb_samples;

    return frame;
}

/*
 * encode one audio frame and send it to the muxer
 * return 1 when encoding is finished, 0 otherwise
 */
static int write_audio_frame(GFormatContext *oc, OutputStream *ost)
{
    GCodecContext *c;
    AVFrame *frame;
    int ret;
    int dst_nb_samples;

    c = ost->enc;

    frame = get_audio_frame(ost);

    if (frame) {
        /* convert samples from native format to destination codec format, using the resampler */
        /* compute destination number of samples */
        //dst_nb_samples = swr_get_delay(ost->swr_ctx->GetHandle(), c->GetHandle()->sample_rate) + frame->nb_samples;
        dst_nb_samples = ost->swr_ctx->SwrGetDelay(c->GetHandle()->sample_rate) + frame->nb_samples;
        av_assert0(dst_nb_samples == frame->nb_samples);

        /* when we pass a frame to the encoder, it may keep a reference to it
         * internally;
         * make sure we do not overwrite it here
         */
        //ret = av_frame_make_writable(ost->frame->GetHandle());
        ret = ost->frame->MakeWritable();
        if (ret < 0)
            return -1;

        /* convert to destination format */
        //ret = swr_convert(ost->swr_ctx->GetHandle(),
        //                  ost->frame->GetHandle()->data, dst_nb_samples,
        //                  (const uint8_t **)frame->data, frame->nb_samples);
        ret = ost->swr_ctx->SwrConvert(ost->frame->GetHandle()->data, dst_nb_samples,
                         (const uint8_t **)frame->data, frame->nb_samples);
        if (ret < 0) {
            fprintf(stderr, "Error while converting\n");
            return -1;
        }
        frame = ost->frame->GetHandle();
        AVRational ra = {1, c->GetHandle()->sample_rate};
        frame->pts = av_rescale_q(ost->samples_count, ra, c->GetHandle()->time_base);
        ost->samples_count += dst_nb_samples;
    }

    return write_frame(oc, c, ost->st, frame, ost->tmp_pkt);
}

/**************************************************************/
/* video output */

static GFrame *alloc_frame(enum AVPixelFormat pix_fmt, int width, int height)
{
    GFrame *frame = new GFrame();
    int ret;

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

static int open_video(GFormatContext *oc, const AVCodec *codec,
                       OutputStream *ost, AVDictionary *opt_arg)
{
    int ret;
    GCodecContext *c = ost->enc;
    AVDictionary *opt = NULL;

    av_dict_copy(&opt, opt_arg, 0);

    /* open the codec */
    //ret = avcodec_open2(c->GetHandle(), codec, &opt);
    ret = c->CodecOpen2(codec, &opt);
    av_dict_free(&opt);
    if (ret < 0) {
        //fprintf(stderr, "Could not open video codec: %s\n", av_err2str(ret));
        return -1;
    }

    /* allocate and init a reusable frame */
    ost->frame = alloc_frame(c->GetHandle()->pix_fmt, c->GetHandle()->width, c->GetHandle()->height);
    if (!ost->frame) {
        fprintf(stderr, "Could not allocate video frame\n");
        return -1;
    }

    /* If the output format is not YUV420P, then a temporary YUV420P
     * picture is needed too. It is then converted to the required
     * output format. */
    ost->tmp_frame = NULL;
    if (c->GetHandle()->pix_fmt != AV_PIX_FMT_YUV420P) {
        ost->tmp_frame = alloc_frame(AV_PIX_FMT_YUV420P, c->GetHandle()->width, c->GetHandle()->height);
        if (!ost->tmp_frame) {
            fprintf(stderr, "Could not allocate temporary video frame\n");
            return -1;
        }
    }

    /* copy the stream parameters to the muxer */
   // ret = avcodec_parameters_from_context(ost->st->GetHandle()->codecpar, c->GetHandle());
    ret = ost->st->CodecParametersFromContext(c);
    if (ret < 0) {
        fprintf(stderr, "Could not copy the stream parameters\n");
        return -1;
    }

    return 0;
}

/* Prepare a dummy image. */
static void fill_yuv_image(GFrame *frame, int frame_index,
                           int width, int height)
{
    int x, y, i;

    i = frame_index;

    /* Y */
    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++)
            frame->SetChannel(x, y, 0,  x + y + i * 3);

    /* Cb and Cr */
    for (y = 0; y < height / 2; y++) {
        for (x = 0; x < width / 2; x++) {
            frame->SetChannel(x, y, 1,  128 + y + i * 2);
            frame->SetChannel(x, y, 2,  64 + x + i * 5);
        }
    }

#if 0
    /* Y */
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            if (x < width / 2)
                frame->SetChannel(x, y, 0, 81);  // 红
            else
                frame->SetChannel(x, y, 0, 145);  // 绿
        }
    }

    /* Cb and Cr */
    for (y = 0; y < height / 2; y++) {
        for (x = 0; x < width / 2; x++) {
            if (x < width / 4) {
                // 左半部分 -> 红
                frame->SetChannel(x, y, 1, 90);  // 红
                frame->SetChannel(x, y, 2, 240);  // 红
            } else {
                // 右半部分 -> 绿
                frame->SetChannel(x, y, 1, 54);  // 红
                frame->SetChannel(x, y, 2, 34);  // 红
            }
        }
    }
#endif
}

static AVFrame *get_video_frame(OutputStream *ost)
{
    GCodecContext *c = ost->enc;
    AVRational ra = {1, 1};
    /* check if we want to generate more frames */
    if (av_compare_ts(ost->next_pts, c->GetHandle()->time_base,
                      STREAM_DURATION, ra) > 0)
        return NULL;

    /* when we pass a frame to the encoder, it may keep a reference to it
     * internally; make sure we do not overwrite it here */
    if (ost->frame->MakeWritable() < 0)
        return nullptr;

    if (c->GetHandle()->pix_fmt != AV_PIX_FMT_YUV420P) {
        /* as we only generate a YUV420P picture, we must convert it
         * to the codec pixel format if needed */
        if (!ost->sws_ctx) {
            ost->sws_ctx = new GSwsContext();
            ost->sws_ctx->SwsGetContext(c->GetHandle()->width, c->GetHandle()->height,
                                          AV_PIX_FMT_YUV420P,
                                          c->GetHandle()->width, c->GetHandle()->height,
                                          c->GetHandle()->pix_fmt,
                                          SCALE_FLAGS, NULL, NULL, NULL);
            if (!ost->sws_ctx) {
                fprintf(stderr,
                        "Could not initialize the conversion context\n");
                return nullptr;
            }
        }
        fill_yuv_image(ost->tmp_frame, ost->next_pts, c->GetHandle()->width, c->GetHandle()->height);
       // sws_scale(ost->sws_ctx->GetHandle(), (const uint8_t * const *) ost->tmp_frame->GetHandle()->data,
       //           ost->tmp_frame->GetHandle()->linesize, 0, c->GetHandle()->height, ost->frame->GetHandle()->data,
       //           ost->frame->GetHandle()->linesize);

        ost->sws_ctx->SwsScale((const uint8_t * const *) ost->tmp_frame->GetHandle()->data,
              ost->tmp_frame->GetHandle()->linesize, 0, c->GetHandle()->height, ost->frame->GetHandle()->data,
              ost->frame->GetHandle()->linesize);
    } else {
        fill_yuv_image(ost->frame, ost->next_pts, c->GetHandle()->width, c->GetHandle()->height);
    }

    //ost->frame->GetHandle()->pts = ost->next_pts++;

    ost->frame->SetPTS(ost->next_pts++);

    return ost->frame->GetHandle();
}

/*
 * encode one video frame and send it to the muxer
 * return 1 when encoding is finished, 0 otherwise
 */
static int write_video_frame(GFormatContext *oc, OutputStream *ost)
{
    return write_frame(oc, ost->enc, ost->st, get_video_frame(ost), ost->tmp_pkt);
}

static void close_stream(GFormatContext *oc, OutputStream *ost)
{
    ost->enc->Free();
    ost->frame->Free();
    ost->tmp_frame->Free();
    ost->tmp_pkt->Free();
    ost->sws_ctx->Free();
}
 
/**************************************************************/
/* media file output */
 
int TestFFMpeg(int argc, char **argv)
{
    OutputStream video_st = { 0 }, audio_st = { 0 };
    const AVOutputFormat *fmt;
    const char *filename;
    //AVFormatContext *oc;
    Muxer = new GMuxer();
    GFormatContext *oc = new GFormatContext();
    const AVCodec *audio_codec, *video_codec;
    int ret;
    int have_video = 0, have_audio = 0;
    int encode_video = 0, encode_audio = 0;
    AVDictionary *opt = NULL;
    int i;
 
    if (argc < 2) {
        printf("usage: %s output_file\n"
               "API example program to output a media file with libavformat.\n"
               "This program generates a synthetic audio and video stream, encodes and\n"
               "muxes them into a file named output_file.\n"
               "The output format is automatically guessed according to the file extension.\n"
               "Raw images can also be output by using '%%d' in the filename.\n"
               "\n", argv[0]);
        return 1;
    }
 
    filename = argv[1];
    for (i = 2; i+1 < argc; i+=2) {

        if (!strcmp(argv[i], "-flags") || !strcmp(argv[i], "-fflags"))
            av_dict_set(&opt, argv[i]+1, argv[i+1], 0);
    }
 
    /* allocate the output media context */
    oc->AllocOutputContext2(NULL, NULL, filename);
    if (!oc) {
        printf("Could not deduce output format from file extension: using MPEG.\n");
        oc->AllocOutputContext2(NULL, "mpeg", filename);
    }
    if (!oc)
        return 1;
 
    fmt = oc->GetHandle()->oformat;
 
    /* Add the audio and video streams using the default format codecs
     * and initialize the codecs. */
    if (fmt->video_codec != AV_CODEC_ID_NONE) {
        add_stream(&video_st, oc, &video_codec, fmt->video_codec);
        have_video = 1;
        encode_video = 1;
    }
    if (fmt->audio_codec != AV_CODEC_ID_NONE) {
        add_stream(&audio_st, oc, &audio_codec, fmt->audio_codec);
        have_audio = 1;
        encode_audio = 1;
    }
 
    /* Now that all the parameters are set, we can open the audio and
     * video codecs and allocate the necessary encode buffers. */
    if (have_video)
        open_video(oc, video_codec, &video_st, opt);
 
    if (have_audio)
        open_audio(oc, audio_codec, &audio_st, opt);
 
    av_dump_format(oc->GetHandle(), 0, filename, 1);
 
    /* open the output file, if needed */
    if (!(fmt->flags & AVFMT_NOFILE)) {
        ret = avio_open(&oc->GetHandle()->pb, filename, AVIO_FLAG_WRITE);
        if (ret < 0) {
            //fprintf(stderr, "Could not open '%s': %s\n", filename,
            //        av_err2str(ret));
            return 1;
        }
    }

    /* Write the stream header, if any. */
    ret = oc->WriteHeader(&opt);
    if (ret < 0) {
       // fprintf(stderr, "Error occurred when opening output file: %s\n",
       //         av_err2str(ret));
        return 1;
    }
 
    while (encode_video || encode_audio) {
        /* select the stream to encode */
        if (encode_video &&
            (!encode_audio || av_compare_ts(video_st.next_pts, video_st.enc->GetTimeBase(),
                                            audio_st.next_pts, audio_st.enc->GetTimeBase()) <= 0)) {
            encode_video = !write_video_frame(oc, &video_st);
        } else {
            encode_audio = !write_audio_frame(oc, &audio_st);
        }
    }
    oc->WriteTrailer();
 
    /* Close each codec. */
    if (have_video)
        close_stream(oc, &video_st);
    if (have_audio)
        close_stream(oc, &audio_st);
 
    if (!(fmt->flags & AVFMT_NOFILE))
        /* Close the output file. */
        oc->AvioClosep();

    /* free the stream */
    oc->Free();
 
    return 0;
}
