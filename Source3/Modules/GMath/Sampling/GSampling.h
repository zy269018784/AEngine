#pragma once
#include <GCore/GHostDevice.h>
#include <GCore/GOptional.h>
#include <GCore/Allocator/GPolymorphicAllocator.h>
#include <GMath/Types/BasicTypes.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GMath/Container/GArray.h>
#include <GMath/Container/GArray2D.h>
#include <GMath/Container/GSpan.h>
#include <GMath/Types/GVector2.h>
#include <GMath/Types/GVector3.h>
#include <GMath/Container/GVector.h>


using namespace std;
using namespace GCore;

namespace GMath
{
    G_HOST_DEVICE inline GVector3f SampleUniformHemisphere(GPoint2f u) {
        GFloat z = u[0];
        GFloat r = SafeSqrt(1 - Sqr(z));
        GFloat phi = 2 * Pi * u[1];
        return { r * std::cos(phi), r * std::sin(phi), z };
    }

    G_HOST_DEVICE inline GFloat UniformHemispherePDF() {
        return Inv2Pi;
    }

    G_HOST_DEVICE inline GVector3f SampleUniformSphere(GPoint2f u) {
        GFloat z = 1 - 2 * u[0];
        GFloat r = SafeSqrt(1 - Sqr(z));
        GFloat phi = 2 * Pi * u[1];
        return { r * std::cos(phi), r * std::sin(phi), z };
    }

    G_HOST_DEVICE inline GFloat UniformSpherePDF() {
        return Inv4Pi;
    }

    G_HOST_DEVICE inline GPoint2f SampleUniformDiskConcentric(GPoint2f u) {
        // Map _u_ to $[-1,1]^2$ and handle degeneracy at the origin
        GPoint2f uOffset = 2 * u - GVector2f(1, 1);
        if (uOffset.x == 0 && uOffset.y == 0)
            return { 0, 0 };

        // Apply concentric mapping to point
        GFloat theta, r;
        if (std::abs(uOffset.x) > std::abs(uOffset.y)) {
            r = uOffset.x;
            theta = PiOver4 * (uOffset.y / uOffset.x);
        }
        else {
            r = uOffset.y;
            theta = PiOver2 - PiOver4 * (uOffset.x / uOffset.y);
        }
        return r * GPoint2f(std::cos(theta), std::sin(theta));
    }

    G_HOST_DEVICE inline GVector3f SampleCosineHemisphere(GPoint2f u) {
        GPoint2f d = SampleUniformDiskConcentric(u);
        GFloat z = SafeSqrt(1 - Sqr(d.x) - Sqr(d.y));
        return GVector3f(d.x, d.y, z);
    }

    G_HOST_DEVICE inline GFloat CosineHemispherePDF(GFloat cosTheta) {
        return cosTheta * InvPi;
    }

    // 采样三角形的重心坐标
    G_HOST_DEVICE inline GArray<GFloat, 3> SampleUniformTriangle(GPoint2f u) {
        GFloat b0, b1;
        if (u[0] < u[1]) {
            b0 = u[0] / 2;
            b1 = u[1] - b0;
        }
        else {
            b1 = u[1] / 2;
            b0 = u[0] - b1;
        }
        return { b0, b1, 1 - b0 - b1 };
    }

    G_HOST_DEVICE inline GPoint2f SampleUniformDiskPolar(GPoint2f u) {
        GFloat r = sqrtf(u[0]);
        GFloat theta = 2 * Pi * u[1];
        return { r * cos(theta), r * sin(theta) };
    }

   G_HOST_DEVICE inline GPoint2f InvertUniformDiskPolarSample(GPoint2f p) {
        GFloat phi = std::atan2(p.y, p.x);
        if (phi < 0)
            phi += 2 * Pi;
        return GPoint2f(Sqr(p.x) + Sqr(p.y), phi / (2 * Pi));
    }

   class GPiecewiseConstant1D {
   public:
       G_HOST_DEVICE GPiecewiseConstant1D() = default;
       G_HOST_DEVICE GPiecewiseConstant1D(GCore::GAllocator alloc) : func(alloc), cdf(alloc) {}
       G_HOST_DEVICE GPiecewiseConstant1D(GSpan<const GFloat> f, GCore::GAllocator alloc = {})
           : GPiecewiseConstant1D(f, 0., 1., alloc) {}

