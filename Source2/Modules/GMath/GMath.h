#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/GTypes.h>
#include <GMath/Types/GFloat.h>
#include <GMath/Util/GUtil.h>
#include <GMath/Types/GTypeDeclaration.h>

void GEXPORT HelloMath();
namespace GMath
{
    // ========================================================================
    // GBounds2 Union Functions
    // ========================================================================

    /**
     * @brief Compute the union of a bounding box and a point
     * @tparam T Component type
     * @param b Input bounding box
     * @param p Input point
     * @return Smallest bounding box containing both b and p
     */
    template <typename T>
    G_HOST_DEVICE inline GBounds2<T> Union(const GBounds2<T>& b, GPoint2<T> p) {
        GBounds2<T> ret;
        ret.pMin = Min(b.pMin, p);
        ret.pMax = Max(b.pMax, p);
        return ret;
    }

    /**
     * @brief Compute the union of two bounding boxes
     * @tparam T Component type
     * @param b1 First bounding box
     * @param b2 Second bounding box
     * @return Smallest bounding box containing both b1 and b2
     */
    template <typename T>
    G_HOST_DEVICE inline GBounds2<T> Union(const GBounds2<T>& b1, const GBounds2<T>& b2) {
        GBounds2<T> ret;
        ret.pMin = Min(b1.pMin, b2.pMin);
        ret.pMax = Max(b1.pMax, b2.pMax);
        return ret;
    }

    /**
     * @brief Test if a point is inside a bounding box (inclusive)
     * @param pt Point to test
     * @param b Bounding box
     * @return true if point is within [pMin, pMax] inclusive
     */
    template <typename T>
    G_HOST_DEVICE inline bool Inside(GPoint2<T> pt, const GBounds2<T>& b) {
        return (pt.x >= b.pMin.x && pt.x <= b.pMax.x &&
                pt.y >= b.pMin.y && pt.y <= b.pMax.y);
    }

    /**
     * @brief Test if bounding box a is completely inside bounding box b
     * @param ba Inner bounding box
     * @param bb Outer bounding box
     * @return true if ba is fully contained within bb
     */
    template <typename T>
    G_HOST_DEVICE inline bool Inside(const GBounds2<T>& ba, const GBounds2<T>& bb) {
        return (ba.pMin.x >= bb.pMin.x && ba.pMax.x <= bb.pMax.x &&
                ba.pMin.y >= bb.pMin.y && ba.pMax.y <= bb.pMax.y);
    }

    /**
     * @brief Compute the intersection of two bounding boxes
     * @param b1 First bounding box
     * @param b2 Second bounding box
     * @return Intersection bounding box (empty if they don't overlap)
     */
    template <typename T>
    G_HOST_DEVICE inline GBounds2<T> Intersect(const GBounds2<T>& b1, const GBounds2<T>& b2) {
        // Be careful to not run the two-point Bounds constructor
        GBounds2<T> b;
        b.pMin = Max(b1.pMin, b2.pMin);
        b.pMax = Min(b1.pMax, b2.pMax);
        return b;
    }

    /**
     * @brief Compute squared minimum distance from a point to a bounding box
     * @tparam T Point component type
     * @tparam U Bounds component type
     * @param p Input point
     * @param b Input bounding box
     * @return Squared distance (0 if point is inside the box)
     */
    template <typename T, typename U>
    G_HOST_DEVICE inline auto DistanceSquared(GPoint2<T> p, const GBounds2<U>& b) {
        using TDist = decltype(T{} - U{});
        TDist dx = std::max<TDist>({0, b.pMin.x - p.x, p.x - b.pMax.x});
        TDist dy = std::max<TDist>({0, b.pMin.y - p.y, p.y - b.pMax.y});
        return Sqr(dx) + Sqr(dy);
    }

    /**
     * @brief Compute minimum distance from a point to a bounding box
     * @tparam T Point component type
     * @tparam U Bounds component type
     * @param p Input point
     * @param b Input bounding box
     * @return Distance (0 if point is inside the box)
     */
    template <typename T, typename U>
    G_HOST_DEVICE inline auto Distance(GPoint2<T> p, const GBounds2<U>& b) {
        auto dist2 = DistanceSquared(p, b);
        return std::sqrt(dist2);
    }

