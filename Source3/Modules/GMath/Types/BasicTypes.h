#pragma once
#include <cstdint>

namespace GMath
{
    using GFloat     = float;
    using GDouble    = double;
    using GUInt8     = std::uint8_t;
    using GUInt16    = std::uint16_t;
    using GUInt32    = std::uint32_t;
    using GUInt64    = std::uint64_t;
    using GInt8      = std::int8_t;
    using GInt16     = std::int16_t;
    using GInt32     = std::int32_t;
    using GInt64     = std::int64_t;
    using GChar8     = char;
    using GUChar8    = unsigned char;
    using GBool      = bool;

    #define Pi		3.14159265358979323846f
    #define InvPi	0.31830988618379067154f
    #define Inv2Pi	0.15915494309189533577f
    #define Inv4Pi	0.07957747154594766788f
    #define PiOver2 1.57079632679489661923f
    #define PiOver4 0.78539816339744830961f
    #define Sqrt2	1.41421356237309504880f
    #define Infinity std::numeric_limits<GFloat>::infinity()
}
