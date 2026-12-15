#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/BxDF/GBSDFSample.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GPoint2.h>
namespace  GMath
{
    class GEXPORT GBxDF
    {
    public:
        GBxDF() = default;
        G_HOST_DEVICE virtual GBSDFSample Sample_f(GVector3f wo, GFloat uc, GPoint2f u) const = 0;
        G_HOST_DEVICE virtual GBSDFSample f(GVector3f wo, GVector3f wi) = 0;
        G_HOST_DEVICE virtual GFloat PDF(GVector3f wo, GVector3f wi)  const = 0;
    };
}