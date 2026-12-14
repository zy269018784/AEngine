#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Types/GVector3.h>
#include <GMath/Types/GPoint2.h>
#include <GMath/Types/GNormal3.h>
#include <GMath/BxDF/GBSDFSample.h>
#include <GMath/BxDF/GBxDF.h>
#include <GMath/Utils/GFrame.h>
namespace GMath {
    class GEXPORT GBSDF {
    public:
        GBSDF() = default;
        G_HOST_DEVICE GBSDF(GNormal3f ns, GVector3f dpdus, GBxDF *bxdf)
            :  bxdf(bxdf), shadingFrame(GFrame::FromZ(ns))
        {

        }

        // 转本地坐标
        G_HOST_DEVICE GVector3f ToLocal(GVector3f v) const { return shadingFrame.ToLocal(v); }
        // 转世界坐标
        G_HOST_DEVICE GVector3f FromLocal(GVector3f v) const { return shadingFrame.FromLocal(v); }

        G_HOST_DEVICE GBSDFSample Sample_f(GVector3f woRender, GFloat u, GPoint2f u2) const {
            
            //printf("woRender %f %f %f\n", woRender.x, woRender.y, woRender.z);
            GVector3f wo = ToLocal(woRender);
            //printf("wo %f %f %f\n", wo.x, wo.y, wo.z);

            if (wo.z == 0)
                return {};

            GBSDFSample bs = bxdf->Sample_f(wo, u, u2);
            //printf("bs.wi %f %f %f, %f\n", bs.wi.x, bs.wi.y, bs.wi.z, u);
            
            bs.wi = FromLocal(bs.wi);
            //printf("BBBB bs.wi %f %f %f\n", bs.wi.x, bs.wi.y, bs.wi.z);
            return bs;
        }

        G_HOST_DEVICE GBSDFSample f(GVector3f woRender, GVector3f wiRender)
        {
            GVector3f wi = ToLocal(wiRender), wo = ToLocal(woRender);
            if (wo.z == 0)
                return {};

            return bxdf->f(wo, wi);
        }

        G_HOST_DEVICE GFloat PDF(GVector3f woRender, GVector3f wiRender) const
        {
            GVector3f wo = ToLocal(woRender), wi = ToLocal(wiRender);
            if (wo.z == 0)
                return 0;
            return bxdf->PDF(wo, wi);
        }

    public:
        GBxDF* bxdf;
        GFrame shadingFrame;
    };
}