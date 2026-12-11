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
     * @brief Check if an integral value is infinite (always false)
     * @tparam T Integral type
     * @param v Value to check
     * @return false for all integral types
     */
    template <typename T>
    G_HOST_DEVICE inline typename std::enable_if_t<std::is_integral_v<T>, bool> IsInf(T v) {
        return false;
    }

    template <typename T>
    G_HOST_DEVICE inline typename std::enable_if_t<std::is_floating_point_v<T>, bool> IsInf(T v) {

        return std::isinf(v);
    }


    /**
     * @brief Check if a floating point value is finite
     * @tparam T Floating point type
     * @param v Value to check
     * @return true if value is finite (not inf or nan)
     */
    template <typename T>
    G_HOST_DEVICE inline typename std::enable_if_t<std::is_floating_point_v<T>, bool>
    IsFinite(T v) {
        return std::isfinite(v);
    }

    /**
     * @brief Check if an integral value is finite (always true)
     * @tparam T Integral type
     * @param v Value to check
     * @return true for all integral types
     */
    template <typename T>
    G_HOST_DEVICE inline typename std::enable_if_t<std::is_integral_v<T>, bool> IsFinite(T v) {
        return true;
    }

    /**
     * @brief Compute gamma correction factor for floating point error analysis
     * @param n Number of operations
     * @return Gamma factor: (n * MachineEpsilon) / (1 - n * MachineEpsilon)
     */
    G_HOST_DEVICE inline constexpr GFloat gamma(int n) {
        return (n * MachineEpsilon) / (1 - n * MachineEpsilon);
    }

    // ========================================================================
    // Fused Multiply-Add (FMA)
    // ========================================================================

    /**
     * @brief FMA for integral types (simple multiply-add)
     * @tparam T Integral type
     * @param a Multiplier
     * @param b Multiplier
     * @param c Addend
     * @return a * b + c
     */
    template <typename T>
    G_HOST_DEVICE inline typename std::enable_if_t<std::is_integral_v<T>, T> FMA(T a, T b, T c) {
        return a * b + c;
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

    // ========================================================================
    // Type Punning with Bit Cast
    // ========================================================================

    /**
     * @brief Reinterpret the bits of one type as another (size must match)
     * @tparam To Destination type
     * @tparam From Source type
     * @param src Source value
     * @return Destination value with same bit representation
     */
    template <class To, class From>
    typename std::enable_if_t<sizeof(To) == sizeof(From) &&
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

    /**
     * @brief Convert float to its bit representation as uint32_t
     * @param f Input float
     * @return Bit representation of the float
     */
    G_HOST_DEVICE inline std::uint32_t FloatToBits(float f) {
        return Bit_Cast<std::uint32_t, float>(f);
    }

    /**
     * @brief Convert uint32_t bit representation back to float
     * @param ui Input uint32_t
     * @return GFloat with the given bit representation
     */
    G_HOST_DEVICE inline float BitsToFloat(std::uint32_t ui) {
        return Bit_Cast<float, std::uint32_t>(ui);
    }

    // ========================================================================
    // Next GFloat (ULP-based Adjacent Values)
    // ========================================================================

    /**
     * @brief Get the next representable float greater than v
     * @param v Input float
     * @return Smallest float > v (or v if already +inf)
     */
    G_HOST_DEVICE inline float NextFloatUp(float v) {
        // Handle infinity and negative zero
        if (IsInf(v) && v > 0.f)
            return v;
        if (v == -0.f)
            v = 0.f;

        // Advance v to next higher float
        std::uint32_t ui = FloatToBits(v);
        if (v >= 0)
            ++ui;
        else
            --ui;
        return BitsToFloat(ui);
    }

    /**
     * @brief Get the next representable float less than v
     * @param v Input float
     * @return Largest float < v (or v if already -inf)
     */
    G_HOST_DEVICE inline float NextFloatDown(float v) {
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

    // ========================================================================
    // Basic Math Utilities
    // ========================================================================

    /**
     * @brief Compute square of a value
     * @tparam T Numeric type
     * @param v Input value
     * @return v * v
     */
    template <typename T>
    G_HOST_DEVICE inline constexpr T Sqr(T v) {
        return v * v;
    }

} // namespace GMath