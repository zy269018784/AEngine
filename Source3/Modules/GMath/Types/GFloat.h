#pragma once
#include <GCore/GHostDevice.h>
#include <GMath/Types/BasicTypes.h>
#include <limits>
#include <cstring>
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace GMath
{
    // ========================================================================
    // Type Traits and Floating Point Helpers
    // ========================================================================
    #define MachineEpsilon std::numeric_limits<GFloat>::epsilon() * 0.5f

    /**
    * @brief Compute gamma correction factor for floating point error analysis
    * @param n Number of operations
    * @return Gamma factor: (n * MachineEpsilon) / (1 - n * MachineEpsilon)
    */
    G_HOST_DEVICE inline constexpr GFloat gamma(int n) {
        return (n * MachineEpsilon) / (1 - n * MachineEpsilon);
    }

    /**
     * @brief FMA for floating point (uses hardware FMA if available)
     * @param a Multiplier
     * @param b Multiplier
     * @param c Addend
     * @return a * b + c with single rounding
     */
    G_HOST_DEVICE inline GFloat FMA(GFloat a, GFloat b, GFloat c) {
        return std::fma(a, b, c);
    }

    template <typename Ta, typename Tb, typename Tc, typename Td>
    G_HOST_DEVICE inline auto DifferenceOfProducts(Ta a, Tb b, Tc c, Td d) {
        auto cd = c * d;
        auto differenceOfProducts = FMA(a, b, -cd);
        auto error = FMA(-c, d, cd);
        return differenceOfProducts + error;
    }
}
