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
}
using namespace GMultiMedia;
int TestFFMpeg2(int argc, char **argv)
{
    GSwsContext *Context = new GSwsContext();
    Context->SwsGetContext(800, 800, AV_PIX_FMT_RGB24,      // 输入
                           800, 800, AV_PIX_FMT_YUV420P,    // 输出
                           SWS_BILINEAR,                    // 缩放算法
                           nullptr, nullptr, nullptr);

    int cs = SWS_CS_ITU601;
    const int* inv_table = sws_getCoefficients(cs);
    const int* table     = sws_getCoefficients(cs);
    int dstRange = 0;

    Context->SetColorspaceDetails(inv_table, 1, table, dstRange, 0, 1 << 16, 1 << 16);

    delete Context;
    return 0;
}