#include <cstring>
extern "C" {
    #include <libavcodec/avcodec.h>
    #include <libavformat/avformat.h>
    #include <libavformat/avio.h>
    #include <libavdevice/avdevice.h>
    #include <libavfilter/avfilter.h>
    #include <libavutil/audio_fifo.h>
    #include <libswresample/swresample.h>
}
typedef struct StreamContext {
    AVCodecContext *dec_ctx;
    AVCodecContext *enc_ctx;
    AVAudioFifo *fifo;
    SwrContext *swr;
    int64_t next_pts;
} StreamContext;

static StreamContext *stream_ctx = nullptr;

static int open_input_file(const char *filename, AVFormatContext **ifmt_ctx)
{
    int ret, i;
    AVStream *stream;
    AVCodecContext *codec_ctx;
    const AVCodec *dec;

    if ((ret = avformat_open_input(ifmt_ctx, filename, NULL, NULL)) < 0)
        return ret;

    if ((ret = avformat_find_stream_info(*ifmt_ctx, NULL)) < 0)
        return ret;

    stream_ctx = static_cast<StreamContext *>(
        av_calloc((*ifmt_ctx)->nb_streams, sizeof(*stream_ctx)));
    if (!stream_ctx)
        return AVERROR(ENOMEM);

    for (i = 0; i < (int)(*ifmt_ctx)->nb_streams; i++) {
        stream = (*ifmt_ctx)->streams[i];
        dec = avcodec_find_decoder(stream->codecpar->codec_id);
        if (!dec) return AVERROR_DECODER_NOT_FOUND;

        codec_ctx = avcodec_alloc_context3(dec);
        if (!codec_ctx) return AVERROR(ENOMEM);

        ret = avcodec_parameters_to_context(codec_ctx, stream->codecpar);
        if (ret < 0) return ret;

        codec_ctx->pkt_timebase = stream->time_base;
        if (codec_ctx->codec_type == AVMEDIA_TYPE_VIDEO)
            codec_ctx->framerate = av_guess_frame_rate(*ifmt_ctx, stream, NULL);

        ret = avcodec_open2(codec_ctx, dec, NULL);
        if (ret < 0) return ret;

        stream_ctx[i].dec_ctx = codec_ctx;
    }
    return 0;
}

