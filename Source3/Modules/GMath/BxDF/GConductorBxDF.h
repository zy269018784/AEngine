#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GVector3.h>
#include <GMath/Types/GPoint2.h>
#include <GMath/BxDF/GBSDFSample.h>
#include <GMath/BxDF/GBxDF.h>

namespace GMath {

    class GEXPORT GConductorBxDF : public GBxDF {
    public:
        GConductorBxDF() = default;
        G_HOST_DEVICE GBSDFSample Sample_f(GVector3f wo, GFloat uc, GPoint2f u) const override final;
        G_HOST_DEVICE GBSDFSample f(GVector3f wo, GVector3f wi) override final ;
        G_HOST_DEVICE GFloat PDF(GVector3f wo, GVector3f wi)  const  override final  { return 0; };
    };
}