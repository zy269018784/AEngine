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
int TestFFMpeg2(int argc, char **argv)
{
    enum AVPixelFormat src_pix_fmt = AV_PIX_FMT_YUV420P, dst_pix_fmt = AV_PIX_FMT_RGB24;
    //int cs = SWS_CS_ITU601;
    //const int* inv_table = sws_getCoefficients(cs);
    //const int* table     = sws_getCoefficients(cs);
    int dstRange = 0;
    int src_w = 320, src_h = 240, dst_w, dst_h;
    uint8_t *src_data[4], *dst_data[4];
    int src_linesize[4], dst_linesize[4];
    GSwsContext *Context = new GSwsContext();
    Context->SwsGetContext(800, 800, src_pix_fmt,      // 输入
                           800, 800, dst_pix_fmt,    // 输出
                           SWS_BILINEAR,                    // 缩放算法
                           nullptr, nullptr, nullptr);

   // Context->SetColorspaceDetails(inv_table, 1, table, dstRange, 0, 1 << 16, 1 << 16);
    int ret = 0;
    /* allocate source and destination image buffers */
    if ((ret = av_image_alloc(src_data, src_linesize, src_w, src_h, src_pix_fmt, 16)) < 0)
    {
        fprintf(stderr, "Could not allocate source image\n");
    }

    Context->SwsScale((const uint8_t * const*)src_data, src_linesize, 0, src_h, dst_data, dst_linesize);

    delete Context;
    return 0;
}