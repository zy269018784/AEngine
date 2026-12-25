#include <ImfChannelList.h>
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

#define STREAM_DURATION   10.0
#define STREAM_FRAME_RATE 25 /* 25 images/s */
#define STREAM_PIX_FMT    AV_PIX_FMT_YUV420P /* default pix_fmt */
//#define STREAM_PIX_FMT    AV_PIX_FMT_YUVJ422P /* default pix_fmt */

#define SCALE_FLAGS SWS_BICUBIC
static uint8_t *src_data[4], *dst_data[4];
static uint8_t *src_data2[4], *dst_data2[4];
static int src_w = 800, src_h = 800, dst_w = 800, dst_h = 800;
static GImageFile *SrcImage[2];
static GImageFile *DstImage[2];
static int src_linesize[4], dst_linesize[4];
// a wrapper around a single output AVStream
typedef struct OutputStream {
    int samples_count;
    float t, tincr, tincr2;
} OutputStream;

static GMuxer *Muxer = NULL;
static GImageFile *Image[2];

static void log_packet(const AVFormatContext *fmt_ctx, const AVPacket *pkt)
{
    AVRational *time_base = &fmt_ctx->streams[pkt->stream_index]->time_base;
}

/**************************************************************/
/* Prepare a 16 bit dummy audio frame of 'frame_size' samples and
 * 'nb_channels' channels. */
static GFrame *get_audio_frame(OutputStream *ost)
{
    /* check if we want to generate more frames */
    if (!Muxer->HasMoreAudioFrames(STREAM_DURATION))
        return NULL;

    GFrame *frame1 = Muxer->GetAudioTmpFrame();
    int j, i, v;
    int16_t *q = (int16_t*)frame1->GetHandle()->data[0];

    for (j = 0; j <frame1->GetHandle()->nb_samples; j++) {
        v = (int)(sin(ost->t) * 10000);
        for (i = 0; i < Muxer->GetAudioCodecContext()->GetHandle()->ch_layout.nb_channels; i++)
            *q++ = v;
        ost->t     += ost->tincr;
        ost->tincr += ost->tincr2;
    }

    frame1->SetPTS(Muxer->GetAudioNextPts());

    Muxer->AddAudioNextPts(frame1->GetNBSamples());

    return frame1;
}

/*
 * encode one audio frame and send it to the muxer
 * return 1 when encoding is finished, 0 otherwise
 */
static int write_audio_frame(OutputStream *ost)
{
    GCodecContext *c;
    GFrame *frame;
    int ret;
    int dst_nb_samples;

    c = Muxer->GetAudioCodecContext();

    frame = get_audio_frame(ost);

    if (frame) {
        /* convert samples from native format to destination codec format, using the resampler */
        /* compute destination number of samples */
        dst_nb_samples = Muxer->GetSwrContext()->SwrGetDelay(c->GetHandle()->sample_rate) + frame->GetHandle()->nb_samples;
        av_assert0(dst_nb_samples == frame->GetHandle()->nb_samples);

        /* when we pass a frame to the encoder, it may keep a reference to it
         * internally;
         * make sure we do not overwrite it here
         */
        ret = Muxer->GetAudioFrame()->MakeWritable();
        if (ret < 0)
            return -1;

        /* convert to destination format */
        ret = Muxer->SwrConvertAudio(dst_nb_samples);
        if (ret < 0) {
            fprintf(stderr, "Error while converting\n");
            return -1;
        }
        frame = Muxer->GetAudioFrame();
        AVRational ra = {1, c->GetSampleRate()};
        frame->SetPTS(av_rescale_q(ost->samples_count, ra, c->GetTimeBase()));
        ost->samples_count += dst_nb_samples;
    }

    return Muxer->WriteAudioFrame(frame);
}
/*
 *
 *  yuv.y = static_cast<uint8_t>( 0.299f * r + 0.587f * g + 0.114f * b);
 *  yuv.u = static_cast<uint8_t>(-0.168736f * r - 0.331264f * g + 0.5f * b + 128.0f);
 *  yuv.v = static_cast<uint8_t>( 0.5f * r - 0.418688f * g - 0.081312f * b + 128.0f);
 */
