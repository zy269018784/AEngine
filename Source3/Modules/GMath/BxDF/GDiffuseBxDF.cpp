#include <GMath/BxDF/GDiffuseBxDF.h>
#include <GMath/Sampling/GSampling.h>
#include <GMath/GTrigonometry.h>
#include <GMath/Types/GVectorMath.h>

namespace GMath {
    
    G_HOST_DEVICE GBSDFSample GDiffuseBxDF::Sample_f(GVector3f wo, GFloat uc, GPoint2f u) const
    {
        // cos半球采样
        GVector3f wi = SampleCosineHemisphere(u);
       // printf("GDiffuseBxDF wi %f %f %f\n", wi.x, wi.y, wi.z);

        if (wo.z < 0)
            wi.z *= -1;
        GFloat pdf = CosineHemispherePDF(AbsCosTheta(wi));

        return GBSDFSample(1.f * InvPi,  wi, pdf);
    }

    G_HOST_DEVICE GBSDFSample GDiffuseBxDF::f(GVector3f wo, GVector3f wi)
    {
        if (!SameHemisphere(wo, wi))
            return GBSDFSample();
        return GBSDFSample(1.0 * InvPi, wo, 0);
    }
}
