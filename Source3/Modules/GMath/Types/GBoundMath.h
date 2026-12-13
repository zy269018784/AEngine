#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>

namespace GMath
{
    template <typename T>
    class GBounds3;

    template <typename T>
    class GBounds2;

    template <typename T>
    class GPoint3;

    template <typename T>
    class GPoint2;

    // ============================================================================
    // GBounds2
    // ============================================================================

    /**
     * @brief 判断点 pt 是否位于边界 b 内（含边界）
     * @param pt 待判断的点
     * @param b 目标二维边界
     * @return true 表示 pt 在 b 内（闭区间），否则 false
     */
    template <typename T>
    G_HOST_DEVICE inline bool Inside(GPoint2<T> pt, const GBounds2<T>& b) {
        return (pt.x >= b.pMin.x && pt.x <= b.pMax.x && pt.y >= b.pMin.y && pt.y <= b.pMax.y);
    }

    /**
     * @brief 判断边界 ba 是否完全包含于边界 bb 内（含边界）
     * @param ba 被检查的二维边界
     * @param bb 目标二维边界
     * @return true 表示 ba 完全在 bb 内，否则 false
     */
    template <typename T>
    G_HOST_DEVICE inline bool Inside(const GBounds2<T>& ba, const GBounds2<T>& bb) {
        return (ba.pMin.x >= bb.pMin.x && ba.pMax.x <= bb.pMax.x && ba.pMin.y >= bb.pMin.y &&
            ba.pMax.y <= bb.pMax.y);
    }

    /**
     * @brief 求两个二维边界的并集
     * @param b1 第一个二维边界
     * @param b2 第二个二维边界
     * @return 同时包含 b1 与 b2 的最小二维边界
     */
    template <typename T>
    G_HOST_DEVICE inline GBounds2<T> Union(const GBounds2<T>& b1, const GBounds2<T>& b2) {
        // Be careful to not run the two-point Bounds constructor.
        GBounds2<T> ret;
        ret.pMin = Min(b1.pMin, b2.pMin);
        ret.pMax = Max(b1.pMax, b2.pMax);
        return ret;
    }


    /**
     * @brief 求两个二维边界的交集
     * @param b1 第一个二维边界
     * @param b2 第二个二维边界
     * @return 同时被 b1 与 b2 包含的二维边界（可能为空或反向）
     */
    template <typename T>
    G_HOST_DEVICE inline GBounds2<T> Intersect(const GBounds2<T>& b1, const GBounds2<T>& b2) {
        // Be careful to not run the two-point Bounds constructor.
        GBounds2<T> b;
        b.pMin = Max(b1.pMin, b2.pMin);
        b.pMax = Min(b1.pMax, b2.pMax);
        return b;
    }

    // ============================================================================
    // GBounds3
    // ============================================================================

    /**
     * @brief 判断点 pt 是否位于边界 b 内（含边界）
     * @param pt 待判断的三维点
     * @param b 目标三维边界
     * @return true 表示 pt 在 b 内（闭区间），否则 false
     */
    template <typename T>
    G_HOST_DEVICE inline bool Inside(GPoint3<T> pt, const GBounds3<T>& b) {
        return (pt.x >= b.pMin.x && pt.x <= b.pMax.x &&
                pt.y >= b.pMin.y && pt.y <= b.pMax.y &&
                pt.z >= b.pMin.z && pt.z <= b.pMax.z);
    }

    /**
     * @brief 判断边界 ba 是否完全包含于边界 bb 内（含边界）
     * @param ba 被检查的三维边界
     * @param bb 目标三维边界
     * @return true 表示 ba 完全在 bb 内，否则 false
     */
    template <typename T>
    G_HOST_DEVICE inline bool Inside(const GBounds3<T>& ba, const GBounds3<T>& bb) {
        return (ba.pMin.x >= bb.pMin.x && ba.pMax.x <= bb.pMax.x &&
                ba.pMin.y >= bb.pMin.y && ba.pMax.y <= bb.pMax.y &&
                ba.pMin.z >= bb.pMin.z && ba.pMax.z <= bb.pMax.z);
    }

    /**
     * @brief 求三维边界与一个点的并集
     * @param b   输入的三维边界
     * @param p   要并入的点
     * @return 同时包含 b 与点 p 的最小三维边界
     */
    template <typename T>
    G_HOST_DEVICE inline GBounds3<T> Union(const GBounds3<T>& b, GPoint3<T> p) {
        GBounds3<T> ret;
        ret.pMin = Min(b.pMin, p);
        ret.pMax = Max(b.pMax, p);
        return ret;
    }
    
    /**
     * @brief 求两个三维边界的并集
     * @param b1 第一个三维边界
     * @param b2 第二个三维边界
     * @return 同时包含 b1 与 b2 的最小三维边界
     */
    template <typename T>
    G_HOST_DEVICE inline GBounds3<T> Union(const GBounds3<T>& b1, const GBounds3<T>& b2) {
        // Be careful to not run the two-point Bounds constructor.
        GBounds3<T> ret;
        ret.pMin = Min(b1.pMin, b2.pMin);
        ret.pMax = Max(b1.pMax, b2.pMax);
        return ret;
    }

    /**
     * @brief 求两个三维边界的交集
     * @param b1 第一个三维边界
     * @param b2 第二个三维边界
     * @return 同时被 b1 与 b2 包含的三维边界（可能为空或反向）
     */
    template <typename T>
    G_HOST_DEVICE inline GBounds3<T> Intersect(const GBounds3<T>& b1, const GBounds3<T>& b2) {
        // Be careful to not run the two-point Bounds constructor.
        GBounds3<T> b;
        b.pMin = Max(b1.pMin, b2.pMin);
        b.pMax = Min(b1.pMax, b2.pMax);
        return b;
    }
}