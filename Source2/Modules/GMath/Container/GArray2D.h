#pragma once
#include <GCore/GHostDevice.h>
#include <GMath/Container/GSpan.h>
#include <GCore/Allocator/GPolymorphicAllocator.h>
#include <GMath/Types/GBounds2.h>
#include <GMath/Types/GPoint2.h>
#include <GMath/Types/BasicTypes.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <initializer_list>
using namespace GCore;
namespace GMath {

    // GArray2D Definition
    template <typename T>
    class GEXPORT GArray2D {
    public:
        // GArray2D Type Definitions
        using value_type = T;
        using iterator = value_type*;
        using const_iterator = const value_type*;
        using allocator_type = GPolymorphicAllocator;

        // GArray2D Public Methods
        GArray2D(allocator_type allocator = {}) : GArray2D({ {0, 0}, {0, 0} }, allocator) {}

        GArray2D(GBounds2i extent, GAllocator allocator = {})
            : extent(extent), allocator(allocator) {
            int n = extent.Area();
            values = allocator.allocate_object<T>(n);
            for (int i = 0; i < n; ++i)
                allocator.construct(values + i);
        }

        GArray2D(GBounds2i extent, T def, allocator_type allocator = {})
            : GArray2D(extent, allocator) {
            std::fill(begin(), end(), def);
        }
        template <typename InputIt,
            typename = typename std::enable_if_t<
            !std::is_integral_v<InputIt>&&
            std::is_base_of<
            std::input_iterator_tag,
            typename std::iterator_traits<InputIt>::iterator_category>::value>>
            GArray2D(InputIt first, InputIt last, int nx, int ny, allocator_type allocator = {})
            : GArray2D({ {0, 0}, {nx, ny} }, allocator) {
            std::copy(first, last, begin());
        }
        GArray2D(int nx, int ny, allocator_type allocator = {})
            : GArray2D({ {0, 0}, {nx, ny} }, allocator) {}
        GArray2D(int nx, int ny, T def, allocator_type allocator = {})
            : GArray2D({ {0, 0}, {nx, ny} }, def, allocator) {}
        GArray2D(const GArray2D& a, allocator_type allocator = {})
            : GArray2D(a.begin(), a.end(), a.XSize(), a.YSize(), allocator) {}

        ~GArray2D() {
            int n = extent.Area();
            for (int i = 0; i < n; ++i)
                allocator.destroy(values + i);
            allocator.deallocate_object(values, n);
        }

        GArray2D(GArray2D&& a, allocator_type allocator = {})
            : extent(a.extent), allocator(allocator) {
            if (allocator == a.allocator) {
                values = a.values;
                a.extent = GBounds2i({ 0, 0 }, { 0, 0 });
                a.values = nullptr;
            }
            else {
                values = allocator.allocate_object<T>(extent.Area());
                std::copy(a.begin(), a.end(), begin());
            }
        }
        GArray2D& operator=(const GArray2D& a) = delete;

        GArray2D& operator=(GArray2D&& other) {
            if (allocator == other.allocator) {
                Swap(extent, other.extent);
                Swap(values, other.values);
            }
            else if (extent == other.extent) {
                int n = extent.Area();
                for (int i = 0; i < n; ++i) {
                    allocator.destroy(values + i);
                    allocator.construct(values + i, other.values[i]);
                }
                extent = other.extent;
            }
            else {
                int n = extent.Area();
                for (int i = 0; i < n; ++i)
                    allocator.destroy(values + i);
                allocator.deallocate_object(values, n);

                int no = other.extent.Area();
                values = allocator.allocate_object<T>(no);
                for (int i = 0; i < no; ++i)
                    allocator.construct(values + i, other.values[i]);
            }
            return *this;
        }

        G_HOST_DEVICE
            T& operator[](GPoint2i p) {
            //DCHECK(InsideExclusive(p, extent));
            p.x -= extent.pMin.x;
            p.y -= extent.pMin.y;
            return values[p.x + (extent.pMax.x - extent.pMin.x) * p.y];
        }
        G_HOST_DEVICE T& operator()(int x, int y) { return (*this)[{x, y}]; }

        G_HOST_DEVICE
            const T& operator()(int x, int y) const { return (*this)[{x, y}]; }
        G_HOST_DEVICE
            const T& operator[](GPoint2i p) const {
            //DCHECK(InsideExclusive(p, extent));
            p.x -= extent.pMin.x;
            p.y -= extent.pMin.y;
            return values[p.x + (extent.pMax.x - extent.pMin.x) * p.y];
        }

        G_HOST_DEVICE
            int size() const { return extent.Area(); }
        G_HOST_DEVICE
            int XSize() const { return extent.pMax.x - extent.pMin.x; }
        G_HOST_DEVICE
            int YSize() const { return extent.pMax.y - extent.pMin.y; }

        G_HOST_DEVICE
            iterator begin() { return values; }
        G_HOST_DEVICE
            iterator end() { return begin() + size(); }

        G_HOST_DEVICE
            const_iterator begin() const { return values; }
        G_HOST_DEVICE
            const_iterator end() const { return begin() + size(); }

        G_HOST_DEVICE
            operator GSpan<T>() { return GSpan<T>(values, size()); }
        G_HOST_DEVICE
            operator GSpan<const T>() const { return GSpan<const T>(values, size()); }

        //std::string ToString() const {
        //    std::string s = StringPrintf("[ GArray2D extent: %s values: [", extent);
        //    for (int y = extent.pMin.y; y < extent.pMax.y; ++y) {
        //        s += " [ ";
        //        for (int x = extent.pMin.x; x < extent.pMax.x; ++x) {
        //            T value = (*this)(x, y);
        //            s += StringPrintf("%s, ", value);
        //        }
        //        s += "], ";
        //    }
        //    s += " ] ]";
        //    return s;
        //}

    private:
        // GArray2D Private Members
        GBounds2i extent;
        GAllocator allocator;
        T* values;
    };

}