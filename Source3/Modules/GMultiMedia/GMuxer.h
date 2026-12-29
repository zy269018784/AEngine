#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GCore/Container/GVector.h>
#include <GCore/Container/GMap.h>
#include <GMultiMedia/GStream.h>
#include <GMultiMedia/GCodecContext.h>
#include <GMultiMedia/GEncoder.h>
#include <GMultiMedia/GSwrContext.h>
#include <GMultiMedia/GSwsContext.h>

#include <GMath/Types/BasicTypes.h>

#include "GCore/Container/GMap.h"

extern "C" {
    #include <libavcodec/avcodec.h>
    #include <libavformat/avformat.h>
    #include <libavformat/avio.h>
    #include <libavdevice/avdevice.h>
    #include <libavfilter/avfilter.h>
    #include <libavutil/error.h>
}
using namespace GCore;
/*
 * 视频容器:
 *  mp4
 *  flv
 *  mkv
 *  avi
 * 音频容器:
 *  mp3
 *  ogg
 *  flac
 *  aac
 *  Opus
 */
namespace GMultiMedia
{
    class GEXPORT GMuxer : public GObject
    {
    public:
        GMuxer(GObject* Parent = nullptr);
        ~GMuxer();
        //int AddVideoStream(int TimeBase);
        int AddAudioStream(int TimeBase);
        //GStream *GetVideoStream();
        GStream *GetAudioStream();
        GCodec *GetVideoCodec();
        GCodec *GetAudioCodec();
        GCodecContext *GetVideoCodecContext();
        GCodecContext *GetAudioCodecContext();

        int AddVideoCodecContext(enum AVCodecID CodecID, int BitRate, int Width, int Height,
                   AVRational TimeBase, AVPixelFormat PixelFormat, int GopSize, int MaxBFrames, int MaxBDecision);

        int AddAudioCodecContext(enum AVCodecID CodecID, int BitRate, int SampleRate, AVChannelLayout *Layout);

        /**
         * @brief Encode one video/audio frame and send it to the muxer.
         *
         * Sends @p frame to the encoder @p c, then drains all available packets
         * from the encoder, rescales each packet's timestamps from the codec
         * time base to the stream time base, and writes it to @p fmt_ctx.
         *
         * Passing @p frame as @c nullptr signals end-of-stream: the encoder is
         * flushed and any remaining buffered packets are written out.
         *
         * @param fmt_ctx Output format context used for interleaved writing.
         * @param c       Encoder codec context.
         * @param st      Output stream the packets belong to.
         * @param frame   Frame to encode, or @c nullptr to flush the encoder.
         * @param pkt     Reusable packet buffer for receiving encoded packets.
         *
         * @return @c 1 when encoding is finished (encoder flushed / EOF),
         *         @c 0 when more frames may still be encoded,
         *         negative value on error.
         */
        int WriteFrame(GEncoder *Encoder, GFormatContext *fmt_ctx, GStream *st, GFrame *frame, GPacket *pkt);

        int WriteVideoFrame(int StreamIndex, GFrame *frame);
        int WriteAudioFrame(int StreamIndex, GFrame *frame);

        int AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename);
        GFormatContext *GetFormatContext();
        int WriteHeader(AVDictionary **options);
        int WriteTrailer();

        int AllocVideoFrame();
        int AllocVideoTmpFrame(enum AVPixelFormat PixelFormat);
        int AllocAudioFrame(int nb_samples);
        int AllocAudioTmpFrame(enum AVSampleFormat SampleFormat, int nb_samples);
        GFrame* GetVideoFrame();
        GFrame* GetAudioFrame();
        GFrame* GetVideoTmpFrame();
        GFrame* GetAudioTmpFrame();


        int OpenVideoCodec();
        int OpenAudioCodec();

        GSwrContext *GetSwrContext();
        GSwsContext *GetSwsContext();

        int AllocSwrContext();
        int AllocSwsContext();

        GFrame *AllocFrame();
        static GFrame *AllocFrame(enum AVPixelFormat pix_fmt, int width, int height);
        static GFrame *AllocAudioFrame(enum AVSampleFormat sample_fmt,
                                  const AVChannelLayout *channel_layout,
                                  int sample_rate, int nb_samples);

        GInt64 GetVideoNextPts();
        GInt64 GetAudioNextPts();

        void SetVideoNextPts(GInt64 pts);
        void SetAudioNextPts(GInt64 pts);
        void AddVideoNextPts(GInt64 pts);
        void AddAudioNextPts(GInt64 pts);

        GBool HasMoreVideoFrames(GInt64 ts_b);
        GBool HasMoreAudioFrames(GInt64 ts_b);

        GBool IsVideoNext();

        int SwrConvertAudio(int out_count);

        GBool NeedGlobalHeader();
        void VideoAddGlobalHeader();
        void AudioAddGlobalHeader();

        GBool HasVideoCodec();
        GBool HasAudioCodec();

        int InitVideo(enum AVCodecID CodecID, int BitRate, int Width, int Height,
           int FrameRate, AVPixelFormat PixelFormat, int GopSize, int MaxBFrames, int MaxBDecision);
        int InitAudio(enum AVCodecID CodecID, int BitRate, int SampleRate, AVChannelLayout *Layout, int FrameRate);

        void Free();

        int AvioOpen(const char *url, int flags);
        int AvioClosep();

        GFrame *GetVideoFrame2(GFrame *frame);

        GStream *NewStream();

        AVStream *GetStream(int Index) const;
        GStream *GetGStream(int Index) const;

      //  int InterleavedWriteFrame(AVPacket *pkt);

        int InterleavedWriteFrame(GPacket *pkt);

        int AddVideoEncoder(enum AVCodecID CodecID, int BitRate, int Width, int Height,
                   AVRational TimeBase, AVPixelFormat PixelFormat, int GopSize);
        int AddAudioEncoder(enum AVCodecID CodecID, int BitRate, int SampleRate, AVChannelLayout *Layout);
        GEncoder *GetVideoEncoder(enum AVCodecID CodecID);
        GEncoder *GetAudioEncoder(enum AVCodecID CodecID);

    private:
        GFormatContext *FormatContext = nullptr;

       // GStream *VideoStream = nullptr;
        GStream *AudioStream = nullptr;
        GFrame *VideoFrame = nullptr;
        GFrame *VideoTmpFrame = nullptr;
        GFrame *AudioFrame = nullptr;
        GFrame *AudioTmpFrame = nullptr;

        GSwrContext *SwrContext = nullptr;
        GSwsContext *SwsContext = nullptr;

        GInt64 VideoNextPts = 0;
        GInt64 AudioNextPts = 0;

        GEncoder *VideoEncoder = nullptr;
        GEncoder *AudioEncoder = nullptr;

        GVector<GStream *> Streams;

        /*
         * 一个流一个Encoder
         */
        GMap<enum AVCodecID, GEncoder *> VideoEncoders;
        GMap<enum AVCodecID, GEncoder *> AudioEncoders;

        /*
         * first: Stream Index
         */
        GMap<int, GEncoder *> Encoders;
        GMap<int, GEncoder *> VideoEncoders2;
        GMap<int, GEncoder *> AudioEncoders2;
    };
}