    // ========================================================================
    // GBounds3 Union Functions
    // ========================================================================

    /**
     * @brief Compute the union of a bounding box and a point
     * @tparam T Component type
     * @param b Input bounding box
     * @param p Input point
     * @return Smallest bounding box containing both b and p
     */
    template <typename T>
    G_HOST_DEVICE inline GBounds3<T> Union(const GBounds3<T>& b, GPoint3<T> p) {
        GBounds3<T> ret;
        ret.pMin = Min(b.pMin, p);
        ret.pMax = Max(b.pMax, p);
        return ret;
    }

    /**
     * @brief Compute the union of two bounding boxes
     * @tparam T Component type
     * @param b1 First bounding box
     * @param b2 Second bounding box
     * @return Smallest bounding box containing both b1 and b2
     */
    template <typename T>
    G_HOST_DEVICE inline GBounds3<T> Union(const GBounds3<T>& b1, const GBounds3<T>& b2) {
        GBounds3<T> ret;
        ret.pMin = Min(b1.pMin, b2.pMin);
        ret.pMax = Max(b1.pMax, b2.pMax);
        return ret;
    }

    /**
     * @brief Test if a point is inside a bounding box (inclusive)
     * @param pt Point to test
     * @param b Bounding box
     * @return true if point is within [pMin, pMax] inclusive
     */
    template <typename T>
    G_HOST_DEVICE inline bool Inside(GPoint3<T> pt, const GBounds3<T>& b) {
        return (pt.x >= b.pMin.x && pt.x <= b.pMax.x &&
                pt.y >= b.pMin.y && pt.y <= b.pMax.y &&
                pt.z >= b.pMin.z && pt.z <= b.pMax.z);
    }

    /**
     * @brief Test if bounding box a is completely inside bounding box b
     * @param ba Inner bounding box
     * @param bb Outer bounding box
     * @return true if ba is fully contained within bb
     */
    template <typename T>
    G_HOST_DEVICE inline bool Inside(const GBounds3<T>& ba, const GBounds3<T>& bb) {
        return (ba.pMin.x >= bb.pMin.x && ba.pMax.x <= bb.pMax.x &&
                ba.pMin.y >= bb.pMin.y && ba.pMax.y <= bb.pMax.y &&
                ba.pMin.z >= bb.pMin.z && ba.pMax.z <= bb.pMax.z);
    }

    /**
     * @brief Compute the intersection of two bounding boxes
     * @param b1 First bounding box
     * @param b2 Second bounding box
     * @return Intersection bounding box (empty if they don't overlap)
     */
    template <typename T>
    G_HOST_DEVICE inline GBounds3<T> Intersect(const GBounds3<T>& b1, const GBounds3<T>& b2) {
        // Be careful to not run the two-point Bounds constructor
        GBounds3<T> b;
        b.pMin = Max(b1.pMin, b2.pMin);
        b.pMax = Min(b1.pMax, b2.pMax);
        return b;
    }

    /**
 * @brief Compute squared minimum distance from a point to a bounding box
 * @tparam T Point component type
 * @tparam U Bounds component type
 * @param p Input point
 * @param b Input bounding box
 * @return Squared distance (0 if point is inside the box)
 */
    template <typename T, typename U>
    G_HOST_DEVICE inline auto DistanceSquared(GPoint3<T> p, const GBounds3<U>& b) {
        using TDist = decltype(T{} - U{});
        TDist dx = std::max<TDist>({0, b.pMin.x - p.x, p.x - b.pMax.x});
        TDist dy = std::max<TDist>({0, b.pMin.y - p.y, p.y - b.pMax.y});
        TDist dz = std::max<TDist>({0, b.pMin.z - p.z, p.z - b.pMax.z});
        return Sqr(dx) + Sqr(dy) + Sqr(dz);
    }

    /**
     * @brief Compute minimum distance from a point to a bounding box
     * @tparam T Point component type
     * @tparam U Bounds component type
     * @param p Input point
     * @param b Input bounding box
     * @return Distance (0 if point is inside the box)
     */
    template <typename T, typename U>
    G_HOST_DEVICE inline auto Distance(GPoint3<T> p, const GBounds3<U>& b) {
        auto dist2 = DistanceSquared(p, b);
        return std::sqrt(dist2);
    }

