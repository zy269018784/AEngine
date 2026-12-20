#include <GMultiMedia/GSwrContext.h>

namespace GMultiMedia
{
    GSwrContext::GSwrContext(GObject* Parent) : GObject(Parent)
    {

    }

    GSwrContext::~GSwrContext()
    {

    }

    int GSwrContext::Init()
    {
        return swr_init(Handle);
    }

    void GSwrContext::Alloc()
    {
        Handle = swr_alloc();
    }

    void GSwrContext::Free()
    {
        swr_free(&Handle);
    }

    int GSwrContext::SwrConvert(GUInt8* const *out, int out_count, const GUInt8 * const *in , int in_count)
    {
        return swr_convert(Handle, out, out_count, in, in_count);
    }

    GInt64 GSwrContext::SwrGetDelay(GInt64 base)
    {
        return swr_get_delay(Handle, base);
    }

}