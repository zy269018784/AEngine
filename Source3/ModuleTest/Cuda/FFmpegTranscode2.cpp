#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/opt.h>
#include <libavutil/channel_layout.h>
#include <libswresample/swresample.h>
#include <libavutil/audio_fifo.h>
}

struct StreamCtx {
    AVCodecContext *dec = nullptr;
    AVCodecContext *enc = nullptr;
    SwrContext *swr = nullptr;
    AVAudioFifo *fifo = nullptr;
    int64_t next_pts = 0;
    int stream_index = -1;
};

static AVFormatContext *ifmt = nullptr;
static AVFormatContext *ofmt = nullptr;
static StreamCtx *ctxs = nullptr;
static int nb_streams = 0;

static const char *get_ext(const char *url) {
    const char *dot = strrchr(url, '.');
    return dot ? dot + 1 : "";
}

static int ieq(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        ++a; ++b;
    }
    return *a == *b;
}

static int same_container(const char *in, const char *out) {
    return ieq(get_ext(in), get_ext(out));
}

static int open_input(const char *url) {
    int ret = avformat_open_input(&ifmt, url, nullptr, nullptr);
    if (ret < 0) return ret;
    ret = avformat_find_stream_info(ifmt, nullptr);
    if (ret < 0) return ret;
    nb_streams = ifmt->nb_streams;
    ctxs = (StreamCtx*)calloc(nb_streams, sizeof(StreamCtx));
    for (int i = 0; i < nb_streams; i++) {
        AVStream *st = ifmt->streams[i];
        const AVCodec *dec = avcodec_find_decoder(st->codecpar->codec_id);
        if (!dec) continue;
        AVCodecContext *dc = avcodec_alloc_context3(dec);
        avcodec_parameters_to_context(dc, st->codecpar);
        dc->pkt_timebase = st->time_base;
        if (avcodec_open2(dc, dec, nullptr) < 0) { avcodec_free_context(&dc); continue; }
        ctxs[i].dec = dc;
        ctxs[i].stream_index = i;
    }
    return 0;
}

static enum AVCodecID pick_video_encoder(AVFormatContext *oc) {
    const char *name = oc->oformat->name;
    if (!strcmp(name, "mp4") || !strcmp(name, "mov") || !strcmp(name, "m4v"))
        return AV_CODEC_ID_H264;
    if (!strcmp(name, "webm") || !strcmp(name, "matroska"))
        return AV_CODEC_ID_VP9;
    if (!strcmp(name, "avi"))
        return AV_CODEC_ID_MPEG4;
    if (!strcmp(name, "flv"))
        return AV_CODEC_ID_FLV1;
    if (!strcmp(name, "mpegts") || !strcmp(name, "mpeg"))
        return AV_CODEC_ID_MPEG2VIDEO;
    if (!strcmp(name, "ogg"))
        return AV_CODEC_ID_THEORA;
    return AV_CODEC_ID_H264;
}

static enum AVCodecID pick_audio_encoder(AVFormatContext *oc) {
    const char *name = oc->oformat->name;
    if (!strcmp(name, "mp4") || !strcmp(name, "mov") || !strcmp(name, "m4a") || !strcmp(name, "adts"))
        return AV_CODEC_ID_AAC;
    if (!strcmp(name, "mp3"))
        return AV_CODEC_ID_MP3;
    if (!strcmp(name, "webm") || !strcmp(name, "matroska") || !strcmp(name, "ogg"))
        return AV_CODEC_ID_OPUS;
    if (!strcmp(name, "flac"))
        return AV_CODEC_ID_FLAC;
    if (!strcmp(name, "wav"))
        return AV_CODEC_ID_PCM_S16LE;
    if (!strcmp(name, "avi"))
        return AV_CODEC_ID_MP3;
    return AV_CODEC_ID_AAC;
}

