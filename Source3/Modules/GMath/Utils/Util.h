#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Types/BasicTypes.h>
#include <cmath>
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

    /**
     * @brief 交换两个同类型对象的值
     * @tparam T 对象类型
     * @param a 第一个对象
     * @param b 第二个对象
     */
    template <typename T>
    GEXPORT G_HOST_DEVICE inline void Swap(T& a, T& b) {
        T tmp = std::move(a);
        a = std::move(b);
        b = std::move(tmp);
    }

    template <typename T>
    G_HOST_DEVICE inline T Mod(T a, T b) {
        T result = a - b * (a / b);
        return (T)((result < 0) ? result + b : result);
    }

    /**
     * @brief 计算一个值的平方
     * @tparam T 数值类型
     * @param v 输入值
     * @return v 的平方（v * v）
     */
    template <typename T>
    GEXPORT G_HOST_DEVICE inline constexpr T Sqr(T v) {
        return v * v;
    }

    // Floating-point Inline Functions
    /**
     * @brief 判断浮点数是否为 NaN
     * @tparam T 浮点类型（仅当 T 为浮点类型时启用）
     * @param v 待判断的浮点值
     * @return true 表示 v 是 NaN，否则 false
     */
    template <typename T>
    GEXPORT G_HOST_DEVICE inline typename std::enable_if_t<std::is_floating_point_v<T>, bool> IsNaN(T v)
    {
        return std::isnan(v);
    }

    /**
     * @brief 判断整数是否为 NaN（整数恒不为 NaN）
     * @tparam T 整数类型（仅当 T 为整数类型时启用）
     * @param v 待判断的整数值（未使用）
     * @return 恒为 false
     */
    template <typename T>
    GEXPORT G_HOST_DEVICE inline typename std::enable_if_t<std::is_integral_v<T>, bool> IsNaN(T v)
    {
        return false;
    }

    /**
     * @brief 判断浮点数是否为无穷大
     * @tparam T 浮点类型（仅当 T 为浮点类型时启用）
     * @param v 待判断的浮点值
     * @return true 表示 v 是 +inf 或 -inf，否则 false
     */
    template <typename T>
    GEXPORT G_HOST_DEVICE inline typename std::enable_if_t<std::is_floating_point_v<T>, bool>IsInf(T v)
    {
        return std::isinf(v);
    }

    /**
     * @brief 判断整数是否为无穷大（整数恒不为无穷大）
     * @tparam T 整数类型（仅当 T 为整数类型时启用）
     * @param v 待判断的整数值（未使用）
     * @return 恒为 false
     */
    template <typename T>
    GEXPORT G_HOST_DEVICE inline typename std::enable_if_t<std::is_integral_v<T>, bool> IsInf(T v)
    {
        return false;
    }

    /**
     * @brief 判断浮点数是否为有限值（非 NaN、非无穷大）
     * @tparam T 浮点类型（仅当 T 为浮点类型时启用）
     * @param v 待判断的浮点值
     * @return true 表示 v 是有限值，否则 false
     */
    template <typename T>
    GEXPORT G_HOST_DEVICE inline typename std::enable_if_t<std::is_floating_point_v<T>, bool>
    IsFinite(T v)
    {
        return std::isfinite(v);
    }

    /**
     * @brief 判断整数是否为有限值（整数恒为有限值）
     * @tparam T 整数类型（仅当 T 为整数类型时启用）
     * @param v 待判断的整数值（未使用）
     * @return 恒为 true
     */
    template <typename T>
    GEXPORT G_HOST_DEVICE inline typename std::enable_if_t<std::is_integral_v<T>, bool> IsFinite(T v)
    {
        return true;
    }

    /**
     * @brief 递归展开的终止重载：无更多参数时不做任何操作
     * @tparam N 矩阵维度
     * @param m 目标矩阵（未使用）
     * @param i 当前行（未使用）
     * @param j 当前列（未使用）
     */
    template <int N>
    GEXPORT G_HOST_DEVICE inline void Init(GFloat m[N][N], int i, int j) {}

    /**
     * @brief 按行优先顺序，用可变参数逐个填充 N×N 矩阵的元素
     * @tparam N 矩阵维度
     * @tparam Args 剩余参数类型包
     * @param m 目标矩阵
     * @param i 当前行索引
     * @param j 当前列索引
     * @param v 当前要写入的元素值
     * @param args 剩余待写入的元素值
     */
    template <int N, typename... Args>
    GEXPORT G_HOST_DEVICE inline void Init(GFloat m[N][N], int i, int j, GFloat v, Args... args) {
        m[i][j] = v;
        if (++j == N) {
            ++i;
            j = 0;
        }
        Init<N>(m, i, j, args...);
    }

    /**
     * @brief 递归展开的终止重载：对角线填充完毕时不做任何操作
     * @tparam N 矩阵维度
     * @param m 目标矩阵（未使用）
     * @param i 当前对角线索引（未使用）
     */
    template <int N>
    GEXPORT G_HOST_DEVICE inline void InitDiag(GFloat m[N][N], int i) {}

    /**
     * @brief 用可变参数逐个填充 N×N 矩阵的对角线元素
     * @tparam N 矩阵维度
     * @tparam Args 剩余参数类型包
     * @param m 目标矩阵
     * @param i 当前对角线索引
     * @param v 当前要写入对角线元素的值
     * @param args 剩余待写入的对角线元素值
     */
    template <int N, typename... Args>
    GEXPORT G_HOST_DEVICE inline void InitDiag(GFloat m[N][N], int i, GFloat v, Args... args) {
        m[i][i] = v;
        InitDiag<N>(m, i + 1, args...);
    }

    template <typename T, typename U, typename V>
    GEXPORT G_HOST_DEVICE inline constexpr T Clamp(T val, U low, V high) {
        if (val < low)
            return T(low);
        else if (val > high)
            return T(high);
        else
            return val;
    }

    GEXPORT G_HOST_DEVICE inline GFloat SafeSqrt(GFloat x) {
        return std::sqrt(fmaxf(0.f, x));
    }
    
    GEXPORT G_HOST_DEVICE inline GFloat Lerp(GFloat x, GFloat a, GFloat b) {
        return (1 - x) * a + x * b;
    }

    template <typename Predicate>
    GEXPORT G_HOST_DEVICE inline size_t FindInterval(size_t sz, const Predicate& pred) {
        using ssize_t = std::make_signed_t<size_t>;
        ssize_t size = (ssize_t)sz - 2, first = 1;
        while (size > 0) {
            // Evaluate predicate at midpoint and update _first_ and _size_
            size_t half = (size_t)size >> 1, middle = first + half;
            bool predResult = pred(middle);
            first = predResult ? middle + 1 : first;
            size = predResult ? size - (half + 1) : half;
        }
        return (size_t)Clamp((ssize_t)first - 1, 0, sz - 2);
    }
}