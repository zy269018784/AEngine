#pragma once
#include <cstdint>
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>

/* 置位：把第 bit 位置 1 */
G_HOST_DEVICE inline std::uint32_t BitSet(std::uint32_t val, int bit)
{
    return val | (1u << bit);
}

/* 清位：把第 bit 位清 0 */
G_HOST_DEVICE inline std::uint32_t BitClear(std::uint32_t val, int bit)
{
    return val & ~(1u << bit);
}

/* 翻转：把第 bit 位取反 */
G_HOST_DEVICE inline std::uint32_t BitToggle(std::uint32_t val, int bit)
{
    return val ^ (1u << bit);
}

/* 测试：返回第 bit 位是否为 1 */
G_HOST_DEVICE inline int BitTest(std::uint32_t val, int bit)
{
    return (val >> bit) & 1u;
}