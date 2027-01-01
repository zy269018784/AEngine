#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GVector3.h>
#include <GMath/Types/GPoint2.h>
#include <GMath/BxDF/GBSDFSample.h>
#include <GMath/BxDF/GBxDF.h>
namespace GMath {

    class GEXPORT GDiffuseBxDF : public GBxDF {
    public:
        GDiffuseBxDF() = default;
        G_HOST_DEVICE virtual GBSDFSample Sample_f(GVector3f wo, GFloat uc, GPoint2f u) const override final;
        G_HOST_DEVICE virtual GBSDFSample f(GVector3f wo, GVector3f wi) override final ;
        G_HOST_DEVICE virtual GFloat PDF(GVector3f wo, GVector3f wi)  const  override final  { return 0; };
    };
}