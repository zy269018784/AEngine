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
    private:
        struct SwrContext* Handle;
    };
}

