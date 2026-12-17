#include <GMath/Shapes/GTriangle.h>
#include <GMath/Types/GTypes.h>
#include <GMath/Types/GVectorMath.h>
#include <GMath/Types/GTuple3.h>
namespace GMath
{
    GTriangle:: GTriangle(GAbstractShape *Parent) : GAbstractShape(Parent)
    {

    }

    GTriangle::GTriangle(const GPoint3f* p0,  const GPoint3f* p1,  const GPoint3f* p2,
                         const GPoint2f* uv0, const GPoint2f* uv1, const GPoint2f* uv2,
                         GAbstractShape *Parent)
        : GAbstractShape(Parent), p0(*p0), p1(*p1), p2(*p2) , uv0(GPoint2f(0, 0)), uv1(GPoint2f(1, 0)), uv2(GPoint2f(1, 1))
    {
        if (uv0)
            this->uv0 = *uv0;

        if (uv1)
            this->uv1 = *uv1;

        if (uv2)
            this->uv2 = *uv2;

        this->dp02 = this->p0 - this->p2;
        this->dp12 = this->p1 - this->p2;
        // 着色法线 = 几何法线
        this->s_n = this->g_n = GNormal3f(Normalize(Cross(dp02, dp12)));

        //std::cout << "dp02 = (" << dp02.x << ", " << dp02.y << ", " << dp02.z << ")" << std::endl;
        //std::cout << "dp12 = (" << dp12.x << ", " << dp12.y << ", " << dp12.z << ")" << std::endl;

        //std::cout << "g_n = (" << g_n.x << ", " << g_n.y << ", " << g_n.z << ")" << std::endl;
        //std::cout << "s_n = (" << s_n.x << ", " << s_n.y << ", " << s_n.z << ")" << std::endl;

        //std::cout << "uv0 = (" << this->uv0.x << ", " << this->uv0.y << ")" << std::endl;
        //std::cout << "uv1 = (" << this->uv1.x << ", " << this->uv1.y << ")" << std::endl;
        //std::cout << "uv2 = (" << this->uv2.x << ", " << this->uv2.y << ")" << std::endl;
    }

    GTriangle::~ GTriangle()
    {

    }

    GBounds3f GTriangle::Bounds() const
    {
        return Union(GBounds3f(p0, p1), p2);
    }

