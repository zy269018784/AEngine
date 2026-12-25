#pragma once
#include <GCore/Allocator/GMemoryResource.h>
#include <GCore/GExport.h>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace GCore {
    GEXPORT GMemoryResource* new_delete_resource() noexcept;

    class GEXPORT GPolymorphicAllocator {
    public:
        using value_type = std::byte;

        GPolymorphicAllocator() noexcept {
            memoryResource = new_delete_resource();
        }

        GPolymorphicAllocator(GMemoryResource* r) : memoryResource(r) {
        }

        GPolymorphicAllocator(const GPolymorphicAllocator& other) noexcept
            : memoryResource(other.resource()) { }


        ~GPolymorphicAllocator()
        {
            delete memoryResource;
        }
        GPolymorphicAllocator& operator=(const GPolymorphicAllocator& rhs) = delete;

        long long count() const {
            return resource()->count();
        }

        [[nodiscard]] value_type* allocate(size_t n) {
            return static_cast<value_type*>(resource()->allocate(n * sizeof(value_type), alignof(value_type)));
        }

        void deallocate(value_type* p, size_t n) {
            resource()->deallocate(p, n);
        }

        void* allocate_bytes(size_t nbytes, size_t alignment = alignof(max_align_t)) {
            return resource()->allocate(nbytes, alignment);
        }

        void deallocate_bytes(void* p, size_t nbytes,
            size_t alignment = alignof(std::max_align_t)) {
            return resource()->deallocate(p, nbytes, alignment);
        }

        template <class T>
        T* allocate_object(size_t n = 1) {
            return static_cast<T*>(allocate_bytes(n * sizeof(T), alignof(T)));
        }

        template <class T>
        void deallocate_object(T* p, size_t n = 1) {
            deallocate_bytes(p, n * sizeof(T), alignof(T));
        }

        template <class T, class... Args>
        T* new_object(Args &&...args) {
            // NOTE: this doesn't handle constructors that throw exceptions...
            T* p = allocate_object<T>();
            construct(p, std::forward<Args>(args)...);
            return p;
        }

        template <class T>
        void delete_object(T* p) {
            destroy(p);
            deallocate_object(p);
        }

        template <class T, class... Args>
        void construct(T* p, Args &&...args) {
            ::new ((void*)p) T(std::forward<Args>(args)...);
        }

        template <class T>
        void destroy(T* p) {
            p->~T();
        }

        template <class T>
        void memset(T* p, int value, size_t count) {
            resource()->memset(p, value, count);
        }

        GMemoryResource* resource() const { return memoryResource; }
    private:
        GMemoryResource* memoryResource;
    };

    inline bool operator==(const GPolymorphicAllocator& a,
        const GPolymorphicAllocator& b) noexcept {
        return a.resource() == b.resource();
    }

    inline bool operator!=(const GPolymorphicAllocator& a,
        const GPolymorphicAllocator& b) noexcept {
        return !(a == b);
    }

    using GAllocator = GPolymorphicAllocator;
}
