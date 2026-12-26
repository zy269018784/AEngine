#include <GMultiMedia/GCodecContext.h>
#include <GMultiMedia/GFormatContext.h>
#include <GMultiMedia/GCodec.h>
#include <GMultiMedia/GFrame.h>
#include <GMultiMedia/GPacket.h>
#include <GMultiMedia/GEncoder.h>
#include <GMultiMedia/GDecoder.h>
#include <GMultiMedia/GDemuxer.h>
#include <GMultiMedia/GMuxer.h>
#include <GMultiMedia/GStream.h>
#include <GMultiMedia/GSwsContext.h>
#include <GMultiMedia/GSwrContext.h>
#include <GMultiMedia/GDemuxer.h>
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
int DemuxMux(int argc, char **argv)
{
    GDeMuxer *demuxer  = new GDeMuxer();

    AVFormatContext *fmt_ctx = NULL;

    const char *src_filename = argv[1];
    printf("src_filename is %s\n", src_filename);

    //printf("avformat_open_input\n");
    ///* open input file, and allocate format context */
    //if (avformat_open_input(&fmt_ctx, src_filename, NULL, NULL) < 0) {
    //    fprintf(stderr, "Could not open source file %s\n", src_filename);
    //    exit(1);
    //}

    printf("demuxer->OpenInput\n");
    /* open input file, and allocate format context */
    if (demuxer->OpenInput(src_filename, NULL, NULL) < 0) {
        fprintf(stderr, "Could not open source file %s\n", src_filename);
        exit(1);
    }
    printf("FormatFindStreamInfo\n");
    demuxer->FormatFindStreamInfo(NULL);

    int stream_index = 0;

    printf("FindBestStream\n");
    stream_index = demuxer->FindVideoStream();
    printf("video stream index is %d\n", stream_index);

    stream_index = demuxer->FindAudioStream();
    printf("audio stream index is %d\n", stream_index);

    delete demuxer;
    printf("DemuxMux\n");
    return 0;
}