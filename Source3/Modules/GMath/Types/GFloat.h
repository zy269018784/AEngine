#pragma once
#include <GCore/GHostDevice.h>
#include <GMath/Types/BasicTypes.h>
#include <GMath/Utils/Util.h>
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

    /**
     * @brief Convert GFloat to its bit representation as uint32_t
     * @param f Input GFloat
     * @return Bit representation of the GFloat
     */
    G_HOST_DEVICE inline std::uint32_t FloatToBits(GFloat f) {
        return Bit_Cast<std::uint32_t, GFloat>(f);
    }

    /**
     * @brief Convert uint32_t bit representation back to GFloat
     * @param ui Input uint32_t
     * @return GFloat with the given bit representation
     */
    G_HOST_DEVICE inline GFloat BitsToFloat(std::uint32_t ui) {
        return Bit_Cast<GFloat, std::uint32_t>(ui);
    }

    // ========================================================================
    // Next GFloat (ULP-based Adjacent Values)
    // ========================================================================

    /**
     * @brief Get the next representable GFloat greater than v
     * @param v Input GFloat
     * @return Smallest GFloat > v (or v if already +inf)
     */
    G_HOST_DEVICE inline GFloat NextFloatUp(GFloat v) {
        // Handle infinity and negative zero
        if (IsInf(v) && v > 0.f)
            return v;
        if (v == -0.f)
            v = 0.f;

        // Advance v to next higher GFloat
        std::uint32_t ui = FloatToBits(v);
        if (v >= 0)
            ++ui;
        else
            --ui;
        return BitsToFloat(ui);
    }

    /**
     * @brief Get the next representable GFloat less than v
     * @param v Input GFloat
     * @return Largest GFloat < v (or v if already -inf)
     */
    G_HOST_DEVICE inline GFloat NextFloatDown(GFloat v) {
        // Handle infinity and positive zero
        if (IsInf(v) && v < 0.)
            return v;
        if (v == 0.f)
            v = -0.f;

        std::uint32_t ui = FloatToBits(v);
        if (v > 0)
            --ui;
        else
            ++ui;
        return BitsToFloat(ui);
    }

     // ========================================================================
    // Rounding Operations (Directed Rounding)
    // ========================================================================

    /**
     * @brief Add with rounding up
     * @param a First operand
     * @param b Second operand
     * @return NextFloatUp(a + b)
     */
    G_HOST_DEVICE inline GFloat AddRoundUp(GFloat a, GFloat b) {
        return NextFloatUp(a + b);
    }

    /**
     * @brief Add with rounding down
     * @param a First operand
     * @param b Second operand
     * @return NextFloatDown(a + b)
     */
    G_HOST_DEVICE inline GFloat AddRoundDown(GFloat a, GFloat b) {
        return NextFloatDown(a + b);
    }

    /**
     * @brief Subtract with rounding up (a - b)
     * @param a First operand
     * @param b Second operand
     * @return NextFloatUp(a - b)
     */
    G_HOST_DEVICE inline GFloat SubRoundUp(GFloat a, GFloat b) {
        return AddRoundUp(a, -b);
    }

    /**
     * @brief Subtract with rounding down (a - b)
     * @param a First operand
     * @param b Second operand
     * @return NextFloatDown(a - b)
     */
    G_HOST_DEVICE inline GFloat SubRoundDown(GFloat a, GFloat b) {
        return AddRoundDown(a, -b);
    }

    /**
     * @brief Multiply with rounding up
     * @param a First operand
     * @param b Second operand
     * @return NextFloatUp(a * b)
     */
    G_HOST_DEVICE inline GFloat MulRoundUp(GFloat a, GFloat b) {
        return NextFloatUp(a * b);
    }

    /**
     * @brief Multiply with rounding down
     * @param a First operand
     * @param b Second operand
     * @return NextFloatDown(a * b)
     */
    G_HOST_DEVICE inline GFloat MulRoundDown(GFloat a, GFloat b) {
        return NextFloatDown(a * b);
    }

    /**
     * @brief Divide with rounding up (a / b)
     * @param a Numerator
     * @param b Denominator
     * @return NextFloatUp(a / b)
     */
    G_HOST_DEVICE inline GFloat DivRoundUp(GFloat a, GFloat b) {
        return NextFloatUp(a / b);
    }

    /**
     * @brief Divide with rounding down (a / b)
     * @param a Numerator
     * @param b Denominator
     * @return NextFloatDown(a / b)
     */
    G_HOST_DEVICE inline GFloat DivRoundDown(GFloat a, GFloat b) {
        return NextFloatDown(a / b);
    }

    /**
     * @brief Square root with rounding up
     * @param a Input value
     * @return NextFloatUp(sqrt(a))
     */
    G_HOST_DEVICE inline GFloat SqrtRoundUp(GFloat a) {
        return NextFloatUp(std::sqrt(a));
    }

    /**
     * @brief Square root with rounding down
     * @param a Input value
     * @return max(0, NextFloatDown(sqrt(a)))
     */
    G_HOST_DEVICE inline GFloat SqrtRoundDown(GFloat a) {
        return std::max<GFloat>(0, NextFloatDown(std::sqrt(a)));
    }

    /**
     * @brief Fused multiply-add with rounding up
     * @param a Multiplier
     * @param b Multiplier
     * @param c Addend
     * @return NextFloatUp(FMA(a, b, c))
     */
    G_HOST_DEVICE inline GFloat FMARoundUp(GFloat a, GFloat b, GFloat c) {
        return NextFloatUp(FMA(a, b, c));
    }

    /**
     * @brief Fused multiply-add with rounding down
     * @param a Multiplier
     * @param b Multiplier
     * @param c Addend
     * @return NextFloatDown(FMA(a, b, c))
     */
    G_HOST_DEVICE inline GFloat FMARoundDown(GFloat a, GFloat b, GFloat c) {
        return NextFloatDown(FMA(a, b, c));
    }
}