static int open_output_file(const char *filename, AVFormatContext *ifmt_ctx,
                            AVFormatContext **ofmt_ctx)
{
    int ret, i;
    AVStream *out_stream, *in_stream;
    AVCodecContext *dec_ctx, *enc_ctx;
    const AVCodec *encoder;

    avformat_alloc_output_context2(ofmt_ctx, NULL, NULL, filename);
    if (!*ofmt_ctx) return AVERROR_UNKNOWN;
    printf("(*ofmt_ctx)->oformat->name %s\n", (*ofmt_ctx)->oformat->name);
    enum AVCodecID codec_id[] = {
        AV_CODEC_ID_H263,
        AV_CODEC_ID_H264,
        AV_CODEC_ID_H265,
        AV_CODEC_ID_VP6,
        AV_CODEC_ID_FLASHSV,
        AV_CODEC_ID_FLASHSV2,
        AV_CODEC_ID_AAC,
    };
    size_t len = sizeof(codec_id) / sizeof(codec_id[0]);


    for (size_t i = 0; i < len; i++) {
        int ret = avformat_query_codec((*ofmt_ctx)->oformat, codec_id[i], FF_COMPLIANCE_NORMAL);
        const char *name = avcodec_get_name(codec_id[i]);
        printf("%s (%s): %s\n",
               name ? name : "unknown",
               av_get_media_type_string(AVMEDIA_TYPE_VIDEO),
               ret == 1 ? "supported" : "not supported");
    }
    for (i = 0; i < (int)ifmt_ctx->nb_streams; i++) {
        in_stream = ifmt_ctx->streams[i];
        dec_ctx = stream_ctx[i].dec_ctx;

        if (dec_ctx->codec_type != AVMEDIA_TYPE_VIDEO &&
            dec_ctx->codec_type != AVMEDIA_TYPE_AUDIO)
            continue;

        out_stream = avformat_new_stream(*ofmt_ctx, NULL);
        if (!out_stream) return AVERROR(ENOMEM);

        if (dec_ctx->codec_type == AVMEDIA_TYPE_VIDEO) {
            if ((*ofmt_ctx)->oformat->name &&
                strcmp((*ofmt_ctx)->oformat->name, "ogg") == 0)
                encoder = avcodec_find_encoder(AV_CODEC_ID_THEORA);
            else
                encoder = avcodec_find_encoder(dec_ctx->codec_id);
            if (!encoder) encoder = avcodec_find_encoder(AV_CODEC_ID_VP8);
        } else {
            if ((*ofmt_ctx)->oformat->name &&
                (strcmp((*ofmt_ctx)->oformat->name, "ogg") == 0 ||
                 strcmp((*ofmt_ctx)->oformat->name, "adts") == 0))
                encoder = avcodec_find_encoder(AV_CODEC_ID_AAC);
            else
                encoder = avcodec_find_encoder(dec_ctx->codec_id);
            if (!encoder) encoder = avcodec_find_encoder(AV_CODEC_ID_VORBIS);
        }
        if (!encoder) return AVERROR_INVALIDDATA;

        enc_ctx = avcodec_alloc_context3(encoder);
        if (!enc_ctx) return AVERROR(ENOMEM);

        enc_ctx->height = dec_ctx->height;
        enc_ctx->width = dec_ctx->width;
        enc_ctx->sample_rate = dec_ctx->sample_rate;
        enc_ctx->ch_layout = dec_ctx->ch_layout;

        if (dec_ctx->codec_type == AVMEDIA_TYPE_VIDEO) {
            enc_ctx->pix_fmt = encoder->pix_fmts ? encoder->pix_fmts[0]
                                                 : AV_PIX_FMT_YUV420P;

            AVRational fr = dec_ctx->framerate;
            if (fr.num <= 0 || fr.den <= 0)
                fr = av_guess_frame_rate(ifmt_ctx, in_stream, NULL);
            if (fr.num <= 0 || fr.den <= 0)
                fr = AVRational{25, 1};
            enc_ctx->time_base = AVRational{fr.den, fr.num};
            enc_ctx->framerate = fr;

            if (enc_ctx->bit_rate <= 0)
                enc_ctx->bit_rate = 400000;
        } else {
            enc_ctx->sample_fmt = encoder->sample_fmts ? encoder->sample_fmts[0]
                                                       : AV_SAMPLE_FMT_FLTP;
            enc_ctx->time_base = AVRational{1, enc_ctx->sample_rate};

            if (enc_ctx->bit_rate <= 0)
                enc_ctx->bit_rate = 128000;

            if (encoder->id == AV_CODEC_ID_OPUS) {
                enc_ctx->strict_std_compliance = FF_COMPLIANCE_EXPERIMENTAL;
            }
        }

        if ((*ofmt_ctx)->oformat->flags & AVFMT_GLOBALHEADER)
            enc_ctx->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;

        ret = avcodec_open2(enc_ctx, encoder, NULL);
        if (ret < 0) return ret;

        avcodec_parameters_from_context(out_stream->codecpar, enc_ctx);
        out_stream->time_base = enc_ctx->time_base;
        stream_ctx[i].enc_ctx = enc_ctx;

        if (dec_ctx->codec_type == AVMEDIA_TYPE_AUDIO) {
            int out_sample_rate = enc_ctx->sample_rate;
            int out_channels = enc_ctx->ch_layout.nb_channels;
            enum AVSampleFormat out_fmt = enc_ctx->sample_fmt;

            SwrContext *swr = swr_alloc();
            if (!swr) return AVERROR(ENOMEM);

            AVChannelLayout in_layout = dec_ctx->ch_layout;
            AVChannelLayout out_layout = enc_ctx->ch_layout;

            ret = swr_alloc_set_opts2(&swr,
                                      &out_layout, out_fmt, out_sample_rate,
                                      &in_layout, dec_ctx->sample_fmt, dec_ctx->sample_rate,
                                      0, NULL);
            if (ret < 0) {
                swr_free(&swr);
                return ret;
            }

            ret = swr_init(swr);
            if (ret < 0) {
                swr_free(&swr);
                return ret;
            }

            stream_ctx[i].swr = swr;

            AVAudioFifo *fifo = av_audio_fifo_alloc(out_fmt, out_channels,
                                                    enc_ctx->frame_size > 0 ? enc_ctx->frame_size : 1024);
            if (!fifo) {
                swr_free(&stream_ctx[i].swr);
                return AVERROR(ENOMEM);
            }
            stream_ctx[i].fifo = fifo;
            stream_ctx[i].next_pts = 0;
        }
    }

    if (!((*ofmt_ctx)->oformat->flags & AVFMT_NOFILE)) {
        ret = avio_open(&(*ofmt_ctx)->pb, filename, AVIO_FLAG_WRITE);
        if (ret < 0) return ret;
    }

    ret = avformat_write_header(*ofmt_ctx, NULL);
    return ret;
}