    //

    template <typename GFloat, typename C>
    G_HOST_DEVICE inline constexpr GFloat EvaluatePolynomial(GFloat t, C c) {
        return c;
    }


    template <typename GFloat, typename C, typename... Args>
    G_HOST_DEVICE inline constexpr GFloat EvaluatePolynomial(GFloat t, C c, Args... cRemaining) {
        return FMA(t, EvaluatePolynomial(t, cRemaining...), c);
    }

    /*
     * 计算 a * b - c * d
     */
    template <typename Ta, typename Tb, typename Tc, typename Td>
    G_HOST_DEVICE inline auto DifferenceOfProducts(Ta a, Tb b, Tc c, Td d) {
        auto cd = c * d;
        auto differenceOfProducts = FMA(a, b, -cd);
        auto error = FMA(-c, d, cd);
        return differenceOfProducts + error;
    }

    G_HOST_DEVICE inline  GVector3f Cross(GVector3f v, GVector3f w)
    {
        return {
            DifferenceOfProducts(v.y, w.z, v.z, w.y),
            DifferenceOfProducts(v.z, w.x, v.x, w.z),
            DifferenceOfProducts(v.x, w.y, v.y, w.x)
            };
    }

    template <typename T>
    G_HOST_DEVICE inline GVector3<T> Cross(GVector3<T> v, GVector3<T> w) {
        return { DifferenceOfProducts(v.y, w.z, v.z, w.y),
                DifferenceOfProducts(v.z, w.x, v.x, w.z),
                DifferenceOfProducts(v.x, w.y, v.y, w.x) };
    }

    G_HOST_DEVICE inline GVector2i Floor(GVector2f a)
    {
        return GVector2i(static_cast<int>(std::floor(a.x)),static_cast<int>(std::floor(a.y)));
    }

    G_HOST_DEVICE inline GVector2f Frac(GVector2f a)
    {
        return GVector2f{
            a.x - std::floor(a.x),
            a.y - std::floor(a.y)
        };
    }

    G_HOST_DEVICE inline std::int32_t Ceil(GFloat A)
    {
        return std::ceil(A);
    }

    template <typename T>
    G_HOST_DEVICE inline void CoordinateSystem(GVector3<T> v1, GVector3<T>* v2, GVector3<T>* v3) {
        GFloat sign = std::copysign(GFloat(1), v1.z);
        GFloat a = -1 / (sign + v1.z);
        GFloat b = v1.x * v1.y * a;
        *v2 = GVector3<T>(1 + sign * Sqr(v1.x) * a, sign * b, -sign * v1.x);
        *v3 = GVector3<T>(b, sign + Sqr(v1.y) * a, -v1.y);
    }

    template <typename T>
    G_HOST_DEVICE inline void CoordinateSystem(GNormal3<T> v1, GVector3<T>* v2, GVector3<T>* v3) {
        GFloat sign = std::copysign(GFloat(1), v1.z);
        GFloat a = -1 / (sign + v1.z);
        GFloat b = v1.x * v1.y * a;
        *v2 = GVector3<T>(1 + sign * Sqr(v1.x) * a, sign * b, -sign * v1.x);
        *v3 = GVector3<T>(b, sign + Sqr(v1.y) * a, -v1.y);
    }

    G_HOST_DEVICE inline GFloat SafeASin(float x) {
        //DCHECK(x >= -1.0001 && x <= 1.0001);
        return std::asin(Clamp(x, -1, 1));
    }

    G_HOST_DEVICE inline GFloat SafeACos(float x) {
        //DCHECK(x >= -1.0001 && x <= 1.0001);
        return std::acos(Clamp(x, -1, 1));
    }

    G_HOST_DEVICE inline double SafeASin(double x) {
        //DCHECK(x >= -1.0001 && x <= 1.0001);
        return std::asin(Clamp(x, -1, 1));
    }

    G_HOST_DEVICE inline double SafeACos(double x) {
        //DCHECK(x >= -1.0001 && x <= 1.0001);
        return std::acos(Clamp(x, -1, 1));
    }