    TriangleIntersection GTriangle::IntersectTriangleBasic(const GRay& ray, GFloat tMax) const
    {
        if (LengthSquared(Cross(p2 - p0, p1 - p0)) == 0)
            return{};

        GPoint3f p0t = p0 - GVector3f(ray.o);
        GPoint3f p1t = p1 - GVector3f(ray.o);
        GPoint3f p2t = p2 - GVector3f(ray.o);


        /*
         *
         */
        int kz = MaxComponentIndex(Abs(ray.d));
        int kx = kz + 1;
        if (kx == 3)
            kx = 0;
        int ky = kx + 1;
        if (ky == 3)
            ky = 0;
        GVector3f d = Permute(ray.d, { kx, ky, kz });
        p0t = Permute(p0t, { kx, ky, kz });
        p1t = Permute(p1t, { kx, ky, kz });
        p2t = Permute(p2t, { kx, ky, kz });

        /*
         * 三角形顶点转到射线原点的坐标系
         * 射线与三角形的焦点为(0, 0, z')
         *   ray.o =    { x, y, z }
         *   ray.d =    { dx, dy, dz }
         *
         *   交点p = { px, py, pz } = ray.o + ray.d * t = { x + t * dx, y + t * dy， z + t * dz }
         *
         *              | 1    0   -x   0 |
         *              | 0    1   -y   0 |
         *   S1 =       | 0    0   -z   0 |
         *              | 0    0    0   1 |
         *
         *              | 1    0   -dx/dz   0 |
         *              | 0    1   -dy/dz   0 |
         *   S2 =       | 0    0     1/dz   0 |
         *              | 0    0        0   1 |
         *
         *   p' = S2 * (p - ray.o) = S2 * t * ray.d = t * ray.d' = { 0, 0, t }
         *   ray.d' = S2 * ray.d = { 0, 0, 1 }
         *   ray.o' = S1 * ray.o = { 0, 0, 0 }
         *   p'     = ray.o' + t * ray.d' = { 0, 0, t }
         */
        GFloat Sx = -d.x / d.z;
        GFloat Sy = -d.y / d.z;
        GFloat Sz = 1 / d.z;
        p0t.x += Sx * p0t.z;
        p0t.y += Sy * p0t.z;
        p1t.x += Sx * p1t.z;
        p1t.y += Sy * p1t.z;
        p2t.x += Sx * p2t.z;
        p2t.y += Sy * p2t.z;


        /*
         * 叉积:
         * a x b = ax * by - ay * bx
         * a x b > 0, b 在 a 的逆时针
         * a x b < 0, b 在 a 的顺时针
         * a x b = 0, a 与 b 平行
         *
         * 交点p' = { 0, 0, t }
         * 三角形顶点p1, p2, p3
         * 转换后的三角形顶点p0', p1', p2'
         *
         * e(p)的绝对值|e(p)|为三角形面积的两倍
         *
         * e0(p) = (p1'x - p2'x)(p'y - p2'y) - (p'x - p2'x)(p1'y - p2'y)
         *       = -p2'y(p1'x - p2'x) +  p2'x(p1'y - p2'y)
         *       = p2'x(p1'y - p2'y) - p2'y(p1'x - p2'x)
         *       = -p2'y p1'x + p2'x p2'y + p2'x p1'y - p2'y p2'x
         *       = p2'x p1'y - p2'y p1'x
         *
         * e1(p) = (p2'x - p1'x)(p'y - p1'y) - (p'x - p1'x)(p2'y - p1'y)
         *       =  -p1'y(p2'x - p1'x) +  p1'x(p2'y - p1'y)
         *       = p1'x(p2'y - p1'y) - p1'y(p2'x - p1'x)
         *       = -p1'y p2'x + p1'x p1'y + p1'x p2'y - p1'y p1'x
         *       = p1'x p2'y - p1'y p2'x
         *
         * e2(p) = (p1'x - p0'x)(p'y - p0'y) - (p'x - p0'x)(p1'y - p0'y)
         *       =  -p0'y(p1'x - p0'x) +  p0'x(p1'y - p0'y)
         *       = p0'x(p1'y - p0'y) - p0'y(p1'x - p0'x)
         *       = -p0'y p1'x + p0'x p0'y + p0'x p1'y - p0'y p0'x
         *       = p0'x p1'y - p0'y p1'x
         */

        /*
         * 计算3条边的e(p)
         */
        GFloat e0 = DifferenceOfProducts(p1t.x, p2t.y, p1t.y, p2t.x);
        GFloat e1 = DifferenceOfProducts(p2t.x, p0t.y, p2t.y, p0t.x);
        GFloat e2 = DifferenceOfProducts(p0t.x, p1t.y, p0t.y, p1t.x);
       // printf("e0 = %f  e1 = %f  e2 = %f\n", e0, e1, e2);

        // Fall back to double precision test at triangle edges
        if (sizeof(GFloat) == sizeof(float) && (e0 == 0.0f || e1 == 0.0f || e2 == 0.0f)) {
            double p2txp1ty = (double)p2t.x * (double)p1t.y;
            double p2typ1tx = (double)p2t.y * (double)p1t.x;
            e0 = (float)(p2typ1tx - p2txp1ty);
            double p0txp2ty = (double)p0t.x * (double)p2t.y;
            double p0typ2tx = (double)p0t.y * (double)p2t.x;
            e1 = (float)(p0typ2tx - p0txp2ty);
            double p1txp0ty = (double)p1t.x * (double)p0t.y;
            double p1typ0tx = (double)p1t.y * (double)p0t.x;
            e2 = (float)(p1typ0tx - p1txp0ty);
        }

        /*
         * e(p) 全小于0 或者 全大于0 才相交
         */
        if ((e0 < 0 || e1 < 0 || e2 < 0) && (e0 > 0 || e1 > 0 || e2 > 0))
            return {};

        GFloat det = e0 + e1 + e2;
        if (det == 0)
            return {};

        p0t.z *= Sz;
        p1t.z *= Sz;
        p2t.z *= Sz;
        GFloat tScaled = e0 * p0t.z + e1 * p1t.z + e2 * p2t.z;

        if (det < 0 && (tScaled >= 0 || tScaled < tMax * det))
            return {};
        else if (det > 0 && (tScaled <= 0 || tScaled > tMax * det))
            return {};


        GFloat invDet = 1 / det;
        GFloat b0 = e0 * invDet, b1 = e1 * invDet, b2 = e2 * invDet;
        GFloat t = tScaled * invDet;

       // printf("b0 = %f  b1 = %f  b2 = %f t = %f\n", b0, b1, b2, t);
        return TriangleIntersection{ b0, b1, b2, t };
    }