static int write_encoded_packet(AVFormatContext *ofmt_ctx,
                                AVCodecContext *enc_ctx,
                                int stream_index,
                                AVPacket *enc_pkt)
{
    AVStream *out_stream = ofmt_ctx->streams[stream_index];
    enc_pkt->stream_index = stream_index;
    av_packet_rescale_ts(enc_pkt, enc_ctx->time_base, out_stream->time_base);
    return av_interleaved_write_frame(ofmt_ctx, enc_pkt);
}

static int encode_and_write(AVFormatContext *ofmt_ctx,
                            AVCodecContext *enc_ctx,
                            int stream_index,
                            AVFrame *frame)
{
    AVPacket *enc_pkt = av_packet_alloc();
    if (!enc_pkt) return AVERROR(ENOMEM);


    //  Supply a raw video or audio frame to the encoder
    int ret = avcodec_send_frame(enc_ctx, frame);
    if (ret < 0) {
        av_packet_free(&enc_pkt);
        return ret;
    }

    while (avcodec_receive_packet(enc_ctx, enc_pkt) >= 0) {
        ret = write_encoded_packet(ofmt_ctx, enc_ctx, stream_index, enc_pkt);
        if (ret < 0) {
            av_packet_free(&enc_pkt);
            return ret;
        }
    }

    av_packet_free(&enc_pkt);
    return 0;
}

static int feed_audio_fifo(AVFormatContext *ofmt_ctx, int stream_index)
{
    StreamContext *sc = &stream_ctx[stream_index];
    AVCodecContext *enc_ctx = sc->enc_ctx;
    int frame_size = enc_ctx->frame_size;
    if (frame_size <= 0) frame_size = 1024;

    while (av_audio_fifo_size(sc->fifo) >= frame_size) {
        AVFrame *frame = av_frame_alloc();
        if (!frame) return AVERROR(ENOMEM);

        frame->nb_samples = frame_size;
        frame->format = enc_ctx->sample_fmt;
        frame->sample_rate = enc_ctx->sample_rate;
        av_channel_layout_copy(&frame->ch_layout, &enc_ctx->ch_layout);

        int ret = av_frame_get_buffer(frame, 0);
        if (ret < 0) {
            av_frame_free(&frame);
            return ret;
        }

        ret = av_audio_fifo_read(sc->fifo, (void **)frame->data, frame_size);
        if (ret < 0) {
            av_frame_free(&frame);
            return ret;
        }

        frame->pts = sc->next_pts;
        sc->next_pts += frame_size;

        ret = encode_and_write(ofmt_ctx, enc_ctx, stream_index, frame);
        av_frame_free(&frame);
        if (ret < 0) return ret;
    }
    return 0;
}

