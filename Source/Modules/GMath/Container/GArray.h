#pragma once

#include <initializer_list>
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>

namespace GMath
{
    template <typename T, int N>
    class GEXPORT GArray {
    public:
        using value_type = T;
        using iterator = value_type*;
        using const_iterator = const value_type*;
        using size_t = std::size_t;

        G_HOST_DEVICE GArray() = default;
        G_HOST_DEVICE GArray(std::initializer_list<T> v) {
            size_t i = 0;
            for (const T& val : v)
                values[i++] = val;
        }

        G_HOST_DEVICE void fill(const T& v) {
            for (int i = 0; i < N; ++i)
                values[i] = v;
        }


        G_HOST_DEVICE bool operator==(const GArray<T, N>& a) const {
            for (int i = 0; i < N; ++i)
                if (values[i] != a.values[i])
                    return false;
            return true;
        }

        G_HOST_DEVICE bool operator!=(const GArray<T, N>& a) const { return !(*this == a); }

        G_HOST_DEVICE iterator begin() { return values; }

        G_HOST_DEVICE iterator end() { return values + N; }

        G_HOST_DEVICE const_iterator begin() const { return values; }

        G_HOST_DEVICE const_iterator end() const { return values + N; }

        G_HOST_DEVICE size_t size() const { return N; }

        G_HOST_DEVICE T& operator[](size_t i) { return values[i]; }

        G_HOST_DEVICE const T& operator[](size_t i) const { return values[i]; }

        G_HOST_DEVICE T* data() { return values; }

        G_HOST_DEVICE const T* data() const { return values; }
    private:
        T values[N] = {};
    };
}