#include "GMultiMedia/GDemuxer.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/opt.h>
#include <libavutil/channel_layout.h>
}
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

using namespace GMultiMedia;

typedef struct StreamContext {
    AVCodecContext *dec_ctx;
    AVCodecContext *enc_ctx;
    int64_t pts_offset;
    int64_t dts_offset;
    int64_t last_dts;
    int first_pkt;
} StreamContext;

static AVFormatContext *ifmt_ctx;
static AVFormatContext *ofmt_ctx;
static StreamContext *stream_ctx;

static GDeMuxer *Demuxer = nullptr;
static GMuxer *Muxer = nullptr;

// 修正时间戳：独立重置偏移，强制 DTS 严格递增
static void fix_ts(AVPacket *pkt, StreamContext *sc)
{
    if (pkt->dts == AV_NOPTS_VALUE || pkt->pts == AV_NOPTS_VALUE)
        return;

    // 第一个包：记录偏移基准，后续都减去它，使每个流从 0 开始
    if (sc->first_pkt) {
        sc->pts_offset = pkt->pts;
        sc->dts_offset = pkt->dts;
        sc->last_dts = -1; // 保证第一个 DTS 至少为 0
        sc->first_pkt = 0;
    }

    pkt->pts -= sc->pts_offset;
    pkt->dts -= sc->dts_offset;

    // 强制 DTS 严格递增
    if (pkt->dts <= sc->last_dts)
        pkt->dts = sc->last_dts + 1;
    sc->last_dts = pkt->dts;

    // 保证 PTS >= DTS（禁用 B 帧后理论上已成立，这里做最后保护）
    if (pkt->pts < pkt->dts)
        pkt->pts = pkt->dts;
}

static int open_input_file(const char *filename)
{
    int ret;
    unsigned int i;

    if ((ret = avformat_open_input(&ifmt_ctx, filename, NULL, NULL)) < 0)
        return ret;
    if ((ret = avformat_find_stream_info(ifmt_ctx, NULL)) < 0)
        return ret;

    stream_ctx = static_cast<StreamContext *>(
        av_calloc(ifmt_ctx->nb_streams, sizeof(*stream_ctx)));
    if (!stream_ctx)
        return AVERROR(ENOMEM);

    for (i = 0; i < ifmt_ctx->nb_streams; i++) {
        AVStream *stream = ifmt_ctx->streams[i];
        const AVCodec *dec = avcodec_find_decoder(stream->codecpar->codec_id);
        AVCodecContext *codec_ctx;
        if (!dec) return AVERROR_DECODER_NOT_FOUND;

        codec_ctx = avcodec_alloc_context3(dec);
        if (!codec_ctx) return AVERROR(ENOMEM);

        ret = avcodec_parameters_to_context(codec_ctx, stream->codecpar);
        if (ret < 0) return ret;

        codec_ctx->pkt_timebase = stream->time_base;

        if (codec_ctx->codec_type == AVMEDIA_TYPE_VIDEO ||
            codec_ctx->codec_type == AVMEDIA_TYPE_AUDIO) {
            ret = avcodec_open2(codec_ctx, dec, NULL);
            if (ret < 0) return ret;
        }

        stream_ctx[i].dec_ctx = codec_ctx;
        stream_ctx[i].first_pkt = 1;
        stream_ctx[i].last_dts = -1;
    }
    return 0;
}