    template <typename T>
    G_HOST_DEVICE inline T Dot(GVector3<T> v, GVector3<T> w) {
        return v.x * w.x + v.y * w.y + v.z * w.z;
    }

    template <typename T>
    G_HOST_DEVICE inline T Dot(GVector3<T> v, GPoint3<T> w) {
        return v.x * w.x + v.y * w.y + v.z * w.z;
    }

    template <typename T>
    G_HOST_DEVICE inline T Dot(GPoint3<T> v, GVector3<T> w) {
        return v.x * w.x + v.y * w.y + v.z * w.z;
    }

    template <typename T>
    G_HOST_DEVICE inline T Dot(GVector3<T> v, GNormal3<T> w) {
        return v.x * w.x + v.y * w.y + v.z * w.z;
    }

    // GNormal3
    template <typename T>
    G_HOST_DEVICE inline T Dot(GNormal3<T> v, GNormal3<T> w) {
        return v.x * w.x + v.y * w.y + v.z * w.z;
    }

    template <typename T>
    G_HOST_DEVICE inline T Dot(GNormal3<T> v, GVector3<T> w) {
        return v.x * w.x + v.y * w.y + v.z * w.z;
    }

    G_HOST_DEVICE inline float SafeSqrt(float x) {
        return std::sqrt(fmaxf(0.f, x));
    }

    G_HOST_DEVICE inline GFloat Radians(GFloat deg) {
        return (Pi / 180) * deg;
    }

    G_HOST_DEVICE inline GFloat Degrees(GFloat rad) {
        return (180 / Pi) * rad;
    }

    template <int N>
    G_HOST_DEVICE inline void Init(GFloat m[N][N], int i, int j) {}

    template <int N, typename... Args>
    G_HOST_DEVICE inline void Init(GFloat m[N][N], int i, int j, GFloat v, Args... args) {
        m[i][j] = v;
        if (++j == N) {
            ++i;
            j = 0;
        }
        Init<N>(m, i, j, args...);
    }

    template <int N>
    G_HOST_DEVICE inline void InitDiag(GFloat m[N][N], int i) {}

    template <int N, typename... Args>
    G_HOST_DEVICE inline void InitDiag(GFloat m[N][N], int i, GFloat v, Args... args) {
        m[i][i] = v;
        InitDiag<N>(m, i + 1, args...);
    }

    template <typename Predicate>
    G_HOST_DEVICE inline size_t FindInterval(size_t sz, const Predicate& pred) {
        using ssize_t = std::make_signed_t<size_t>;
        ssize_t size = (ssize_t)sz - 2, first = 1;
        while (size > 0) {
            // Evaluate predicate at midpoint and update _first_ and _size_
            size_t half = (size_t)size >> 1, middle = first + half;
            bool predResult = pred(middle);
            first = predResult ? middle + 1 : first;
            size = predResult ? size - (half + 1) : half;
        }
        return (size_t)Clamp((ssize_t)first - 1, 0, sz - 2);
    }

    G_HOST_DEVICE inline GFloat Lerp(GFloat x, GFloat a, GFloat b) {
        return (1 - x) * a + x * b;
    }

    // Floating-point Inline Functions
    template <typename T>
    G_HOST_DEVICE inline GBool IsNaN(T v)
    {
        return std::isnan(v);
    }
#if 0
    // Floating-point Inline Functions
    template <typename T>
    G_HOST_DEVICE inline typename std::enable_if_t<std::is_floating_point_v<T>, bool>
        IsNaN(T v) {
        return std::isnan(v);
#if 0
#ifdef Support_Cuda
#ifdef __linux__
        return std::isnan(v);
#elif defined(_WIN32) || defined(_WIN64)
        return isnan(v);
#endif
#else
        return std::isnan(v);
#endif
#endif
    }

    template <typename T>
    G_HOST_DEVICE inline typename std::enable_if_t<std::is_integral_v<T>, GBool> IsNaN(T v) {
        return false;
    }

    template <typename T>
    G_HOST_DEVICE inline GBool boolIsNaN(T v) {
        return false;
    }
#endif
}