       G_HOST_DEVICE GPiecewiseConstant1D(GSpan<const GFloat> f, GFloat min, GFloat max,
           GCore::GAllocator alloc = {})
           : func(f.begin(), f.end(), alloc), cdf(f.size() + 1, alloc), min(min), max(max) {
           //CHECK_GT(max, min);
           // Take absolute value of _func_
           for (GFloat& f : func)
               f = std::abs(f);

           // Compute integral of step function at $x_i$
           cdf[0] = 0;
           //cout << "min " << min << " max " << max << endl;
           //cout << "cdf[0] "   << cdf[0] << endl;
           //cout << "f.size() " << f.size() << endl;
           size_t n = f.size();
           for (size_t i = 1; i < n + 1; ++i) {
               //CHECK_GE(func[i - 1], 0);
               cdf[i] = cdf[i - 1] + func[i - 1] * (max - min) / n;
               //cout << "cdf[" << i << "]  " << cdf[i] << endl;
           }


           // Transform step function integral into CDF
           funcInt = cdf[n];
           if (funcInt == 0)
               for (size_t i = 1; i < n + 1; ++i)
                   cdf[i] = GFloat(i) / GFloat(n);
           else
               for (size_t i = 1; i < n + 1; ++i)
                   cdf[i] /= funcInt;
           //for (size_t i = 0; i < n + 1; ++i) {
           //    cout << "cdf[" << i << "]  " << cdf[i] << endl;
           //}
           //cout << "funcInt " << funcInt << endl;
       }

       G_HOST_DEVICE GFloat Integral() const { return funcInt; }

       G_HOST_DEVICE size_t size() const { return func.size(); }

       G_HOST_DEVICE GFloat Sample(GFloat u, GFloat* pdf = nullptr, int* offset = nullptr) const {
           // Find surrounding CDF segments and _offset_
           int o = FindInterval((int)cdf.size(), [&](int index) { return cdf[index] <= u; });
           if (offset)
               *offset = o;

           //printf("o = %d\n", o);
           //printf("u = %f\n", u);
           //printf("cdf[o] = %f, cdf[o + 1] = %f\n", cdf[o], cdf[o + 1]);

           // Compute offset along CDF segment
           GFloat du = u - cdf[o];
           //printf("du = %f\n", du);

           if (cdf[o + 1] - cdf[o] > 0)
               du /= cdf[o + 1] - cdf[o];
           //DCHECK(!IsNaN(du));
           //printf("du = %f\n", du);
           // Compute PDF for sampled offset
           if (pdf)
               *pdf = (funcInt > 0) ? func[o] / funcInt : 0;

           //printf("o + du  = %f\n", o + du);
           //printf("size() = %llu\n", size());
           //printf("(o + du) / size()  = %f\n", (o + du) / size());
           // Return $x$ corresponding to sample
           return Lerp((o + du) / size(), min, max);
       }


        G_HOST_DEVICE GCore::GOptional<GFloat> Invert(GFloat x) const {
           // Compute offset to CDF values that bracket $x$
           if (x < min || x > max)
               return {};
           GFloat c = (x - min) / (max - min) * func.size();
           int offset = Clamp(int(c), 0, func.size() - 1);
           //DCHECK(offset >= 0 && offset + 1 < cdf.size());

           // Linearly interpolate between adjacent CDF values to find sample value
           GFloat delta = c - offset;
           return Lerp(delta, cdf[offset], cdf[offset + 1]);
       }

       G_HOST_DEVICE size_t BytesUsed() const {
           return (func.capacity() + cdf.capacity()) * sizeof(GFloat);
       }


       GVector<GFloat> func, cdf;
       GFloat min, max;
       GFloat funcInt = 0;
   };

   // GPiecewiseConstant2D Definition
   class GPiecewiseConstant2D {
   public:
       // GPiecewiseConstant2D Public Methods
       G_HOST_DEVICE GPiecewiseConstant2D() = default;
       G_HOST_DEVICE GPiecewiseConstant2D(GCore::GAllocator alloc) : pConditionalV(alloc), pMarginal(alloc) {}
       G_HOST_DEVICE GPiecewiseConstant2D(GSpan<const GFloat> data, int nx, int ny,
           GCore::GAllocator alloc = {})
           : GPiecewiseConstant2D(data, nx, ny, GBounds2f(GPoint2f(0, 0), GPoint2f(1, 1)),
               alloc) {}
       G_HOST_DEVICE explicit GPiecewiseConstant2D(const GMath::GArray2D<GFloat>& data, GCore::GAllocator alloc = {})
           : GPiecewiseConstant2D(GSpan<const GFloat>(data), data.XSize(), data.YSize(),
               alloc) {}
       G_HOST_DEVICE GPiecewiseConstant2D(const GMath::GArray2D<GFloat>& data, GBounds2f domain, GCore::GAllocator alloc = {})
           : GPiecewiseConstant2D(GSpan<const GFloat>(data), data.XSize(), data.YSize(),
               domain, alloc) {}

