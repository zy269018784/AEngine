#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GVector3.h>
#include <GMath/Types/GPoint2.h>
#include <GMath/BxDF/GBSDFSample.h>
namespace GMath {

    class GEXPORT DiffuseBxDF {
    public:
        DiffuseBxDF() = default;
        G_HOST_DEVICE GBSDFSample Sample_f(GVector3f wo, GFloat uc, GPoint2f u) const;
        G_HOST_DEVICE GBSDFSample f(GVector3f wo, GVector3f wi);
        G_HOST_DEVICE GFloat PDF(GVector3f wo, GVector3f wi)  const { return 0; };
    };
}