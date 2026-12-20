#pragma once
#include <GCore/GExport.h>
#include <GCore/GObject.h>
#include <GCore/GString.h>
extern "C" {
    #include <libswscale/swscale.h>
    #include <libswresample/swresample.h>
}
using namespace GCore;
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
        int SwrConvert(uint8_t * const *out, int out_count, const uint8_t * const *in , int in_count);
    private:
        struct SwrContext* Handle;
    };
}

