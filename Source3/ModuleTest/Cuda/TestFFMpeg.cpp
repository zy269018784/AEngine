#include <GMultiMedia/GCodec.h>
#include <GMultiMedia/GCodecContext.h>
#include <GMultiMedia/GFrame.h>
#include <GMultiMedia/GPacket.h>
#include <GMultiMedia/GEncoder.h>
#include <iostream>
using namespace GMultiMedia;
// https://ffmpeg.org/doxygen/8.1/encode_video_8c-example.html
int TestFFMpeg()
{
    std::cout << "TestFFMpeg" << std::endl;

    GCodec *codec = new GCodec();
    codec->FindEncoderByName("mpeg");

    GCodecContext *c = new GCodecContext();
    c->Alloc(codec->GetHandle());
    c->SetBitRate(400000);
    c->SetWidth(352);
    c->SetHeight(288);
    c->SetTimeBase(25);
    c->SetFrameRate(25);
    c->SetGopSize(10);
    c->SetMaxBFrames(1);
    c->SetPixelFormat( AV_PIX_FMT_YUV420P);
    c->CodecOpen2(codec->GetHandle(), nullptr);

    GFrame *frame = new GFrame();
    frame->Alloc();
    frame->SetPixelFormat( AV_PIX_FMT_YUV420P);
    frame->SetWidth(352);
    frame->SetHeight(288);
    return 0;
}