static int process_audio_frame(AVFormatContext *ofmt_ctx, int stream_index, AVFrame *frame)
{
    StreamContext *sc = &stream_ctx[stream_index];
    AVCodecContext *enc_ctx = sc->enc_ctx;
    int out_sample_rate = enc_ctx->sample_rate;
    int out_channels = enc_ctx->ch_layout.nb_channels;
    enum AVSampleFormat out_fmt = enc_ctx->sample_fmt;

    int64_t delay = swr_get_delay(sc->swr, frame->sample_rate);
    int out_nb = av_rescale_rnd(delay + frame->nb_samples,
                                out_sample_rate, frame->sample_rate, AV_ROUND_UP);

    AVFrame *out_frame = av_frame_alloc();
    if (!out_frame) return AVERROR(ENOMEM);

    out_frame->nb_samples = out_nb;
    out_frame->format = out_fmt;
    out_frame->sample_rate = out_sample_rate;
    av_channel_layout_copy(&out_frame->ch_layout, &enc_ctx->ch_layout);

    int ret = av_frame_get_buffer(out_frame, 0);
    if (ret < 0) {
        av_frame_free(&out_frame);
        return ret;
    }

    ret = swr_convert(sc->swr, (uint8_t **)out_frame->data, out_nb,
                      (const uint8_t **)frame->data, frame->nb_samples);
    if (ret < 0) {
        av_frame_free(&out_frame);
        return ret;
    }

    out_frame->nb_samples = ret;

    ret = av_audio_fifo_write(sc->fifo, (void **)out_frame->data, out_frame->nb_samples);
    av_frame_free(&out_frame);
    if (ret < 0) return ret;

    return feed_audio_fifo(ofmt_ctx, stream_index);
}

static int flush_streams(AVFormatContext *ofmt_ctx, AVFormatContext *ifmt_ctx)
{
    AVFrame *frame = av_frame_alloc();
    if (!frame) return AVERROR(ENOMEM);

    for (int i = 0; i < (int)ifmt_ctx->nb_streams; i++) {
        AVCodecContext *dec_ctx = stream_ctx[i].dec_ctx;
        AVCodecContext *enc_ctx = stream_ctx[i].enc_ctx;
        if (!dec_ctx || !enc_ctx) continue;

        avcodec_send_packet(dec_ctx, NULL);
        while (avcodec_receive_frame(dec_ctx, frame) >= 0) {
            if (dec_ctx->codec_type == AVMEDIA_TYPE_AUDIO) {
                process_audio_frame(ofmt_ctx, i, frame);
            } else {
                encode_and_write(ofmt_ctx, enc_ctx, i, frame);
            }
            av_frame_unref(frame);
        }

        if (dec_ctx->codec_type == AVMEDIA_TYPE_AUDIO) {
            StreamContext *sc = &stream_ctx[i];
            int out_sample_rate = enc_ctx->sample_rate;
            int out_nb = av_rescale_rnd(swr_get_delay(sc->swr, dec_ctx->sample_rate),
                                        out_sample_rate, dec_ctx->sample_rate, AV_ROUND_UP);
            if (out_nb > 0) {
                AVFrame *out_frame = av_frame_alloc();
                if (out_frame) {
                    out_frame->nb_samples = out_nb;
                    out_frame->format = enc_ctx->sample_fmt;
                    out_frame->sample_rate = out_sample_rate;
                    av_channel_layout_copy(&out_frame->ch_layout, &enc_ctx->ch_layout);
                    if (av_frame_get_buffer(out_frame, 0) >= 0) {
                        int ret = swr_convert(sc->swr, (uint8_t **)out_frame->data, out_nb, NULL, 0);
                        if (ret > 0) {
                            av_audio_fifo_write(sc->fifo, (void **)out_frame->data, ret);
                        }
                    }
                    av_frame_free(&out_frame);
                }
            }

            while (av_audio_fifo_size(sc->fifo) > 0) {
                int frame_size = enc_ctx->frame_size > 0 ? enc_ctx->frame_size : 1024;
                int nb = av_audio_fifo_size(sc->fifo);
                if (nb > frame_size) nb = frame_size;

                AVFrame *out_frame = av_frame_alloc();
                if (!out_frame) break;

                out_frame->nb_samples = nb;
                out_frame->format = enc_ctx->sample_fmt;
                out_frame->sample_rate = enc_ctx->sample_rate;
                av_channel_layout_copy(&out_frame->ch_layout, &enc_ctx->ch_layout);

                if (av_frame_get_buffer(out_frame, 0) < 0) {
                    av_frame_free(&out_frame);
                    break;
                }

                av_audio_fifo_read(sc->fifo, (void **)out_frame->data, nb);
                out_frame->pts = sc->next_pts;
                sc->next_pts += nb;

                encode_and_write(ofmt_ctx, enc_ctx, i, out_frame);
                av_frame_free(&out_frame);
            }

            encode_and_write(ofmt_ctx, enc_ctx, i, NULL);
        } else {
            encode_and_write(ofmt_ctx, enc_ctx, i, NULL);
        }
    }

    av_frame_free(&frame);
    return 0;
}

