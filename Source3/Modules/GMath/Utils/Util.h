#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
namespace GMath
{
    /**
     * @brief Reinterpret the bits of one type as another (size must match)
     * @tparam To Destination type
     * @tparam From Source type
     * @param src Source value
     * @return Destination value with same bit representation
     */
    template <class To, class From>
    GEXPORT G_HOST_DEVICE typename std::enable_if_t<sizeof(To) == sizeof(From) &&
                              std::is_trivially_copyable_v<From> &&
                              std::is_trivially_copyable_v<To>,
                              To>
    Bit_Cast(const From& src) noexcept {
        static_assert(std::is_trivially_constructible_v<To>,
                      "This implementation requires the destination type to be trivially constructible");
        To dst;
        std::memcpy(&dst, &src, sizeof(To));
        return dst;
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
}