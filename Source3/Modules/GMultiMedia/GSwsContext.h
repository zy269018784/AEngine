#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GCore/GString.h>
#include <GMath/Types/GTypeDeclaration.h>
extern "C" {
    #include <libswscale/swscale.h>
    #include <libswresample/swresample.h>
}
using namespace GCore;
using namespace GMath;
namespace GMultiMedia
{
    class GEXPORT GSwsContext : public GObject
    {
    public:
        GSwsContext(GObject* Parent = nullptr);
        ~GSwsContext();
        struct SwsContext *GetHandle() const { return Handle; }
        int Init();
        int SwsScale(const uint8_t *const srcSlice[],
              const int srcStride[], int srcSliceY, int srcSliceH,
              uint8_t *const dst[], const int dstStride[]);
        void SwsGetContext(int srcW, int srcH, enum AVPixelFormat srcFormat,
                           int dstW, int dstH, enum AVPixelFormat dstFormat,
                           int flags, SwsFilter *srcFilter,
                           SwsFilter *dstFilter, const double *param);
        int SetColorspaceDetails(const int inv_table[4],
                                 int srcRange, const int table[4], int dstRange,
                                 int brightness, int contrast, int saturation);
        void Free();
    private:
        struct SwsContext *Handle;
    };
}