static int open_output_file(const char *filename)
{
    AVStream *out_stream;
    AVCodecContext *dec_ctx, *enc_ctx;
    const AVCodec *encoder;
    int ret;
    unsigned int i;

    ofmt_ctx = NULL;
    avformat_alloc_output_context2(&ofmt_ctx, NULL, NULL, filename);
    if (!ofmt_ctx) return AVERROR_UNKNOWN;

    for (i = 0; i < ifmt_ctx->nb_streams; i++) {
        out_stream = avformat_new_stream(ofmt_ctx, NULL);
        if (!out_stream) return AVERROR(ENOMEM);

        dec_ctx = stream_ctx[i].dec_ctx;

        if (dec_ctx->codec_type == AVMEDIA_TYPE_VIDEO ||
            dec_ctx->codec_type == AVMEDIA_TYPE_AUDIO) {
            encoder = avcodec_find_encoder(dec_ctx->codec_id);
            if (!encoder) return AVERROR_INVALIDDATA;

            enc_ctx = avcodec_alloc_context3(encoder);
            if (!enc_ctx) return AVERROR(ENOMEM);

            if (dec_ctx->codec_type == AVMEDIA_TYPE_VIDEO) {
                enc_ctx->height = dec_ctx->height;
                enc_ctx->width = dec_ctx->width;
                enc_ctx->sample_aspect_ratio = dec_ctx->sample_aspect_ratio;
                enc_ctx->pix_fmt = encoder->pix_fmts[0];
                enc_ctx->framerate = dec_ctx->framerate;
                enc_ctx->time_base = av_inv_q(enc_ctx->framerate);
                if (enc_ctx->time_base.num <= 0 || enc_ctx->time_base.den <= 0) {
                    enc_ctx->time_base = {1, 25};
                }

                // 【关键】禁用 B 帧，从根源避免 PTS < DTS
                enc_ctx->max_b_frames = 0;
            } else {
                enc_ctx->sample_rate = dec_ctx->sample_rate;
                av_channel_layout_copy(&enc_ctx->ch_layout, &dec_ctx->ch_layout);
                enc_ctx->sample_fmt = encoder->sample_fmts[0];
                enc_ctx->time_base = {1, enc_ctx->sample_rate};
            }

            if (ofmt_ctx->oformat->flags & AVFMT_GLOBALHEADER)
                enc_ctx->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;

            ret = avcodec_open2(enc_ctx, encoder, NULL);
            if (ret < 0) return ret;

            // 必须在 open 之后拷贝参数，确保 extradata (SPS/PPS) 正确写入[reference:2]
            ret = avcodec_parameters_from_context(out_stream->codecpar, enc_ctx);
            if (ret < 0) return ret;

            out_stream->time_base = enc_ctx->time_base;
            out_stream->r_frame_rate = enc_ctx->framerate;
            out_stream->avg_frame_rate = enc_ctx->framerate;
            stream_ctx[i].enc_ctx = enc_ctx;
        } else {
            ret = avcodec_parameters_copy(out_stream->codecpar,
                                          ifmt_ctx->streams[i]->codecpar);
            if (ret < 0) return ret;
            out_stream->time_base = ifmt_ctx->streams[i]->time_base;
        }
    }

    if (!(ofmt_ctx->oformat->flags & AVFMT_NOFILE)) {
        ret = avio_open(&ofmt_ctx->pb, filename, AVIO_FLAG_WRITE);
        if (ret < 0) return ret;
    }

    ret = avformat_write_header(ofmt_ctx, NULL);
    if (ret < 0) return ret;
    return 0;
}

