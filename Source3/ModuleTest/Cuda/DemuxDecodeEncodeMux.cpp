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
#include <GMultiMedia/GImageFile.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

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
    #include <libavutil/imgutils.h>
    #include <libavutil/parseutils.h>
    #include <libswscale/swscale.h>
}
using namespace GMultiMedia;

static AVFormatContext *fmt_ctx = NULL;
static AVCodecContext *video_dec_ctx = NULL, *audio_dec_ctx;
static int width, height;
static enum AVPixelFormat pix_fmt;
static AVStream *video_stream = NULL, *audio_stream = NULL;
static const char *src_filename = NULL;
static const char *video_dst_filename = NULL;
static const char *audio_dst_filename = NULL;
static FILE *video_dst_file = NULL;
static FILE *audio_dst_file = NULL;

static uint8_t *video_dst_data[4] = {NULL};
static int      video_dst_linesize[4];
static int video_dst_bufsize;

static int video_stream_idx = -1, audio_stream_idx = -1;
static GPacket *pkt = NULL;
static GFormatContext *DecodeFormatContext = NULL;
static GFormatContext *EncodeFormatContext = NULL;
static GDecoder *VideoDecoder = NULL;
static GDecoder *AudioDecoder = NULL;
static GSwrContext* SwrContext = NULL;

static int video_frame_count = 0;
static int audio_frame_count = 0;
static GMuxer *Muxer = NULL;
#if 0
static GEncoder *MuxVideoEncoder = NULL;
static GEncoder *MuxAudioEncoder = NULL;
static GStream *MuxVideoStream = nullptr;
static GStream *MuxAudioStream = nullptr;
static GInt64 MuxVideoPTS = 0;
static GInt64 MuxAudioPTS = 0;
#endif

static int output_video_frame(AVFrame *frame)
{
    if (frame->width != width || frame->height != height ||
        frame->format != pix_fmt) {
        /* To handle this change, one could call av_image_alloc again and
         * decode the following frames into another rawvideo file. */
        //fprintf(stderr, "Error: Width, height and pixel format have to be "
        //        "constant in a rawvideo file, but the width, height or "
        //        "pixel format of the input video changed:\n"
        //        "old: width = %d, height = %d, format = %s\n"
        //        "new: width = %d, height = %d, format = %s\n",
        //        width, height, av_get_pix_fmt_name(pix_fmt),
        //        frame->width, frame->height,
        //        av_get_pix_fmt_name(frame->format));
        return -1;
    }

   //printf("video_frame n:%d\n",
   //       video_frame_count++);

    /* copy decoded frame to destination buffer:
     * this is required since rawvideo expects non aligned data */
    av_image_copy2(video_dst_data, video_dst_linesize,
                   frame->data, frame->linesize,
                   pix_fmt, width, height);

    /* write to rawvideo file */
    fwrite(video_dst_data[0], 1, video_dst_bufsize, video_dst_file);
    return 0;
}

static int output_audio_frame(AVFrame *frame)
{
    size_t unpadded_linesize = frame->nb_samples * av_get_bytes_per_sample((AVSampleFormat)frame->format);
   // printf("audio_frame n:%d nb_samples:%d pts:%s\n",
   //        audio_frame_count++, frame->nb_samples,
   //        av_ts2timestr(frame->pts, &audio_dec_ctx->time_base));

    /* Write the raw audio data samples of the first plane. This works
     * fine for packed formats (e.g. AV_SAMPLE_FMT_S16). However,
     * most audio decoders output planar audio, which uses a separate
     * plane of audio samples for each channel (e.g. AV_SAMPLE_FMT_S16P).
     * In other words, this code will write only the first audio channel
     * in these cases.
     * You should use libswresample or libavfilter to convert the frame
     * to packed data. */
    fwrite(frame->extended_data[0], 1, unpadded_linesize, audio_dst_file);

    return 0;
}

static int video_decode_packet(const GPacket *pkt)
{
    DecodedDataHandle DecodedDataCallback = [](GFrame* Frame) -> int {
        if (!Frame)
            return -1;

        return output_video_frame(Frame->GetHandle());
    };
    return VideoDecoder->DecodePacket((GPacket *)pkt, DecodedDataCallback);
}