static int open_output(const char *in_url, const char *out_url) {
    int ret = avformat_alloc_output_context2(&ofmt, nullptr, nullptr, out_url);
    if (ret < 0) return ret;

    int same = same_container(in_url, out_url);

    for (int i = 0; i < nb_streams; i++) {
        if (!ctxs[i].dec) continue;
        AVCodecContext *dc = ctxs[i].dec;
        if (dc->codec_type != AVMEDIA_TYPE_VIDEO && dc->codec_type != AVMEDIA_TYPE_AUDIO)
            continue;

        enum AVCodecID enc_id = same ? dc->codec_id :
            (dc->codec_type == AVMEDIA_TYPE_VIDEO ? pick_video_encoder(ofmt) : pick_audio_encoder(ofmt));
        const AVCodec *enc = avcodec_find_encoder(enc_id);
        if (!enc) enc = avcodec_find_encoder(dc->codec_id);
        if (!enc) return AVERROR_ENCODER_NOT_FOUND;

        AVStream *ost = avformat_new_stream(ofmt, nullptr);
        AVCodecContext *ec = avcodec_alloc_context3(enc);

        if (same) {
            avcodec_parameters_to_context(ec, ifmt->streams[i]->codecpar);
            ec->pkt_timebase = dc->pkt_timebase;
            ec->bit_rate = dc->bit_rate;
            ec->width = dc->width;
            ec->height = dc->height;
            ec->sample_rate = dc->sample_rate;
            av_channel_layout_copy(&ec->ch_layout, &dc->ch_layout);
            if (dc->codec_type == AVMEDIA_TYPE_VIDEO) {
                ec->time_base = av_inv_q(dc->framerate);
                ec->framerate = dc->framerate;
                ec->pix_fmt = dc->pix_fmt;
            } else {
                ec->time_base = AVRational{1, ec->sample_rate};
                ec->sample_fmt = dc->sample_fmt;
            }
        } else {
            ec->width = dc->width;
            ec->height = dc->height;
            ec->sample_rate = dc->sample_rate;
            av_channel_layout_copy(&ec->ch_layout, &dc->ch_layout);
            if (dc->codec_type == AVMEDIA_TYPE_VIDEO) {
                ec->pix_fmt = enc->pix_fmts ? enc->pix_fmts[0] : AV_PIX_FMT_YUV420P;
                AVRational fr = dc->framerate;
                if (fr.num <= 0 || fr.den <= 0) fr = AVRational{25, 1};
                ec->time_base = av_inv_q(fr);
                ec->framerate = fr;
                ec->bit_rate = dc->bit_rate > 0 ? dc->bit_rate : 2000000;
            } else {
                ec->sample_fmt = enc->sample_fmts ? enc->sample_fmts[0] : AV_SAMPLE_FMT_FLTP;
                ec->time_base = AVRational{1, ec->sample_rate};
                ec->bit_rate = dc->bit_rate > 0 ? dc->bit_rate : 128000;
                if (enc_id == AV_CODEC_ID_OPUS)
                    ec->strict_std_compliance = FF_COMPLIANCE_EXPERIMENTAL;
            }
        }

        if (ofmt->oformat->flags & AVFMT_GLOBALHEADER)
            ec->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;

        ret = avcodec_open2(ec, enc, nullptr);
        if (ret < 0) return ret;

        avcodec_parameters_from_context(ost->codecpar, ec);
        ost->time_base = ec->time_base;
        ctxs[i].enc = ec;

        if (dc->codec_type == AVMEDIA_TYPE_AUDIO) {
            SwrContext *swr = swr_alloc();
            AVChannelLayout in_layout = dc->ch_layout;
            AVChannelLayout out_layout = ec->ch_layout;
            swr_alloc_set_opts2(&swr,
                &out_layout, ec->sample_fmt, ec->sample_rate,
                &in_layout, dc->sample_fmt, dc->sample_rate, 0, nullptr);
            swr_init(swr);
            ctxs[i].swr = swr;
            int fsz = ec->frame_size > 0 ? ec->frame_size : 1024;
            ctxs[i].fifo = av_audio_fifo_alloc(ec->sample_fmt, ec->ch_layout.nb_channels, fsz);
        }
    }

    if (!(ofmt->oformat->flags & AVFMT_NOFILE)) {
        ret = avio_open(&ofmt->pb, out_url, AVIO_FLAG_WRITE);
        if (ret < 0) return ret;
    }
    return avformat_write_header(ofmt, nullptr);
}