    GSurfaceInteraction GTriangle::InteractionFromIntersection(TriangleIntersection ti, GFloat time, GVector3f wo) const
    {
        GVector3f dp02 = p0 - p2, dp12 = p1 - p2;

        //GPoint2f uv0 = GPoint2f(0, 0), uv1 = GPoint2f(1, 0), uv2 = GPoint2f(1, 1);

        GVector2f duv02 = uv0 - uv2, duv12 = uv1 - uv2;

        GBool flipNormal = false;
        // 交点
        GPoint3f pHit;
        GPoint3fi pi;
        pHit = p0 * ti.b0 + p1 * ti.b1 + p2 * ti.b2;
        pi = GPoint3fi(pHit, 0);

        //std::cout << "pHit = (" << pHit.x << ", " << pHit.y << ", " << pHit.z << ")" << std::endl;
        // 交点的UV
        GPoint2f uvHit;
        uvHit = ti.b0 * uv0 + ti.b1 * uv1 + ti.b2 * uv2;
        // 着色法线 = 几何法线
        //s_n = g_n = GNormal3f(Normalize(Cross(dp02, dp12)));

        // ti.b0 * n0 + ti.b1 * n1 + ti.b2 * n2;

        // 打印 dp02
        //std::cout << "dp02 = (" << dp02.x << ", " << dp02.y << ", " << dp02.z << ")" << std::endl;

        // 打印 dp12
#if 0
        std::cout << "dp12 = (" << dp12.x << ", " << dp12.y << ", " << dp12.z << ")" << std::endl;

        std::cout << "ti.b = (" << ti.b0 << ", " << ti.b1 << ", " << ti.b2 << ")" << std::endl;

        std::cout << "uv0 " << uv0.x << ", " << uv0.y << std::endl;
        std::cout << "uv1 " << uv1.x << ", " << uv1.y << std::endl;
        std::cout << "uv2 " << uv2.x << ", " << uv2.y << std::endl;

        std::cout << "uv " << uvHit.x << ", " << uvHit.y << std::endl;
#endif
        return GSurfaceInteraction(pi, uvHit, wo, g_n, g_dpdu, g_dpdv, g_dndu, g_dndv, s_n, s_dpdu, s_dpdv, s_dndu, s_dndv, flipNormal);
    }

    GOptional<GShapeIntersection> GTriangle::Intersect(const GRay& ray, GFloat tMax) const
    {
        GOptional<TriangleIntersection> TriIsect = IntersectTriangleBasic(ray, tMax);
        /*
         * 没有相交
         */
        if (!TriIsect)
        {
            return {};
        }

        if (TriIsect->t <= 0) {
            return {};
        }
//
        GSurfaceInteraction Intr = InteractionFromIntersection(*TriIsect, 0, -ray.d);
       // return {};
       // return {Intr, TriIsect->t};
        return GShapeIntersection(Intr, TriIsect->t);
    }

}