static int audio_decode_packet(GPacket *pkt)
{
    DecodedDataHandle DecodedDataCallback = [](GFrame* Frame) -> int {
        if (!Frame)
            return -1;

        return output_audio_frame(Frame->GetHandle());
    };
    return AudioDecoder->DecodePacket(pkt, DecodedDataCallback);

}

static int decode_packet(GDecoder *Encoder, const GPacket *pkt)
{
    int ret = 0;

    // submit the packet to the decoder
    //ret = avcodec_send_packet(Encoder->GetCodecContext()->GetHandle(), pkt);
    ret = Encoder->SendPacket(pkt);
    if (ret < 0) {
       // fprintf(stderr, "Error submitting a packet for decoding (%s)\n", av_err2str(ret));
        return ret;
    }

    // get all the available frames from the decoder
    while (ret >= 0) {
       // ret = avcodec_receive_frame(Encoder->GetCodecContext()->GetHandle(), frame->GetHandle());
        ret = Encoder->ReceiveFrame(Encoder->GetFrame());
        if (ret < 0) {
            // those two return values are special and mean there is no output
            // frame available, but there were no errors during decoding
            if (ret == AVERROR_EOF || ret == AVERROR(EAGAIN))
                return 0;

            //fprintf(stderr, "Error during decoding (%s)\n", av_err2str(ret));
            return ret;
        }

        // write the frame data to output file
        if (Encoder->GetCodecContext()->GetHandle()->codec->type == AVMEDIA_TYPE_VIDEO)
            ret = output_video_frame(Encoder->GetFrame()->GetHandle());
        else
            ret = output_audio_frame(Encoder->GetFrame()->GetHandle());

        av_frame_unref(Encoder->GetFrame()->GetHandle());
    }

    return ret;
}

static int OpenVideoCodecContext(int *stream_idx,
                              AVCodecContext **dec_ctx, AVFormatContext *fmt_ctx, enum AVMediaType type)
{
    int ret, stream_index;
    AVStream *st;
    const AVCodec *dec = NULL;

    ret = av_find_best_stream(fmt_ctx, type, -1, -1, NULL, 0);
    if (ret < 0) {
        fprintf(stderr, "Could not find %s stream in input file '%s'\n",
                av_get_media_type_string(type), src_filename);
        return ret;
    } else {
        stream_index = ret;
        st = fmt_ctx->streams[stream_index];

        VideoDecoder = new GDecoder(st->codecpar->codec_id);
        VideoDecoder->CodecParametersToContext(st->codecpar);
        VideoDecoder->CodecOpen2(nullptr);
        *dec_ctx = VideoDecoder->GetCodecContext()->GetHandle();

        *stream_idx = stream_index;
    }

    return 0;
}

static int OpenAudioCodecContext(int *stream_idx,
                              AVCodecContext **dec_ctx, AVFormatContext *fmt_ctx, enum AVMediaType type)
{
    int ret, stream_index;
    AVStream *st;
    const AVCodec *dec = NULL;

    ret = av_find_best_stream(fmt_ctx, type, -1, -1, NULL, 0);
    if (ret < 0) {
        fprintf(stderr, "Could not find %s stream in input file '%s'\n",
                av_get_media_type_string(type), src_filename);
        return ret;
    } else {
        stream_index = ret;
        st = fmt_ctx->streams[stream_index];

        AudioDecoder = new GDecoder(st->codecpar->codec_id);
        AudioDecoder->CodecParametersToContext(st->codecpar);
        AudioDecoder->CodecOpen2(nullptr);
        *dec_ctx = AudioDecoder->GetCodecContext()->GetHandle();

        *stream_idx = stream_index;
    }

    return 0;
}

static int get_format_from_sample_fmt(const char **fmt,
                                      enum AVSampleFormat sample_fmt)
{
    int i;
    struct sample_fmt_entry {
        enum AVSampleFormat sample_fmt; const char *fmt_be, *fmt_le;
    } sample_fmt_entries[] = {
        { AV_SAMPLE_FMT_U8,  "u8",    "u8"    },
        { AV_SAMPLE_FMT_S16, "s16be", "s16le" },
        { AV_SAMPLE_FMT_S32, "s32be", "s32le" },
        { AV_SAMPLE_FMT_FLT, "f32be", "f32le" },
        { AV_SAMPLE_FMT_DBL, "f64be", "f64le" },
    };
    *fmt = NULL;

