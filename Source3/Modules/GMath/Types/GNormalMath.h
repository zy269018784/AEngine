#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/GVector2.h>
#include <GMath/Types/GVector3.h>

namespace GMath
{
    template <typename T>
    class GNormal3;

    template <typename T>
    class GNormal2;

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

        // ========================================================================
    // Scalar Arithmetic Operators (U +  GNormal3)
    // ========================================================================
    /**
     * @brief Scalar addition: s + normal
     * @tparam T Normal component type
     * @tparam U Scalar type
     * @param s Left-hand side scalar
     * @param t Right-hand side normal
     * @return Normal with components (s + t.x, s + t.y, s + t.z)
     */
    template <typename T, typename U>
    typename std::enable_if<!std::is_same< GNormal3<T>, U>::value,  GNormal3<T>>::type
    G_HOST_DEVICE inline operator+(U s,  GNormal3<T> t) {
        return { s + t.x, s + t.y, s + t.z };
    }

    /**
     * @brief Scalar subtraction: s - normal
     * @tparam T Normal component type
     * @tparam U Scalar type
     * @param s Left-hand side scalar
     * @param t Right-hand side normal
     * @return Normal with components (s - t.x, s - t.y, s - t.z)
     */
    template <typename T, typename U>
    typename std::enable_if<!std::is_same< GNormal3<T>, U>::value,  GNormal3<T>>::type
    G_HOST_DEVICE inline operator-(U s,  GNormal3<T> t) {
        return { s - t.x, s - t.y, s - t.z };
    }

    /**
     * @brief Scalar multiplication: s * normal
     * @tparam T Normal component type
     * @tparam U Scalar type
     * @param s Left-hand side scalar multiplier
     * @param t Right-hand side normal
     * @return Normal with components (s * t.x, s * t.y, s * t.z)
     */
    template <typename T, typename U>
    typename std::enable_if<!std::is_same< GNormal3<T>, U>::value,  GNormal3<T>>::type
    G_HOST_DEVICE inline operator*(U s,  GNormal3<T> t) {
        return { s * t.x, s * t.y, s * t.z };
    }

    /**
     * @brief Scalar division: s / normal (component-wise)
     * @tparam T Normal component type
     * @tparam U Scalar type
     * @param s Left-hand side scalar dividend
     * @param t Right-hand side normal divisor
     * @return Normal with components (s / t.x, s / t.y, s / t.z)
     */
    template <typename T, typename U>
    typename std::enable_if<!std::is_same< GNormal3<T>, U>::value,  GNormal3<T>>::type
    G_HOST_DEVICE inline operator/(U s,  GNormal3<T> t) {
        return { s / t.x, s / t.y, s / t.z };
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

    // GNormal2
    template <typename T>
    G_HOST_DEVICE inline T Dot(GNormal2<T> v, GNormal2<T> w) {
        return v.x * w.x + v.y * w.y;
    }

    template <typename T>
    G_HOST_DEVICE inline T Dot(GNormal2<T> v, GVector2<T> w) {
        return v.x * w.x + v.y * w.y;
    }
}