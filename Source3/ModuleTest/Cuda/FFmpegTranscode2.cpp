#include <GMultiMedia/GRemuxer.h>
#include <GMultiMedia/GMuxer.h>
#include <GMultiMedia/GDemuxer.h>
#include <GMultiMedia/GEncoder.h>
#include <GMultiMedia/GDecoder.h>
#include <GMultiMedia/GCodecContext.h>
#include <GMultiMedia/GFormatContext.h>
using namespace GMultiMedia;

int FFmpegTranscode2(int argc, char **argv)
{
    GDeMuxer  *demuxr = new GDeMuxer();
    demuxr->OpenInput("1.mp4", nullptr, nullptr);
    demuxr->AddAudioDecoder();
    demuxr->AddVideoDecoder();

    for (int i = 0; i < demuxr->GetNBStreams(); i++)
    {

    }


    return 0;
}