    for (i = 0; i < FF_ARRAY_ELEMS(sample_fmt_entries); i++) {
        struct sample_fmt_entry *entry = &sample_fmt_entries[i];
        if (sample_fmt == entry->sample_fmt) {
            *fmt = AV_NE(entry->fmt_be, entry->fmt_le);
            return 0;
        }
    }

    fprintf(stderr,
            "sample format %s is not supported as output format\n",
            av_get_sample_fmt_name(sample_fmt));
    return -1;
}

int OpenMuxer()
{
    int Width = VideoDecoder->GetCodecContext()->GetWidth();
    int Height = VideoDecoder->GetCodecContext()->GetHeight();
    int BitRate = VideoDecoder->GetCodecContext()->GetBitRate();
    auto FrameRate = VideoDecoder->GetCodecContext()->GetFrameRate();
    AVPixelFormat PixelFormat = VideoDecoder->GetCodecContext()->GetPixelFormat();
    enum AVCodecID VideoCodecID = VideoDecoder->GetCodecContext()->GetCodecID();
    enum AVCodecID AudioCodecID = AudioDecoder->GetCodecContext()->GetCodecID();
    AVChannelLayout CL = *AudioDecoder->GetCodecContext()->GetChannelLayout();
    int SampleRate = AudioDecoder->GetCodecContext()->GetSampleRate();
    int AudioBitRate = AudioDecoder->GetCodecContext()->GetBitRate();

    Muxer = new GMuxer();
  //  Muxer->AddVideoStream(VideoCodecID, BitRate, Width, Height, FrameRate.num, PixelFormat, 12,  2, 2);

   // Muxer->AddAudioStream(AudioCodecID, AudioBitRate, SampleRate, &CL, FrameRate.num);

    if (EncodeFormatContext->HasVideoCodec())
    {
        printf("HasVideoCodec\n");
        printf("\twidth = %d\n", Width);
        printf("\theight = %d\n", Height);
        printf("\tpix_fmt = %d\n", PixelFormat);
        printf("\tbit rate = %d\n", BitRate);
        printf("\tframe rate = %d %d\n", FrameRate.den, FrameRate.num );
        printf("\ttime base = %d %d\n", VideoDecoder->GetCodecContext()->GetTimeBase().den,VideoDecoder->GetCodecContext()->GetTimeBase().num );
        printf("\tCodec ID = %d\n", VideoCodecID);
        printf("\tGop Size = %d\n", VideoDecoder->GetCodecContext()->GetGopSize());
        printf("\tMax B Frames = %d\n", VideoDecoder->GetCodecContext()->GetMaxBFrames());
        printf("\tMax B Decision= %d\n", VideoDecoder->GetCodecContext()->GetMaxBDecision());
    }


    if (EncodeFormatContext->HasAudioCodec())
    {
        int ret = 0;
        printf("HasAudioCodec\n");
        printf("\tbit rate = %d\n", AudioBitRate);
    }
#if 0
    GString OutFileName = "mux.mp4";
    EncodeFormatContext = new GFormatContext();
    EncodeFormatContext->AllocOutputContext2(NULL, NULL, OutFileName.ConstStr());

    if (EncodeFormatContext->HasVideoCodec())
    {
        printf("HasVideoCodec\n");
        printf("\twidth = %d\n", VideoDecoder->GetCodecContext()->GetWidth());
        printf("\theight = %d\n", VideoDecoder->GetCodecContext()->GetHeight());
        printf("\tpix_fmt = %d\n", VideoDecoder->GetCodecContext()->GetPixelFormat());
        printf("\tbit rate = %d\n", VideoDecoder->GetCodecContext()->GetBitRate());
        printf("\tframe rate = %d %d\n", VideoDecoder->GetCodecContext()->GetFrameRate().den,VideoDecoder->GetCodecContext()->GetFrameRate().num );
        printf("\ttime base = %d %d\n", VideoDecoder->GetCodecContext()->GetTimeBase().den,VideoDecoder->GetCodecContext()->GetTimeBase().num );
        printf("\tCodec ID = %d\n", VideoDecoder->GetCodecContext()->GetCodecID());
        printf("\tGop Size = %d\n", VideoDecoder->GetCodecContext()->GetGopSize());
        printf("\tMax B Frames = %d\n", VideoDecoder->GetCodecContext()->GetMaxBFrames());
        printf("\tMax B Decision= %d\n", VideoDecoder->GetCodecContext()->GetMaxBDecision());

        MuxVideoStream = EncodeFormatContext->NewStream();
        MuxVideoStream->SetTimeBase(VideoDecoder->GetCodecContext()->GetFrameRate());


        MuxVideoEncoder = new GEncoder(VideoDecoder->GetCodecContext()->GetCodecID());

        // 不设置会报错: The encoder timebase is not set.
        MuxVideoEncoder->SetTimeBase(VideoDecoder->GetCodecContext()->GetFrameRate());
        // 不设置会报错: Invalid video pixel format: -1
        MuxVideoEncoder->SetPixelFormat(VideoDecoder->GetCodecContext()->GetPixelFormat());
        // 不设置会报错: Picture size 0x0 is invalid
        MuxVideoEncoder->SetWidth(VideoDecoder->GetCodecContext()->GetWidth());
        // 不设置会报错: Picture size 0x0 is invalid
        MuxVideoEncoder->SetHeight(VideoDecoder->GetCodecContext()->GetHeight());
        // 不设置默认-1
        MuxVideoEncoder->SetGopSize(VideoDecoder->GetCodecContext()->GetGopSize());
        // 不设置默认0
        MuxVideoEncoder->SetBitRate(VideoDecoder->GetCodecContext()->GetBitRate());

        if (MuxVideoEncoder->GetCodecID() == AV_CODEC_ID_MPEG2VIDEO) {
            /* just for testing, we also add B-frames */
            MuxVideoEncoder->SetMaxBFrames(2);
        }

        if (MuxVideoEncoder->GetCodecID() == AV_CODEC_ID_MPEG1VIDEO) {
            /* Needed to avoid using macroblocks in which some coeffs overflow.
             * This does not happen with normal video, it just happens here as
             * the motion of the chroma plane does not match the luma plane. */
            MuxVideoEncoder->SetMaxBDecision(2);
        }

        /*
         * 添加 global header
         */
        if (EncodeFormatContext->NeedGlobalHeader())
        {
            MuxVideoEncoder->AddGlobalHeader();
        }

        MuxVideoEncoder->CodecOpen2();

        MuxVideoStream->CodecParametersFromContext(MuxVideoEncoder->GetCodecContext()->GetHandle());

        MuxVideoPTS = 0;
    }

    if (EncodeFormatContext->HasAudioCodec())
    {
        int ret = 0;
        printf("HasAudioCodec\n");
        printf("\tbit rate = %d\n",     AudioDecoder->GetCodecContext()->GetBitRate());
        printf("\tsample rate = %d\n",  AudioDecoder->GetCodecContext()->GetSampleRate());
        printf("\tnb_channels = %d\n",  AudioDecoder->GetCodecContext()->GetChannelLayout()->nb_channels);
        printf("\tCodec ID = %d\n", AudioDecoder->GetCodecContext()->GetCodecID());

        int SampleRate = AudioDecoder->GetCodecContext()->GetSampleRate();

        MuxAudioStream = EncodeFormatContext->NewStream();
        MuxAudioStream->SetTimeBase(AudioDecoder->GetCodecContext()->GetFrameRate());

        MuxAudioEncoder = new GEncoder(AudioDecoder->GetCodecContext()->GetCodecID());
        MuxAudioEncoder->SetBitRate(AudioDecoder->GetCodecContext()->GetBitRate());

        const void *codec_config;
        int out_num_configs = 0;
        ret = MuxAudioEncoder->GetSupportedConfig(NULL, AV_CODEC_CONFIG_SAMPLE_FORMAT,  0, &codec_config, &out_num_configs);
        if (ret < 0)
        {
            fprintf(stderr, "Failed to get supported sample formats\n");
            return -1;
        }

        const int *supported_sampleformats = (const int *)codec_config;
        for (int i = 0; i < out_num_configs; i++) {
            printf("supported_sampleformats %d\n", supported_sampleformats[i]);
        }

        MuxAudioEncoder->SetSampleFormat(codec_config ? *(const enum AVSampleFormat*)codec_config : AV_SAMPLE_FMT_FLTP);

        ret = MuxAudioEncoder->GetSupportedConfig(NULL, AV_CODEC_CONFIG_SAMPLE_RATE,  0, &codec_config, &out_num_configs);
        if (ret < 0) {
            fprintf(stderr, "Failed to get supported sample rates\n");
            return -1;
        }
        if (codec_config) {
            const int *supported_samplerates = (const int *)codec_config;

            MuxAudioEncoder->SetSampleRate(supported_samplerates[0]);
            for (int i = 0; i < out_num_configs; i++) {
                printf("supported_samplerates %d\n", supported_samplerates[i]);
                if (supported_samplerates[i] == SampleRate)
                    MuxAudioEncoder->SetSampleRate(SampleRate);
            }
            printf("final smaple rate = %d\n", MuxAudioEncoder->GetSampleRate());
        } else {
            MuxAudioEncoder->SetSampleRate(SampleRate);
        }

        /*
         * Encoder requires channel layout to be set
         */
        AVChannelLayout Layout = AV_CHANNEL_LAYOUT_STEREO;
        MuxAudioEncoder->ChannelLayoutCopy(&Layout);

        /*
         * 添加 global header
         */
        if (EncodeFormatContext->NeedGlobalHeader())
        {
            MuxAudioEncoder->AddGlobalHeader();
        }

        MuxAudioEncoder->CodecOpen2();

        MuxAudioStream->CodecParametersFromContext(MuxAudioEncoder->GetCodecContext()->GetHandle());

        SwrContext = new GSwrContext();
        SwrContext->Alloc();

        /* set options */
        av_opt_set_chlayout  (SwrContext->GetHandle(), "in_chlayout",        MuxAudioEncoder->GetChannelLayout(),      0);
        av_opt_set_int       (SwrContext->GetHandle(), "in_sample_rate",     MuxAudioEncoder->GetSampleRate(),    0);
        av_opt_set_sample_fmt(SwrContext->GetHandle(), "in_sample_fmt",      AV_SAMPLE_FMT_S16, 0);
        av_opt_set_chlayout  (SwrContext->GetHandle(), "out_chlayout",       MuxAudioEncoder->GetChannelLayout(),      0);
        av_opt_set_int       (SwrContext->GetHandle(), "out_sample_rate",    MuxAudioEncoder->GetSampleRate(),    0);
        av_opt_set_sample_fmt(SwrContext->GetHandle(), "out_sample_fmt",     MuxAudioEncoder->GetSampleFormat(),     0);

        /* initialize the resampling context */
        if ((ret = SwrContext->Init()) < 0) {
            fprintf(stderr, "Failed to initialize the resampling context\n");
            return -1;
        }
    }
#endif
    return 0;
}