static int process_packet(AVPacket *pkt)
{
    int stream_index = pkt->stream_index;
    AVStream *out_stream = ofmt_ctx->streams[stream_index];
    AVCodecContext *dec_ctx = stream_ctx[stream_index].dec_ctx;
    AVCodecContext *enc_ctx = stream_ctx[stream_index].enc_ctx;
    AVFrame *frame = av_frame_alloc();
    int ret;

    // 流拷贝分支（字幕等）
    if (!enc_ctx) {
        av_packet_rescale_ts(pkt, ifmt_ctx->streams[stream_index]->time_base,
                             out_stream->time_base);
        fix_ts(pkt, &stream_ctx[stream_index]);
        pkt->pos = -1;
        ret = av_interleaved_write_frame(ofmt_ctx, pkt);
        av_frame_free(&frame);
        return ret;
    }

    ret = avcodec_send_packet(dec_ctx, pkt);
    if (ret < 0) goto end;

    while (ret >= 0) {
        ret = avcodec_receive_frame(dec_ctx, frame);
        if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF)
            break;
        if (ret < 0) goto end;

        // 使用解码器帧的自有时间戳
        frame->pts = frame->best_effort_timestamp;

        ret = avcodec_send_frame(enc_ctx, frame);
        if (ret < 0) goto end;

        while (ret >= 0) {
            AVPacket *out_pkt = av_packet_alloc();
            ret = avcodec_receive_packet(enc_ctx, out_pkt);
            if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
                av_packet_free(&out_pkt);
                break;
            }
            if (ret < 0) {
                av_packet_free(&out_pkt);
                goto end;
            }

            out_pkt->stream_index = stream_index;
            av_packet_rescale_ts(out_pkt, enc_ctx->time_base,
                                 out_stream->time_base);
            fix_ts(out_pkt, &stream_ctx[stream_index]);
            out_pkt->pos = -1;

            ret = av_interleaved_write_frame(ofmt_ctx, out_pkt);
            av_packet_free(&out_pkt);
            if (ret < 0) goto end;
        }
        av_frame_unref(frame);
    }

end:
    av_frame_free(&frame);
    return ret;
}

static int flush_encoder(int stream_index)
{
    AVCodecContext *enc_ctx = stream_ctx[stream_index].enc_ctx;
    AVStream *out_stream = ofmt_ctx->streams[stream_index];
    int ret;

    if (!enc_ctx) return 0;

    ret = avcodec_send_frame(enc_ctx, NULL);
    if (ret < 0) return ret;

    while (1) {
        AVPacket *out_pkt = av_packet_alloc();
        ret = avcodec_receive_packet(enc_ctx, out_pkt);
        if (ret == AVERROR_EOF || ret == AVERROR(EAGAIN)) {
            av_packet_free(&out_pkt);
            break;
        }
        if (ret < 0) {
            av_packet_free(&out_pkt);
            return ret;
        }

        out_pkt->stream_index = stream_index;
        av_packet_rescale_ts(out_pkt, enc_ctx->time_base,
                             out_stream->time_base);
        fix_ts(out_pkt, &stream_ctx[stream_index]);
        out_pkt->pos = -1;

        ret = av_interleaved_write_frame(ofmt_ctx, out_pkt);
        av_packet_free(&out_pkt);
        if (ret < 0) return ret;
    }
    return 0;
}

int TranscodeMain(int argc, char **argv)
{
    int ret = 0;
    Demuxer = new GDeMuxer();
    ret = Demuxer->OpenInput("1.mp4", NULL, NULL);
    if (ret < 0)
        return ret;

    Demuxer->FormatFindStreamInfo(nullptr);
    printf("GetNBStreams = %d\n", Demuxer->GetNBStreams());
    return 0;
}

int FFmpegTranscode2(int argc, char **argv)
{
    return TranscodeMain(argc, argv);
    int ret;
    AVPacket *pkt = NULL;

    if (argc != 3) return 1;

    if ((ret = open_input_file(argv[1])) < 0) goto end;
    if ((ret = open_output_file(argv[2])) < 0) goto end;

    pkt = av_packet_alloc();
    if (!pkt) {
        ret = AVERROR(ENOMEM);
        goto end;
    }

    while (1) {
        ret = av_read_frame(ifmt_ctx, pkt);
        if (ret < 0) break;

        ret = process_packet(pkt);
        av_packet_unref(pkt);
        if (ret < 0) break;
    }

    for (unsigned int i = 0; i < ifmt_ctx->nb_streams; i++) {
        if (stream_ctx[i].enc_ctx)
            flush_encoder(i);
    }

    av_write_trailer(ofmt_ctx);

end:
    av_packet_free(&pkt);
    avformat_close_input(&ifmt_ctx);
    if (ofmt_ctx && !(ofmt_ctx->oformat->flags & AVFMT_NOFILE))
        avio_closep(&ofmt_ctx->pb);
    avformat_free_context(ofmt_ctx);
    return ret < 0;
}