static int write_pkt(AVCodecContext *ec, int stream_index, AVPacket *pkt) {
    AVStream *ost = ofmt->streams[stream_index];
    pkt->stream_index = stream_index;
    av_packet_rescale_ts(pkt, ec->time_base, ost->time_base);
    pkt->pos = -1;
    return av_interleaved_write_frame(ofmt, pkt);
}

static int encode_frame(AVCodecContext *ec, int stream_index, AVFrame *frame) {
    AVPacket *pkt = av_packet_alloc();
    int ret = avcodec_send_frame(ec, frame);
    if (ret < 0) { av_packet_free(&pkt); return ret; }
    while (avcodec_receive_packet(ec, pkt) >= 0) {
        ret = write_pkt(ec, stream_index, pkt);
        if (ret < 0) { av_packet_free(&pkt); return ret; }
    }
    av_packet_free(&pkt);
    return 0;
}

static int feed_audio(int stream_index) {
    StreamCtx *sc = &ctxs[stream_index];
    AVCodecContext *ec = sc->enc;
    int fsz = ec->frame_size > 0 ? ec->frame_size : 1024;
    while (av_audio_fifo_size(sc->fifo) >= fsz) {
        AVFrame *f = av_frame_alloc();
        f->nb_samples = fsz;
        f->format = ec->sample_fmt;
        f->sample_rate = ec->sample_rate;
        av_channel_layout_copy(&f->ch_layout, &ec->ch_layout);
        av_frame_get_buffer(f, 0);
        av_audio_fifo_read(sc->fifo, (void**)f->data, fsz);
        f->pts = sc->next_pts;
        sc->next_pts += fsz;
        encode_frame(ec, stream_index, f);
        av_frame_free(&f);
    }
    return 0;
}

static int process_audio(int stream_index, AVFrame *frame) {
    StreamCtx *sc = &ctxs[stream_index];
    AVCodecContext *ec = sc->enc;
    int64_t delay = swr_get_delay(sc->swr, frame->sample_rate);
    int out_nb = av_rescale_rnd(delay + frame->nb_samples,
        ec->sample_rate, frame->sample_rate, AV_ROUND_UP);
    AVFrame *of = av_frame_alloc();
    of->nb_samples = out_nb;
    of->format = ec->sample_fmt;
    of->sample_rate = ec->sample_rate;
    av_channel_layout_copy(&of->ch_layout, &ec->ch_layout);
    av_frame_get_buffer(of, 0);
    int ret = swr_convert(sc->swr, (uint8_t**)of->data, out_nb,
        (const uint8_t**)frame->data, frame->nb_samples);
    of->nb_samples = ret;
    av_audio_fifo_write(sc->fifo, (void**)of->data, ret);
    av_frame_free(&of);
    return feed_audio(stream_index);
}

