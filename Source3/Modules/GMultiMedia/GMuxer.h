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

#include <../GCore/Types/BasicTypes.h>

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
    /*
     * GFrame: 保存要写入的数据
     * int:   frame index
     */
    using FillFrameHandle = std::function<int (GFrame *, int)>;
    class GEXPORT GMuxer : public GObject
    {
    public:
        GMuxer(GObject* Parent = nullptr);
        ~GMuxer();
    public:
        /*
         * FFmpeg Wrapper
         */
        int QueryCodec(enum AVCodecID codec_id,  int std_compliance);
        /*
         * 打开上下文
         */
        int AllocOutputContext2(const AVOutputFormat *oformat, const char *format_name, const char *filename);
        /*
         * 释放上下文
         */
        void Free();
        /*
         * 打开文件IO
         */
        int AvioOpen(const char *url, int flags);
        /*
         * 关闭文件IO
         */
        int AvioClosep();
        /*
         * 写头部
         */
        int WriteHeader(AVDictionary **options);
        /*
         * 写尾部
         */
        int WriteTrailer();
    public:
        /*
         * Setter & Getter
         * /
         /*
         * 获取上下文
         */
        GFormatContext *GetFormatContext();
        /*
         * 获取流的原始数据
         */
        GFrame *GetFrame(int StreamIndex) const;
        /*
         * 获取流的编码器
         */
        GEncoder *GetEncoder(int StreamIndex) const;
        /*
         * 获取流
         */
        GStream *GetStream(int Index) const;

        /*
          * 流PTS
          */
        GInt64 GetPTS(int StreamIndex) const;
        void SetPTS(int StreamIndex, GInt64 pts);
        void AddPTS(int StreamIndex, GInt64 pts);

        /*
         * 时长
         */
        GInt64 GetDuration() const;
        void SetDuration(GInt64 duration);
    public:
        /*
         * Utils
         */
        void PrintSupportedCodecs();
    public:

        /*
         * 添加视频流
         */
        int AddVideoStream(enum AVCodecID CodecID, int BitRate, int Width, int Height,
           int FrameRate, AVPixelFormat PixelFormat, int GopSize, int MaxBFrames, int MaxBDecision);
        /*
         * 添加音频流
         */
        int AddAudioStream(enum AVCodecID CodecID, int BitRate, int SampleRate, AVChannelLayout *Layout, int FrameRate);
        /*
         * 创建视频编码器
         */
        int CreateVideoEncoder(enum AVCodecID CodecID, int BitRate, int Width, int Height,
                   AVRational TimeBase, AVPixelFormat PixelFormat, int GopSize, int MaxBFrames, int MaxBDecision);
        /*
         * 创建音频编码器
         */
        int CreateAudioEncoder(enum AVCodecID CodecID, int BitRate, int SampleRate, AVChannelLayout *Layout);

        /*
         * 编码, mux到文件.
         */
        int WriteFrame(GEncoder *Encoder, GFormatContext *fmt_ctx, GStream *st, GFrame *frame, GPacket *pkt);
        int WriteFrame(int StreamIndex, GFrame *frame);
        int WriteFrame(int StreamIndex, FillFrameHandle Callback);
        int WriteAudioFrame(int StreamIndex, FillFrameHandle Callback);
        /*
         * 编码外部传入的Frame
         */
        int InterleavedWriteFrame(int StreamIndex,GFrame* Frame);

        /*
         * 判断流还能写帧
         */
        GBool StreamHasMoreFrames(int StreamIndex, GInt64 ts_b);

        /*
         * 是否需要全局头
         */
        GBool NeedGlobalHeader();

        /*
         * 是否支持视频编码
         */
        GBool HasVideoCodec();

        /*
         * 是否支持音频编码
         */
        GBool HasAudioCodec();

        /*
         * 新建流
         */
        GStream *NewStream();


        /*
         * to do: 多个流怎么处理
         */
        GBool IsVideoNext(int StreamIndex);

        int SwrConvertAudio(int StreamIndex, int out_count);

        int InterleavedWriteFrame(GPacket *pkt);

        /*
         * remuxer 用到
         */
        int AddVideoEncoder(enum AVCodecID CodecID, int BitRate, int Width, int Height,
                   AVRational TimeBase, AVPixelFormat PixelFormat, int GopSize);
        int AddAudioEncoder(enum AVCodecID CodecID, int BitRate, int SampleRate, AVChannelLayout *Layout);
        GEncoder *GetVideoEncoder(enum AVCodecID CodecID);
        GEncoder *GetAudioEncoder(enum AVCodecID CodecID);

        int AllocAudioFrame(int nb_samples);
        int AllocAudioTmpFrame(enum AVSampleFormat SampleFormat, int nb_samples);
      //  GFrame* GetAudioFrame();
        GFrame* GetAudioTmpFrame();

        GSwrContext *GetSwrContext();
        GSwsContext *GetSwsContext();

        int AllocSwrContext();
        int AllocSwsContext();

        // GFrame *AllocFrame();
        static GFrame *AllocFrame(enum AVPixelFormat pix_fmt, int width, int height);
        static GFrame *AllocAudioFrame(enum AVSampleFormat sample_fmt,
                                  const AVChannelLayout *channel_layout,
                                  int sample_rate, int nb_samples);

    private:
        /*
         * 上下文
         */
        GFormatContext *FormatContext = nullptr;
        /*
         * 所有的流
         * 每个流有一个编码器, 一个Frame.
         * Frame保存原始数据
         */
        GVector<GStream *> Streams;
        GVector<GEncoder *> Encoders;
        GVector<GFrame *> Frames;
        GVector<GInt64> PTSs;
        /*
         * 时长
         */
        GInt64 Duration = 0;
        /*
         * remuxer 用到
         */
        GMap<enum AVCodecID, GEncoder *> VideoEncoders;
        GMap<enum AVCodecID, GEncoder *> AudioEncoders;

        GFrame *AudioTmpFrame = nullptr;

        GSwrContext *SwrContext = nullptr;
        GSwsContext *SwsContext = nullptr;
    };
}

