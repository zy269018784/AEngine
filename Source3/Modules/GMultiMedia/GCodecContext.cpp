#include <GMultiMedia/GCodecContext.h>

#include <GMultiMedia/GFrame.h>
#include <GMultiMedia/GPacket.h>

#include "GCodec.h"

namespace GMultiMedia
{
    GCodecContext::GCodecContext(GObject* Parent) : GObject(Parent)
    {

    }

    GCodecContext::~GCodecContext()
    {
        Free();
    }

    void GCodecContext::Alloc(GCodec *codec)
    {
        Handle = avcodec_alloc_context3(codec->GetHandle());
    }

    void GCodecContext::Alloc(const AVCodec *codec)
    {
        Handle = avcodec_alloc_context3(codec);
    }

    void GCodecContext::Alloc(const GCodec *codec)
    {
        if (codec)
            Handle = avcodec_alloc_context3(codec->GetHandle());
    }

    int GCodecContext::GetWidth() const
    {
        return Handle->width;
    }

    int GCodecContext::GetHeight() const
    {
        return Handle->height;
    }

    enum AVPixelFormat GCodecContext::GetPixelFormat() const
    {
        return Handle->pix_fmt;
    }

    void GCodecContext::Free()
    {
        avcodec_free_context(&Handle);
        Handle = nullptr;
    }

    void GCodecContext::SetTimeBase(int TimeBase)
    {
        Handle->time_base.num = 1;
        Handle->time_base.den = TimeBase;
    }

    void GCodecContext::SetTimeBase(AVRational TimeBase)
    {
        Handle->time_base = TimeBase;
    }

    AVRational GCodecContext::GetTimeBase()
    {
        return Handle->time_base;
    }

    AVRational GCodecContext::GetFrameRate() const
    {
        return Handle->framerate;
    }

    void GCodecContext::SetFrameRate(int FrameRate)
    {
        Handle->framerate.num = FrameRate;
        Handle->framerate.den = 1;
    }

    void GCodecContext::SetBitRate(int Rate)
    {
        Handle->bit_rate = Rate;
    }

    int GCodecContext::GetBitRate() const
    {
        return Handle->bit_rate;
    }

    void GCodecContext::SetSampleRate(int Rate)
    {
        Handle->sample_rate = Rate;
    }

    int GCodecContext::GetSampleRate() const
    {
        return Handle->sample_rate;
    }

    void GCodecContext::SetWidth(int Width)
    {
        Handle->width = Width;
    }

    void GCodecContext::SetHeight(int Height)
    {
        Handle->height = Height;
    }

    void GCodecContext::SetMaxBFrames(int Count)
    {
        Handle->max_b_frames = Count;
    }

    int GCodecContext::GetMaxBFrames() const
    {
        return Handle->max_b_frames;
    }

    void GCodecContext::SetMaxBDecision(int Count)
    {
        Handle->mb_decision = Count;
    }

    int GCodecContext::GetMaxBDecision() const
    {
        return Handle->mb_decision;
    }

    void GCodecContext::SetGopSize(int Size)
    {
        Handle->gop_size = Size;
    }

    int GCodecContext::GetGopSize() const
    {
        return Handle->gop_size;
    }

    void GCodecContext::SetPixelFormat(AVPixelFormat Format)
    {
        Handle->pix_fmt = Format;
    }

    void GCodecContext::SetSampleFormat(AVSampleFormat Format)
    {
        Handle->sample_fmt = Format;
    }

    int GCodecContext::CodecOpen2(const AVCodec *codec, AVDictionary **options)
    {
        return avcodec_open2(Handle, codec, options);
    }

    int GCodecContext::CodecOpen2(const GCodec *codec, AVDictionary **options)
    {
        return avcodec_open2(Handle, codec->GetHandle(), options);
    }

    int GCodecContext::SendFrame(const AVFrame *Frame)
    {
        return avcodec_send_frame(Handle, Frame);
    }

    int GCodecContext::SendFrame(const GFrame *Frame)
    {
        /*
         * frame为空的时候, 还是要第用WriteFrame, ffmpeg需要, 不调用就会报错
         */
        if (!Frame)
            return avcodec_send_frame(Handle, nullptr);
        return avcodec_send_frame(Handle, Frame->GetHandle());
    }


    int GCodecContext::SendPacket(const GPacket *Packet)
    {
        if (!Packet)
            return avcodec_send_packet(Handle, nullptr);
        return avcodec_send_packet(Handle, Packet->GetHandle());
    }

    int GCodecContext::SendPacket(const AVPacket *Packet)
    {
        return avcodec_send_packet(Handle, Packet);
    }

    int GCodecContext::ReceiveFrame(GFrame *frame)
    {
        if (!frame)
            return avcodec_receive_frame(Handle, nullptr);
        return avcodec_receive_frame(Handle, frame->GetHandle());
    }

    int GCodecContext::ReceiveFrame(AVFrame *frame)
    {
        return avcodec_receive_frame(Handle, frame);
    }

    int GCodecContext::ReceivePacket(AVPacket *Pkt)
    {
        return avcodec_receive_packet(Handle, Pkt);
    }

    int GCodecContext::ReceivePacket(GPacket *Pkt)
    {
        return avcodec_receive_packet(Handle, Pkt->GetHandle());
    }

    int GCodecContext::GetSupportedConfig(const AVCodec *codec, enum AVCodecConfig config,
                                 unsigned flags, const void **out_configs,
                                 int *out_num_configs)
    {
        return avcodec_get_supported_config(Handle, codec, config, flags, out_configs, out_num_configs);
    }

    int GCodecContext::ChannelLayoutCopy(const AVChannelLayout *src)
    {
        return av_channel_layout_copy(&Handle->ch_layout, src);
    }

    AVChannelLayout *GCodecContext::GetChannelLayout() const
    {
        return &Handle->ch_layout;
    }

    void GCodecContext::SetFrameSize(int FrameSize)
    {
        Handle->frame_size = FrameSize;
    }

    int GCodecContext::GetFrameSize() const
    {
        return Handle->frame_size;
    }

    enum AVSampleFormat GCodecContext::GetSampleFormat() const
    {
        return Handle->sample_fmt;
    }

    void GCodecContext::AddGlobalHeader()
    {
        Handle->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
    }

    void GCodecContext::SetCodecID( enum AVCodecID codec_id)
    {
        Handle->codec_id = codec_id;
    }

    enum AVCodecID GCodecContext::GetCodecID() const
    {
        return Handle->codec_id;
    }

    int GCodecContext::CodecParametersToContext(const struct AVCodecParameters *par)
    {
        return avcodec_parameters_to_context(Handle, par);
    }
}