       G_HOST_DEVICE size_t BytesUsed() const {
           return pConditionalV.size() *
               (pConditionalV[0].BytesUsed() + sizeof(pConditionalV[0])) +
               pMarginal.BytesUsed();
       }

       G_HOST_DEVICE
           GBounds2f Domain() const { return domain; }

       G_HOST_DEVICE
           GPoint2i Resolution() const {
           return { int(pConditionalV[0].size()), int(pMarginal.size()) };
       }

       //std::string ToString() const {
       //    return StringPrintf("[ GPiecewiseConstant2D domain: %s pConditionalV: %s "
       //        "pMarginal: %s ]",
       //        domain, pConditionalV, pMarginal);
       //}
       static void TestCompareDistributions(const GPiecewiseConstant2D& da,
           const GPiecewiseConstant2D& db, GFloat eps = 1e-5);

       GPiecewiseConstant2D(GSpan<const GFloat> func, int nu, int nv, GBounds2f domain,
           GCore::GAllocator alloc = {})
           : domain(domain), pConditionalV(alloc), pMarginal(alloc) {
           //CHECK_EQ(func.size(), (size_t)nu * (size_t)nv);
           pConditionalV.reserve(nv);
           for (int v = 0; v < nv; ++v)
               // Compute conditional sampling distribution for $\tilde{v}$
               pConditionalV.emplace_back(func.subspan(v * nu, nu), domain.pMin[0],
                   domain.pMax[0], alloc);

           // Compute marginal sampling distribution $p[\tilde{v}]$
           GVector<GFloat> marginalFunc;
           marginalFunc.reserve(nv);
           for (int v = 0; v < nv; ++v)
               marginalFunc.push_back(pConditionalV[v].Integral());
           pMarginal =
               GPiecewiseConstant1D(marginalFunc, domain.pMin[1], domain.pMax[1], alloc);

           //cout << "pMarginal " << endl;
           //for (int i = 0; i < pMarginal.size(); i++) {
           //    cout << "i " << i << " " << pMarginal.func[i] << endl;
           //}
       }

       GFloat Integral() const { return pMarginal.Integral(); }

       G_HOST_DEVICE inline GPoint2f Sample(GPoint2f u, GFloat* pdf = nullptr, GPoint2i* offset = nullptr) const {

           GFloat pdfs[2];
           GPoint2i uv;
           GFloat d1 = pMarginal.Sample(u[1], &pdfs[1], &uv[1]);
           GFloat d0 = pConditionalV[uv[1]].Sample(u[0], &pdfs[0], &uv[0]);
           //printf("u[1] %f, d1 %f\n", u[1], d1);
           //printf("u[0] %f, d1 %f\n", u[0], d0);
           if (pdf)
               *pdf = pdfs[0] * pdfs[1];
           if (offset)
               *offset = uv;
           return GPoint2f(d0, d1);
       }

       G_HOST_DEVICE
           GFloat PDF(GPoint2f pr) const {
           GPoint2f p = GPoint2f(domain.Offset(pr));
           int iu =
               Clamp(int(p[0] * pConditionalV[0].size()), 0, pConditionalV[0].size() - 1);
           int iv = Clamp(int(p[1] * pMarginal.size()), 0, pMarginal.size() - 1);
           return pConditionalV[iv].func[iu] / pMarginal.Integral();
       }

       G_HOST_DEVICE
           GOptional<GPoint2f> Invert(GPoint2f p) const {
           GOptional<GFloat> mInv = pMarginal.Invert(p[1]);
           if (!mInv)
               return {};
           GFloat p1o = (p[1] - domain.pMin[1]) / (domain.pMax[1] - domain.pMin[1]);
           if (p1o < 0 || p1o > 1)
               return {};
           int offset = Clamp(p1o * pConditionalV.size(), 0, pConditionalV.size() - 1);
           GOptional<GFloat> cInv = pConditionalV[offset].Invert(p[0]);
           if (!cInv)
               return {};
           return GPoint2f(*cInv, *mInv);
       }

   public:
       // GPiecewiseConstant2D Private Members
       GBounds2f domain;
       GVector<GPiecewiseConstant1D> pConditionalV;
       GPiecewiseConstant1D pMarginal;
   };

}