static void flush_all() {
    AVFrame *frame = av_frame_alloc();
    for (int i = 0; i < nb_streams; i++) {
        StreamCtx *sc = &ctxs[i];
        if (!sc->dec || !sc->enc) continue;
        avcodec_send_packet(sc->dec, nullptr);
        while (avcodec_receive_frame(sc->dec, frame) >= 0) {
            if (sc->dec->codec_type == AVMEDIA_TYPE_AUDIO)
                process_audio(i, frame);
            else {
                frame->pts = av_rescale_q(frame->pts, sc->dec->pkt_timebase, sc->enc->time_base);
                encode_frame(sc->enc, i, frame);
            }
            av_frame_unref(frame);
        }
        if (sc->dec->codec_type == AVMEDIA_TYPE_AUDIO) {
            int out_nb = av_rescale_rnd(
                swr_get_delay(sc->swr, sc->dec->sample_rate),
                sc->enc->sample_rate, sc->dec->sample_rate, AV_ROUND_UP);
            if (out_nb > 0) {
                AVFrame *of = av_frame_alloc();
                of->nb_samples = out_nb;
                of->format = sc->enc->sample_fmt;
                of->sample_rate = sc->enc->sample_rate;
                av_channel_layout_copy(&of->ch_layout, &sc->enc->ch_layout);
                av_frame_get_buffer(of, 0);
                int r = swr_convert(sc->swr, (uint8_t**)of->data, out_nb, nullptr, 0);
                if (r > 0) av_audio_fifo_write(sc->fifo, (void**)of->data, r);
                av_frame_free(&of);
            }
            int fsz = sc->enc->frame_size > 0 ? sc->enc->frame_size : 1024;
            while (av_audio_fifo_size(sc->fifo) > 0) {
                int nb = av_audio_fifo_size(sc->fifo);
                if (nb > fsz) nb = fsz;
                AVFrame *of = av_frame_alloc();
                of->nb_samples = nb;
                of->format = sc->enc->sample_fmt;
                of->sample_rate = sc->enc->sample_rate;
                av_channel_layout_copy(&of->ch_layout, &sc->enc->ch_layout);
                av_frame_get_buffer(of, 0);
                av_audio_fifo_read(sc->fifo, (void**)of->data, nb);
                of->pts = sc->next_pts;
                sc->next_pts += nb;
                encode_frame(sc->enc, i, of);
                av_frame_free(&of);
            }
            encode_frame(sc->enc, i, nullptr);
        } else {
            encode_frame(sc->enc, i, nullptr);
        }
    }
    av_frame_free(&frame);
}

int FFmpegTranscode2(int argc, char **argv) {
    if (argc < 3) return 1;
    if (open_input(argv[1]) < 0) return 1;
    if (open_output(argv[1], argv[2]) < 0) return 1;

    AVPacket *pkt = av_packet_alloc();
    AVFrame *frame = av_frame_alloc();

    while (av_read_frame(ifmt, pkt) >= 0) {
        int idx = pkt->stream_index;
        if (idx < 0 || idx >= nb_streams || !ctxs[idx].enc) {
            av_packet_unref(pkt);
            continue;
        }
        AVCodecContext *dc = ctxs[idx].dec;
        if (avcodec_send_packet(dc, pkt) >= 0) {
            while (avcodec_receive_frame(dc, frame) >= 0) {
                if (dc->codec_type == AVMEDIA_TYPE_AUDIO)
                    process_audio(idx, frame);
                else {
                    frame->pts = av_rescale_q(frame->pts, dc->pkt_timebase, ctxs[idx].enc->time_base);
                    encode_frame(ctxs[idx].enc, idx, frame);
                }
                av_frame_unref(frame);
            }
        }
        av_packet_unref(pkt);
    }

    flush_all();
    av_write_trailer(ofmt);

    av_frame_free(&frame);
    av_packet_free(&pkt);

    for (int i = 0; i < nb_streams; i++) {
        if (ctxs[i].fifo) av_audio_fifo_free(ctxs[i].fifo);
        if (ctxs[i].swr) swr_free(&ctxs[i].swr);
        avcodec_free_context(&ctxs[i].dec);
        avcodec_free_context(&ctxs[i].enc);
    }
    free(ctxs);
    avformat_close_input(&ifmt);
    if (ofmt && !(ofmt->oformat->flags & AVFMT_NOFILE))
        avio_closep(&ofmt->pb);
    avformat_free_context(ofmt);
    return 0;
}