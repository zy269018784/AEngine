#include <GMultiMedia/GCodec.h>
#include <GMultiMedia/GCodecContext.h>
#include <GMultiMedia/GFrame.h>
#include <GMultiMedia/GPacket.h>
#include <GMultiMedia/GEncoder.h>
#include <iostream>
using namespace GMultiMedia;
int TestFFMpeg()
{
    std::cout << "TestFFMpeg" << std::endl;
    GCodec *codec = new GCodec();
    codec->FindEncoderByName("mpeg");
    GCodecContext *c = new GCodecContext();
    c->Alloc(codec->GetHandle());
    return 0;
}