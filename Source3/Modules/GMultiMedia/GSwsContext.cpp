#include <GMultiMedia/GSwsContext.h>

namespace GMultiMedia
{
    GSwsContext::GSwsContext(GObject* Parent) : GObject(Parent)
    {

    }

    GSwsContext::~GSwsContext()
    {

    }

    int GSwsContext::Init()
    {
        return 0;
    }

    int GSwsContext::SwsScale(const uint8_t *const srcSlice[],
             const int srcStride[], int srcSliceY, int srcSliceH,
             uint8_t *const dst[], const int dstStride[])
    {
        return sws_scale(Handle, srcSlice, srcStride, srcSliceY, srcSliceH, dst, dstStride);
    }

    void GSwsContext::SwsGetContext(int srcW, int srcH, enum AVPixelFormat srcFormat,
                           int dstW, int dstH, enum AVPixelFormat dstFormat,
                           int flags, SwsFilter *srcFilter,
                           SwsFilter *dstFilter, const double *param)
    {
        Handle = sws_getContext(srcW, srcH, srcFormat, dstW, dstH, dstFormat, flags, srcFilter, dstFilter, param);
    }


    int GSwsContext::SetColorspaceDetails(const int inv_table[4],
                                     int srcRange, const int table[4], int dstRange,
                                     int brightness, int contrast, int saturation)
    {
        return sws_setColorspaceDetails(Handle, inv_table, srcRange, table, dstRange, brightness, contrast, saturation);
    }

    void GSwsContext::Free()
    {
        sws_freeContext(Handle);
    }
}