#include <GMultiMedia/GEncoder.h>

namespace GMultiMedia
{
    GEncoder::GEncoder(enum AVCodecID InCodecID, GObject* Parent)
        :  GObject(Parent)
    {
        Codec = new GCodec();
        Codec->FindEncoder(InCodecID);

        CodecContext = new GCodecContext();
        CodecContext->Alloc(Codec);

        Packet = new GPacket();
        Packet->Alloc();
    }

    GEncoder::~GEncoder()
    {
        delete CodecContext;
        delete Codec;
    }

    int GEncoder::CodecOpen2(AVDictionary **options)
    {
        return CodecContext->CodecOpen2(Codec, options);
    }

    int GEncoder::CodecOpen2()
    {
        int ret = 0;
        AVDictionary *opt_arg = nullptr;
        AVDictionary *opt = nullptr;
        av_dict_copy(&opt, opt_arg, 0);
        ret = CodecContext->CodecOpen2(Codec, &opt);
        av_dict_free(&opt);
        return ret;
    }

    void GEncoder::AddGlobalHeader()
    {
        CodecContext->AddGlobalHeader();
    }

    AVRational GEncoder::GetTimeBase()
    {
        return CodecContext->GetTimeBase();
    }

    void GEncoder::SetPixelFormat(AVPixelFormat Format)
    {
        CodecContext->SetPixelFormat(Format);
    }

    void GEncoder::SetWidth(int Width)
    {
        CodecContext->SetWidth(Width);
    }

    void GEncoder::SetHeight(int Height)
    {
        CodecContext->SetHeight(Height);
    }

    void GEncoder::SetTimeBase(int TimeBase)
    {
        CodecContext->SetTimeBase(TimeBase);
    }

    void GEncoder::SetTimeBase(AVRational TimeBase)
    {
        CodecContext->SetTimeBase(TimeBase);
    }

    void GEncoder::SetMaxBFrames(int Count)
    {
        CodecContext->SetMaxBFrames(Count);
    }

    int GEncoder::GetMaxBFrames() const
    {
        return CodecContext->GetMaxBFrames();
    }

    void GEncoder::SetMaxBDecision(int Count)
    {
        CodecContext->SetMaxBDecision(Count);
    }

    int GEncoder::GetMaxBDecision() const
    {
        return CodecContext->GetMaxBDecision();
    }

    void GEncoder::SetGopSize(int Size)
    {
        CodecContext->SetGopSize(Size);
    }

    int GEncoder::GetGopSize() const
    {
        return CodecContext->GetGopSize();
    }

    enum AVCodecID GEncoder::GetCodecID() const
    {
        return CodecContext->GetCodecID();
    }


    int GEncoder::GetWidth() const
    {
        return CodecContext->GetWidth();
    }

    int GEncoder::GetHeight() const
    {
        return CodecContext->GetHeight();
    }

    enum AVPixelFormat GEncoder::GetPixelFormat() const
    {
        return CodecContext->GetPixelFormat();
    }

    void GEncoder::SetFrameRate(int Rate)
    {
        CodecContext->SetFrameRate(Rate);
    }

    enum AVSampleFormat GEncoder::GetSampleFormat() const
    {
        return CodecContext->GetSampleFormat();
    }

    int GEncoder::GetSampleRate() const
    {
        return CodecContext->GetSampleRate();
    }

    AVChannelLayout* GEncoder::GetChannelLayout() const
    {
        return CodecContext->GetChannelLayout();
    }

    void GEncoder::SetFrameSize(int FrameSize)
    {
        return CodecContext->SetFrameSize(FrameSize);
    }

    int GEncoder::GetFrameSize() const
    {
        return CodecContext->GetFrameSize();
    }

    void GEncoder::SetBitRate(int Rate)
    {
        CodecContext->SetBitRate(Rate);
    }

    int GEncoder::GetBitRate() const
    {
        return CodecContext->GetBitRate();
    }

    void GEncoder::SetSampleFormat(AVSampleFormat Format)
    {
        CodecContext->SetSampleFormat(Format);
    }

    void GEncoder::SetSampleRate(int Rate)
    {
        CodecContext->SetSampleRate(Rate);
    }

    int GEncoder::GetSupportedConfig(const AVCodec *codec, enum AVCodecConfig config,
                                 unsigned flags, const void **out_configs,
                                 int *out_num_configs)
    {
        return CodecContext->GetSupportedConfig(codec, config, flags, out_configs, out_num_configs);
    }

    int GEncoder::ChannelLayoutCopy(const AVChannelLayout *src)
    {
        return CodecContext->ChannelLayoutCopy(src);
    }

    int GEncoder::EncodeOneFrame(GStream *st, GFrame *frame, GPacket *pkt, EncodedDataHandle Callback)
    {
        int ret;


        return ret == AVERROR_EOF ? 1 : 0;
    }

    int GEncoder::EncodeFrame(GStream *st, GFrame *frame, GPacket *pkt, EncodedDataHandle Callback)
    {
        int ret;

        // send the frame to the encoder
        ret = CodecContext->SendFrame(frame);
        if (ret < 0) {
            fprintf(stderr, "Error sending a frame to the encoder: %d\n", ret);
            return -1;

        }

        while (ret >= 0) {
            // Read encoded data from the encoder.
            ret = CodecContext->ReceivePacket(pkt);
            if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF)
                break;
            else if (ret < 0) {
                return -1;
            }

            /* rescale output packet timestamp values from codec to stream timebase */
            pkt->RescaleTs(CodecContext->GetTimeBase(), st->GetTimeBase());
            pkt->SetStreamIndex(st->GetIndex());

            /*
            * 调用回调, 处理编码后的packet
            */
            ret = Callback(pkt);
            if (ret < 0) {
                fprintf(stderr, "Error while Callback: %d\n", ret);
                return -1;
            }
        }

        return ret == AVERROR_EOF ? 1 : 0;
    }
}