int GMultiMediaTranscode(int argc, char **argv)
{
    if (argc < 3) return 1;

    AVFormatContext *ifmt_ctx = NULL, *ofmt_ctx = NULL;
    AVPacket *pkt = av_packet_alloc();
    AVFrame *frame = av_frame_alloc();
    int ret, i;

    if (!pkt || !frame) return 1;

    if (open_input_file(argv[1], &ifmt_ctx) < 0) return 1;
    if (open_output_file(argv[2], ifmt_ctx, &ofmt_ctx) < 0) return 1;

    while (av_read_frame(ifmt_ctx, pkt) >= 0) {
        int stream_index = pkt->stream_index;
        AVCodecContext *dec_ctx = stream_ctx[stream_index].dec_ctx;
        AVCodecContext *enc_ctx = stream_ctx[stream_index].enc_ctx;

        if (!enc_ctx) { av_packet_unref(pkt); continue; }

        // Supply raw packet data as input to a decoder.
        ret = avcodec_send_packet(dec_ctx, pkt);
        av_packet_unref(pkt);
        if (ret < 0) continue;

        // Return decoded output data from a decoder or encoder
        while (avcodec_receive_frame(dec_ctx, frame) >= 0) {
            if (dec_ctx->codec_type == AVMEDIA_TYPE_AUDIO) {
                process_audio_frame(ofmt_ctx, stream_index, frame);
            } else {
                encode_and_write(ofmt_ctx, enc_ctx, stream_index, frame);
            }
            av_frame_unref(frame);
        }
    }

    flush_streams(ofmt_ctx, ifmt_ctx);

    av_write_trailer(ofmt_ctx);

    av_frame_free(&frame);
    av_packet_free(&pkt);

    for (i = 0; i < (int)ifmt_ctx->nb_streams; i++) {
        if (stream_ctx[i].fifo) av_audio_fifo_free(stream_ctx[i].fifo);
        if (stream_ctx[i].swr) swr_free(&stream_ctx[i].swr);
        avcodec_free_context(&stream_ctx[i].dec_ctx);
        avcodec_free_context(&stream_ctx[i].enc_ctx);
    }
    av_freep(&stream_ctx);

    avformat_close_input(&ifmt_ctx);
    if (ofmt_ctx && !(ofmt_ctx->oformat->flags & AVFMT_NOFILE))
        avio_closep(&ofmt_ctx->pb);
    avformat_free_context(ofmt_ctx);

    return 0;
}