int DemuxDecodeEncodeMux(int argc, char **argv)
{
    int ret = 0;

    src_filename = "1.mp4";
    video_dst_filename = "video.out";
    audio_dst_filename = "audio.out";
    DecodeFormatContext = new GFormatContext();

    /* open input file, and allocate format context */
    ret = DecodeFormatContext->OpenInput(src_filename, NULL, NULL);
    if (ret < 0) {
        fprintf(stderr, "Could not open source file %s\n", src_filename);
        exit(1);
    }

    /* retrieve stream information */
    ret = DecodeFormatContext->FormatFindStreamInfo(nullptr);
    if (ret < 0) {
        fprintf(stderr, "Could not find stream information\n");
        exit(1);
    }



    fmt_ctx = DecodeFormatContext->GetHandle();

    if (OpenVideoCodecContext(&video_stream_idx, &video_dec_ctx, fmt_ctx, AVMEDIA_TYPE_VIDEO) >= 0) {
        video_stream = fmt_ctx->streams[video_stream_idx];

        video_dst_file = fopen(video_dst_filename, "wb");
        if (!video_dst_file) {
            fprintf(stderr, "Could not open destination file %s\n", video_dst_filename);
            ret = 1;
            goto end;
        }

        /* allocate image where the decoded image will be put */
        width = video_dec_ctx->width;
        height = video_dec_ctx->height;
        pix_fmt = video_dec_ctx->pix_fmt;
        ret = av_image_alloc(video_dst_data, video_dst_linesize,
                             width, height, pix_fmt, 1);
        if (ret < 0) {
            fprintf(stderr, "Could not allocate raw video buffer\n");
            goto end;
        }
        video_dst_bufsize = ret;
    }

    if (OpenAudioCodecContext(&audio_stream_idx, &audio_dec_ctx, fmt_ctx, AVMEDIA_TYPE_AUDIO) >= 0) {
        audio_stream = fmt_ctx->streams[audio_stream_idx];
        audio_dst_file = fopen(audio_dst_filename, "wb");
        if (!audio_dst_file) {
            fprintf(stderr, "Could not open destination file %s\n", audio_dst_filename);
            ret = 1;
            goto end;
        }
    }

    OpenMuxer();

    /* dump input information to stderr */
    av_dump_format(fmt_ctx, 0, src_filename, 0);

    if (!audio_stream && !video_stream) {
        fprintf(stderr, "Could not find audio or video stream in the input, aborting\n");
        ret = 1;
        goto end;
    }

    pkt = new GPacket();
    if (!pkt) {
        fprintf(stderr, "Could not allocate packet\n");
        ret = AVERROR(ENOMEM);
        goto end;
    }

    if (video_stream)
        printf("Demuxing video from file '%s' into '%s'\n", src_filename, video_dst_filename);
    if (audio_stream)
        printf("Demuxing audio from file '%s' into '%s'\n", src_filename, audio_dst_filename);

    /* read frames from the file */
    while (DecodeFormatContext->ReadFrame(pkt) >= 0) {
        // check if the packet belongs to a stream we are interested in, otherwise
        // skip it
        if (pkt->GetStreamIndex() == video_stream_idx)
            ret = video_decode_packet(pkt);
        else if (pkt->GetStreamIndex() == audio_stream_idx)
            ret = audio_decode_packet(pkt);
        av_packet_unref(pkt->GetHandle());
        if (ret < 0)
            break;
    }

    /* flush the decoders */
    if (video_dec_ctx)
        video_decode_packet(NULL);
    if (audio_dec_ctx)
        audio_decode_packet(NULL);

    printf("Demuxing succeeded.\n");

    if (video_stream) {
        printf("Play the output video file with the command:\n"
               "ffplay -f rawvideo -pix_fmt %s -video_size %dx%d %s\n",
               av_get_pix_fmt_name(pix_fmt), width, height,
               video_dst_filename);
    }

    if (audio_stream) {
        enum AVSampleFormat sfmt = audio_dec_ctx->sample_fmt;
        int n_channels = audio_dec_ctx->ch_layout.nb_channels;
        const char *fmt;

        if (av_sample_fmt_is_planar(sfmt)) {
            const char *packed = av_get_sample_fmt_name(sfmt);
            printf("Warning: the sample format the decoder produced is planar "
                   "(%s). This example will output the first channel only.\n",
                   packed ? packed : "?");
            sfmt = av_get_packed_sample_fmt(sfmt);
            n_channels = 1;
        }

        if ((ret = get_format_from_sample_fmt(&fmt, sfmt)) < 0)
            goto end;

        printf("Play the output audio file with the command:\n"
               "ffplay -f %s -ac %d -ar %d %s\n",
               fmt, n_channels, audio_dec_ctx->sample_rate,
               audio_dst_filename);
    }

end:
    avcodec_free_context(&video_dec_ctx);
    avcodec_free_context(&audio_dec_ctx);
    avformat_close_input(&fmt_ctx);
    if (video_dst_file)
        fclose(video_dst_file);
    if (audio_dst_file)
        fclose(audio_dst_file);
    //av_packet_free(&pkt);
    //av_frame_free(&frame);
    av_free(video_dst_data[0]);

    return ret < 0;
}