/**************************************************************/
/* Prepare a dummy image. */
static void fill_yuv_image(GFrame *frame, int frame_index,
                           int width, int height)
{
    int x, y, i;

    i = frame_index;
   // printf("DstImage[0] %p\n", DstImage[0]);
   // std::cout << "PixelOffset2: " << DstImage[0]->PixelOffset2({0, 1}, 0) << std::endl;
#if 1
    /* Y */
    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++)
        {
           // frame->SetChannel(x, y, 0,  dst_data[0][y * dst_linesize[0] + x]);
            frame->SetChannel(x, y, 0,  DstImage[frame_index % 2]->GetChannel({x, y}, 0));
        }

    /* Cb and Cr */
    for (y = 0; y < height / 2; y++) {
        for (x = 0; x < width / 2; x++) {
           //frame->SetChannel(x, y, 1,  dst_data[1][y * dst_linesize[1] + x]);
            //frame->SetChannel(x, y, 2,  dst_data[2][y * dst_linesize[2] + x]);

            frame->SetChannel(x, y, 1,  DstImage[frame_index % 2]->GetChannel({x, y}, 1));
            frame->SetChannel(x, y, 2,  DstImage[frame_index % 2]->GetChannel({x, y}, 2));
        }
    }
#endif


#if 0
    /* Y */
    for (y = 0; y < height; y++)
        for (x = 0; x < width; x++)
        {
            auto r = Image->GetChannel({x, y}, 0);
            auto g = Image->GetChannel({x, y}, 1);
            auto b = Image->GetChannel({x, y}, 2);
            //r = 255; g = b = 0;
           // printf("r g b %f %f %f\n", r, g, b);
         //   auto Y = static_cast<uint8_t>( 0.299f * r + 0.587f * g + 0.114f * b);

            auto Y = static_cast<uint8_t>( 16.0f + 0.2568f * r + 0.5041f * g + 0.0979f * b);
            Y = 16 + ((int)(66 * r + 129 * g +  25 * b + 128) >> 8);
            //Y = 145;
            frame->SetChannel(x, y, 0, Y);
        }

    /* Cb and Cr */
    for (y = 0; y < height / 2; y++) {
        for (x = 0; x < width / 2; x++) {
            auto r = Image->GetChannel({x, y}, 0);
            auto g = Image->GetChannel({x, y}, 1);
            auto b = Image->GetChannel({x, y}, 2);
            //r = 255; g = b = 0;
           // auto U = static_cast<uint8_t>(-0.168736f * r - 0.331264f * g + 0.5f * b + 128.0f);
           // auto V = static_cast<uint8_t>( 0.5f * r - 0.418688f * g - 0.081312f * b + 128.0f);

            auto U = static_cast<uint8_t>(128.0f - 0.1482f * r - 0.2910f * g + 0.4392f * b);
            auto V = static_cast<uint8_t>(128.0f + 0.4392f * r - 0.3678f * g - 0.0714f * b);
            U = V = 0;
            frame->SetChannel(x, y, 1, U);
            frame->SetChannel(x, y, 2, V);
        }
    }
#endif
#if 0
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
#endif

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
-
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

static GFrame *get_video_frame()
{
    GCodecContext *VideoCodecContext = Muxer->GetVideoCodecContext();
    GFrame *VideoFrame = Muxer->GetVideoFrame();

    /* check if we want to generate more frames */
    if (!Muxer->HasMoreVideoFrames(STREAM_DURATION))
    {
        printf("return NULL;\n");
        return NULL;
    }

    /* when we pass a frame to the encoder, it may keep a reference to it
     * internally; make sure we do not overwrite it here */
    if (VideoFrame->MakeWritable() < 0)
    {
        printf("return nullptr;\n");
        return nullptr;
    }
  //  printf("VideoCodecContext->GetHandle()->pix_fmt  %d\n", VideoCodecContext->GetHandle()->pix_fmt );
    if (VideoCodecContext->GetHandle()->pix_fmt != STREAM_PIX_FMT) {
        /* as we only generate a YUV420P picture, we must convert it
         * to the codec pixel format if needed */
        if (!Muxer->GetSwsContext()) {
            printf("AllocSwsContext\n");
            Muxer->AllocSwsContext();
            Muxer->GetSwsContext()->SwsGetContext(VideoCodecContext->GetWidth(), VideoCodecContext->GetHeight(),
                                          STREAM_PIX_FMT,
                                          VideoCodecContext->GetWidth(), VideoCodecContext->GetHeight(),
                                          VideoCodecContext->GetPixelFormat(),
                                          SCALE_FLAGS, NULL, NULL, NULL);
            if (!Muxer->GetSwsContext()) {
                fprintf(stderr,
                        "Could not initialize the conversion context\n");
                return nullptr;
            }
        }
        fill_yuv_image(Muxer->GetAudioTmpFrame(), Muxer->GetVideoNextPts(), VideoCodecContext->GetHandle()->width, VideoCodecContext->GetHandle()->height);

        Muxer->GetSwsContext()->SwsScale((const uint8_t * const *) Muxer->GetAudioTmpFrame()->GetHandle()->data,
              Muxer->GetAudioTmpFrame()->GetHandle()->linesize, 0, VideoCodecContext->GetHandle()->height, VideoFrame->GetHandle()->data,
              VideoFrame->GetHandle()->linesize);
    } else {
        fill_yuv_image(VideoFrame, Muxer->GetVideoNextPts(), VideoCodecContext->GetWidth(), VideoCodecContext->GetHeight());
    }

    VideoFrame->SetPTS(Muxer->GetVideoNextPts());

    Muxer->AddVideoNextPts(1);
    return VideoFrame;
}

