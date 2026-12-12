#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>

namespace GMath
{
    template <typename T>
    class GPoint3;

    template <typename T>
    class GPoint2;
    // GPoint3
    /**
     * @brief 计算三维空间中两点之间的欧氏距离
     * @param p1 第一个点
     * @param p2 第二个点
     * @return 两点间的距离（标量 T）
     */
    template <typename T>
    G_HOST_DEVICE inline auto Distance(GPoint3<T> p1, GPoint3<T> p2) -> T {
        return Length(p1 - p2);
    }

    // GPoint2
    /**
     * @brief 计算二维平面中两点之间的欧氏距离
     * @param p1 第一个点
     * @param p2 第二个点
     * @return 两点间的距离（标量 T）
     */
    template <typename T>
    G_HOST_DEVICE inline auto Distance(GPoint2<T> p1, GPoint2<T> p2) -> T {
        return Length(p1 - p2);
    }
}