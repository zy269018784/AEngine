#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/GTuple2.h>

namespace GMath {

    // Forward declaration for GVector2
    template <typename T>
    class GVector2;

    /**
     * @brief 2D normal vector (surface normal, always unit length in practice)
     * @tparam T Component type (float, double, etc.)
     * @note  GNormal2 is distinct from GVector2 for semantic correctness
     *       Normals transform differently from vectors under non-uniform scaling
     */
    template <typename T>
    class GEXPORT GNormal2 : public GTuple2< GNormal2, T> {
    public:
        // ========================================================================
        // Using declarations to bring base class members into scope
        // ========================================================================
        using GTuple2< GNormal2, T>::x;
        using GTuple2< GNormal2, T>::y;
        using GTuple2< GNormal2, T>::HasNaN;
        using GTuple2< GNormal2, T>::operator+;
        using GTuple2< GNormal2, T>::operator*;
        using GTuple2< GNormal2, T>::operator*=;

        // ========================================================================
        // Constructors
        // ========================================================================

        /**
         * @brief Default constructor (zero-initialized)
         */
         GNormal2() = default;

        /**
         * @brief Construct from x, y components
         * @param x X component
         * @param y Y component
         */
         G_HOST_DEVICE GNormal2(T x, T y) : GTuple2< GNormal2, T>(x, y) {}

        /**
         * @brief Construct from normal of different type (with conversion)
         * @tparam U Source component type
         * @param v Source normal
         */
        template <typename U>
        G_HOST_DEVICE explicit GNormal2<T>(GNormal2<U> v) : GTuple2<GNormal2, T>(T(v.x), T(v.y)) {}

        /**
         * @brief Construct from vector of different type (with conversion)
         * @tparam U Source component type
         * @param v Source vector
         * @note Explicit: prevents unintended vector-to-normal conversion
         */
        template <typename U>
        G_HOST_DEVICE explicit  GNormal2<T>(GVector2<U> v)
            : GTuple2< GNormal2, T>(T(v.x), T(v.y)) {}
    };


    // ========================================================================
    // Scalar Arithmetic Operators (U +  GNormal2)
    // ========================================================================
    /**
     * @brief Scalar addition: s + normal
     * @tparam T Normal component type
     * @tparam U Scalar type
     * @param s Left-hand side scalar
     * @param t Right-hand side normal
     * @return Normal with components (s + t.x, s + t.y)
     */
    template <typename T, typename U>
    typename std::enable_if<!std::is_same<GNormal2<T>, U>::value,  GNormal2<T>>::type
    G_HOST_DEVICE inline operator+(U s,  GNormal2<T> t) {
        return { s + t.x, s + t.y };
    }

    /**
     * @brief Scalar subtraction: s - normal
     * @tparam T Normal component type
     * @tparam U Scalar type
     * @param s Left-hand side scalar
     * @param t Right-hand side normal
     * @return Normal with components (s - t.x, s - t.y)
     */
    template <typename T, typename U>
    typename std::enable_if<!std::is_same< GNormal2<T>, U>::value,  GNormal2<T>>::type
    G_HOST_DEVICE inline operator-(U s,  GNormal2<T> t) {
        return { s - t.x, s - t.y };
    }

    /**
     * @brief Scalar multiplication: s * normal
     * @tparam T Normal component type
     * @tparam U Scalar type
     * @param s Left-hand side scalar multiplier
     * @param t Right-hand side normal
     * @return Normal with components (s * t.x, s * t.y)
     */
    template <typename T, typename U>
    typename std::enable_if<!std::is_same< GNormal2<T>, U>::value,  GNormal2<T>>::type
    G_HOST_DEVICE inline operator*(U s,  GNormal2<T> t) {
        return { s * t.x, s * t.y };
    }

    /**
     * @brief Scalar division: s / normal (component-wise)
     * @tparam T Normal component type
     * @tparam U Scalar type
     * @param s Left-hand side scalar dividend
     * @param t Right-hand side normal divisor
     * @return Normal with components (s / t.x, s / t.y)
     */
    template <typename T, typename U>
    typename std::enable_if<!std::is_same< GNormal2<T>, U>::value,  GNormal2<T>>::type
    G_HOST_DEVICE inline operator/(U s,  GNormal2<T> t) {
        return { s / t.x, s / t.y };
    }

#if 0
    // ========================================================================
    //  GNormal2 Geometric Functions (Currently disabled)
    // ========================================================================

    /**
     * @brief Compute squared length of a 2D normal
     * @param n Input normal
     * @return Sum of squares of components
     */
    template <typename T>
    inline auto LengthSquared( GNormal2<T> n) -> typename Float {
        return Sqr(n.x) + Sqr(n.y);
    }

    /**
     * @brief Compute length (magnitude) of a 2D normal
     * @param n Input normal
     * @return Euclidean length
     */
    template <typename T>
    inline auto Length( GNormal2<T> n) -> typename Float {
        using std::sqrt;
        return sqrt(LengthSquared(n));
    }

    /**
     * @brief Normalize a 2D normal to unit length
     * @param n Input normal
     * @return Unit normal
     */
    template <typename T>
    inline auto Normalize( GNormal2<T> n) {
        return n / Length(n);
    }

    /**
     * @brief Dot product of two normals
     * @param v First normal
     * @param w Second normal
     * @return Dot product
     */
    template <typename T>
    inline T Dot( GNormal2<T> v,  GNormal2<T> w) {
        return v.x * w.x + v.y * w.y;
    }

    /**
     * @brief Dot product of a normal and a vector
     * @param v Normal
     * @param w Vector
     * @return Dot product
     */
    template <typename T>
    inline T Dot( GNormal2<T> v, GVector2<T> w) {
        return v.x * w.x + v.y * w.y;
    }
#endif

} // namespace GMath