/*
 * encode one video frame and send it to the muxer
 * return 1 when encoding is finished, 0 otherwise
 */
static int write_video_frame(OutputStream *ost)
{
    auto frame = get_video_frame();
    return Muxer->WriteVideoFrame(frame);
}

/**************************************************************/
/* media file output */
 
int TestFFMpeg(int argc, char **argv)
{
    GHostMemoryResource *HMR = new GHostMemoryResource();
    GPolymorphicAllocator *Allocator = new GPolymorphicAllocator(HMR);
    Image[0] = GImageFile::Read(argv[2], Allocator);
    Image[1] = GImageFile::Read(argv[3], Allocator);

    enum AVPixelFormat src_pix_fmt = AV_PIX_FMT_RGB24,  dst_pix_fmt = AV_PIX_FMT_YUV420P;

    int ret = 0;
    /* allocate source and destination image buffers */
    if ((ret = av_image_alloc(src_data, src_linesize, src_w, src_h, src_pix_fmt, 16)) < 0)
    {
        fprintf(stderr, "Could not allocate source image\n");
    }

    if ((ret = av_image_alloc(dst_data, dst_linesize, dst_w, dst_h, dst_pix_fmt, 16)) < 0)
    {
        fprintf(stderr, "Could not allocate source image\n");
    }

    /* allocate source and destination image buffers */
    if ((ret = av_image_alloc(src_data2, src_linesize, src_w, src_h, src_pix_fmt, 16)) < 0)
    {
        fprintf(stderr, "Could not allocate source image\n");
    }

    if ((ret = av_image_alloc(dst_data2, dst_linesize, dst_w, dst_h, dst_pix_fmt, 16)) < 0)
    {
        fprintf(stderr, "Could not allocate source image\n");
    }

    for (int ch = 0; ch < 3; ch++)
    {
        printf("src_linesize %d, %d\n", src_linesize[ch], dst_linesize[ch]);
    }
    printf("src_data %p\n", src_data);
   // GImageFile *ImageFile = new GImageFile(GVector2u(800, 800),  GImageFile::PixelFormat::PF_R8G8B8_UINT, (GUInt8 **)&src_data, (GInt32 **)&src_linesize);
    SrcImage[0] = new GImageFile(GVector2u(800, 800),  GImageFile::PixelFormat::PF_R8G8B8_UINT, src_data[0]);
    DstImage[0] = new GImageFile(GVector2u(800, 800),  GImageFile::PixelFormat::PF_YUV420P, (GUInt8 **)&dst_data, (GInt32 *)dst_linesize);
    SrcImage[1] = new GImageFile(GVector2u(800, 800),  GImageFile::PixelFormat::PF_R8G8B8_UINT, src_data2[0]);
    DstImage[1] = new GImageFile(GVector2u(800, 800),  GImageFile::PixelFormat::PF_YUV420P, (GUInt8 **)&dst_data2, (GInt32 *)dst_linesize);

    printf("dst_linesize %p %p %p %p\n", &dst_linesize[0], &dst_linesize[1], &dst_linesize[2], &dst_linesize[3]);
    printf("dst_linesize %d %d %d %d\n", dst_linesize[0], dst_linesize[1], dst_linesize[2], dst_linesize[3]);
    printf("DEBUG 1\n");
    DstImage[0]->GetChannel({0, 0}, 0);
    DstImage[0]->GetChannel({0, 0}, 1);
    DstImage[0]->GetChannel({0, 0}, 2);
    printf("DEBUG 2\n");

    for (int y = 0; y < src_h; y++)
    {
        //printf("%d\n", y);
        for (int x = 0; x < src_w; x++)
        {
            for (int ch = 0; ch < 3; ch++)
            {
                auto Value = Image[0]->GetChannel({x, y}, ch);
                 //src_data[0][y * src_linesize[0] + 3 * x + ch] = Value;
                SrcImage[0]->SetChannel({x, y}, ch, Value);

                Value = Image[1]->GetChannel({x, y}, ch);
                //src_data[0][y * src_linesize[0] + 3 * x + ch] = Value;
                SrcImage[1]->SetChannel({x, y}, ch, Value);
            }
           // src_data[0][y * src_linesize[0] + 3 * x + 0] = 0;
           // src_data[0][y * src_linesize[0] + 3 * x + 1] = 255;
           // src_data[0][y * src_linesize[0] + 3 * x + 2] = 0;
        }
    }

    printf("debug 3\n");
    GSwsContext *Context = new GSwsContext();
    Context->SwsGetContext(800, 800, src_pix_fmt,      // 输入
                       800, 800, dst_pix_fmt,    // 输出
                       SWS_BILINEAR,                    // 缩放算法
                       nullptr, nullptr, nullptr);
//    sws_scale(sws_ctx, (const uint8_t * const*)src_data,  src_linesize, 0, src_h, dst_data, dst_linesize);
    printf("debug 2\n");
    Context->SwsScale((const uint8_t * const*)src_data, src_linesize, 0, src_h, dst_data, dst_linesize);
    Context->SwsScale((const uint8_t * const*)src_data2, src_linesize, 0, src_h, dst_data2, dst_linesize);
    printf("debug 3\n");
    OutputStream video_st = { 0 }, audio_st = { 0 };
    const AVOutputFormat *fmt;
    const char *filename;
    Muxer = new GMuxer();
    const AVCodec *audio_codec, *video_codec;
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
    Muxer->AllocOutputContext2(NULL, NULL, filename);
    if (!Muxer->GetFormatContext()) {
        printf("Could not deduce output format from file extension: using MPEG.\n");
        Muxer->AllocOutputContext2(NULL, "mpeg", filename);
    }
    if (!Muxer->GetFormatContext())
        return 1;

    /* Add the audio and video streams using the default format codecs
     * and initialize the codecs. */
    if (Muxer->HasVideoCodec()) {
        Muxer->InitVideo(400000, 800, 800, STREAM_FRAME_RATE, STREAM_PIX_FMT, 12,  2, 2);
        have_video = 1;
        encode_video = 1;
    }
    if (Muxer->HasAudioCodec()) {
        AVChannelLayout CL = AV_CHANNEL_LAYOUT_STEREO;
        Muxer->InitAudio(64000, 44100, &CL, STREAM_FRAME_RATE);
        have_audio = 1;
        encode_audio = 1;
    }

    audio_st.t     = 0;
    audio_st.tincr = 2 * M_PI * 110.0 / Muxer->GetAudioCodecContext()->GetSampleRate();
    /* increment frequency by 110 Hz per second */
    audio_st.tincr2 = 2 * M_PI * 110.0 / Muxer->GetAudioCodecContext()->GetSampleRate() / Muxer->GetAudioCodecContext()->GetSampleRate();
 
    Muxer->GetFormatContext()->DumpFormat(0, filename, 1);
 
    /* open the output file, if needed */
    ret = Muxer->AvioOpen(filename, AVIO_FLAG_WRITE);
    if (ret < 0) {
        fprintf(stderr, "Could not open '%s': %d\n", filename,  ret);
        return 1;
    }

    /* Write the stream header, if any. */
    ret = Muxer->WriteHeader(&opt);
    if (ret < 0) {
       // fprintf(stderr, "Error occurred when opening output file: %s\n",
       //         av_err2str(ret));
        return 1;
    }
 
    while (encode_video || encode_audio) {
        /* select the stream to encode */
        if (encode_video &&
            (!encode_audio || Muxer->IsVideoNext())) {
            encode_video = !write_video_frame(&video_st);
        } else {
            encode_audio = !write_audio_frame(&audio_st);
        }
    }
    Muxer->WriteTrailer();

    /* Close each codec. */
    Muxer->Free();

    Muxer->AvioClosep();

    return 0;
}
