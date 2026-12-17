#pragma once
#include <GCore/GExport.h>
#include <GMath/Types/GPoint3fi.h>
#include <GMath/Types/GPoint2.h>
#include <GMath/Types/GNormal3.h>
#include <GMath/Types/BasicTypes.h>
#include <GMath/Types/GTypeDeclaration.h>
namespace GMath
{
    class GEXPORT GSurfaceInteraction {
    public:
        GSurfaceInteraction() = default;
        GSurfaceInteraction(GPoint3fi pi) {
            this->pi = pi;
        }

       GSurfaceInteraction(GPoint3fi pi, GPoint2f uv, GVector3f wo,
                GNormal3f g_n,
                GVector3f g_dpdu, GVector3f g_dpdv,
                GNormal3f g_dndu, GNormal3f g_dndv,
                GNormal3f s_n,
                GVector3f s_dpdu, GVector3f s_dpdv,
                GNormal3f s_dndu, GNormal3f s_dndv,
                bool flipNormal) {

            this->pi = pi;
            this->uv = uv;
            this->wo = wo;

            if (flipNormal) {
                g_n *= -1;
                s_n *= -1;
            }

            geometry.n = g_n;
            geometry.dpdu = g_dpdu;
            geometry.dpdv = g_dpdv;
            geometry.dndu = g_dndu;
            geometry.dndv = g_dndv;

            shading.n = s_n;
            shading.dpdu = s_dpdu;
            shading.dpdv = s_dpdv;
            shading.dndu = s_dndu;
            shading.dndv = s_dndv;
        }

        GPoint3f p() const { return GPoint3f(pi); }

       // BSDF GetBSDF();
    public:
        GPoint3fi pi;        // 交点
        GPoint2f uv;         // 交点的uv坐标
        GVector3f wo;        // 出射方向
        // 几何参数
        struct {
            GNormal3f n;
            GVector3f dpdu, dpdv;
            GNormal3f dndu, dndv;
        } geometry;
        // 着色参数
        struct {
            GNormal3f n;
            GVector3f dpdu, dpdv;
            GNormal3f dndu, dndv;
        } shading;
    };
}