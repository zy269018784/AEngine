#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/BasicTypes.h>
//#include <GMath/Types/GInterval.h>
namespace GMath
{
    template <typename T>
    GEXPORT G_HOST_DEVICE inline void Swap(T& a, T& b) {
        T tmp = std::move(a);
        a = std::move(b);
        b = std::move(tmp);
    }

    template <typename T>
    GEXPORT G_HOST_DEVICE inline constexpr T Sqr(T v) {
        return v * v;
    }

    // Floating-point Inline Functions
    template <typename T>
    GEXPORT G_HOST_DEVICE inline typename std::enable_if_t<std::is_floating_point_v<T>, bool> IsNaN(T v)
    {
        return std::isnan(v);
    }

    template <typename T>
    GEXPORT G_HOST_DEVICE inline typename std::enable_if_t<std::is_integral_v<T>, bool> IsNaN(T v)
    {
        return false;
    }


    template <typename T>
    GEXPORT G_HOST_DEVICE inline typename std::enable_if_t<std::is_floating_point_v<T>, bool>IsInf(T v)
    {
        return std::isinf(v);
    }

    template <typename T>
    GEXPORT G_HOST_DEVICE inline typename std::enable_if_t<std::is_integral_v<T>, bool> IsInf(T v)
    {
        return false;
    }

    template <typename T>
    GEXPORT G_HOST_DEVICE inline typename std::enable_if_t<std::is_floating_point_v<T>, bool>
    IsFinite(T v)
    {
        return std::isfinite(v);
    }

    template <typename T>
    GEXPORT G_HOST_DEVICE inline typename std::enable_if_t<std::is_integral_v<T>, bool> IsFinite(T v)
    {
        return true;
    }

    template <int N>
    GEXPORT G_HOST_DEVICE inline void Init(GFloat m[N][N], int i, int j) {}

    template <int N, typename... Args>
    GEXPORT G_HOST_DEVICE inline void Init(GFloat m[N][N], int i, int j, GFloat v, Args... args) {
        m[i][j] = v;
        if (++j == N) {
            ++i;
            j = 0;
        }
        Init<N>(m, i, j, args...);
    }
    
    template <int N>
    GEXPORT G_HOST_DEVICE inline void InitDiag(GFloat m[N][N], int i) {}

    template <int N, typename... Args>
    GEXPORT G_HOST_DEVICE inline void InitDiag(GFloat m[N][N], int i, GFloat v, Args... args) {
        m[i][i] = v;
        InitDiag<N>(m, i + 1, args...);
    }
}