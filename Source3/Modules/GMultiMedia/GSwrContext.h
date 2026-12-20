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
    class GEXPORT GSwrContext : public GObject
    {
    public:
        GSwrContext(GObject* Parent = nullptr);
        ~GSwrContext();
        struct SwrContext *GetHandle() const { return Handle; }
        int Init();
        void Alloc();
        void Free();
        int SwrConvert(GUInt8* const *out, int out_count, const GUInt8 * const *in , int in_count);
        GInt64 SwrGetDelay(GInt64 base);
    private:
        struct SwrContext* Handle;
    };
}

