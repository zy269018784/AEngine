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
}
