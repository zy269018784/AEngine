#pragma once
#include <GCore/GHostDevice.h>
#include <GCore/GExport.h>
#include <type_traits>
#include <vector>

namespace GMath {

    namespace span_internal {

        // Wrappers for access to container data pointers.
        template <typename C>
        G_HOST_DEVICE inline constexpr auto GetDataImpl(C& c, char) noexcept
            -> decltype(c.data()) {
            return c.data();
        }

        template <typename C>
        G_HOST_DEVICE inline constexpr auto GetData(C& c) noexcept -> decltype(GetDataImpl(c, 0)) {
            return GetDataImpl(c, 0);
        }

        // Detection idioms for size() and data().
        template <typename C>
        using HasSize =
            std::is_integral<typename std::decay_t<decltype(std::declval<C&>().size())>>;

        // We want to enable conversion from vector<T*> to span<const T* const> but
        // disable conversion from vector<Derived> to span<Base>. Here we use
        // the fact that U** is convertible to Q* const* if and only if Q is the same
        // type or a more cv-qualified version of U.  We also decay the result type of
        // data() to avoid problems with classes which have a member function data()
        // which returns a reference.
        template <typename T, typename C>
        using HasData =
            std::is_convertible<typename std::decay_t<decltype(GetData(std::declval<C&>()))>*,
            T* const*>;

    }  // namespace span_internal


    //inline constexpr std::size_t dynamic_extent = -1;
    constexpr std::size_t dynamic_extent = -1;

    // GSpan implementation partially based on absl::GSpan from Google's Abseil library.
    template <typename T>
    class GEXPORT GSpan {
    public:
        // Used to determine whether a GSpan can be constructed from a container of
        // type C.
        template <typename C>
        using EnableIfConvertibleFrom =
            typename std::enable_if_t<span_internal::HasData<T, C>::value&&
            span_internal::HasSize<C>::value>;

        // Used to SFINAE-enable a function when the slice elements are const.
        template <typename U>
        using EnableIfConstView = typename std::enable_if_t<std::is_const_v<T>, U>;

        // Used to SFINAE-enable a function when the slice elements are mutable.
        template <typename U>
        using EnableIfMutableView = typename std::enable_if_t<!std::is_const_v<T>, U>;

        using value_type = std::remove_cv_t<T>;
        using iterator = T*;
        using const_iterator = const T*;

        G_HOST_DEVICE GSpan() : ptr(nullptr), n(0) {}

        G_HOST_DEVICE GSpan(T* ptr, size_t n) : ptr(ptr), n(n) {}

        //G_HOST_DEVICE GSpan(const T* p, size_t c) : ptr(p), n(c) {}

        template <size_t N>
        G_HOST_DEVICE GSpan(T(&a)[N]) : GSpan(a, N) {}

        //G_HOST_DEVICE GSpan(std::initializer_list<value_type> v) : GSpan(v.begin(), v.size()) {}

        // Explicit reference constructor for a mutable `GSpan<T>` type. Can be
        // replaced with MakeSpan() to infer the type parameter.
        template <typename V, typename X = EnableIfConvertibleFrom<V>, typename Y = EnableIfMutableView<V>>
        G_HOST_DEVICE explicit GSpan(V& v) noexcept : GSpan(v.data(), v.size()) {}

        // Hack: explicit constructors for std::vector to work around warnings
        // about calling a host function (e.g. vector::size()) form a
        // host+device function (the regular GSpan constructor.)
        template <typename V>
        GSpan(std::vector<V>& v) noexcept : GSpan(v.data(), v.size()) {}

        template <typename V>
        GSpan(const std::vector<V>& v) noexcept : GSpan(v.data(), v.size()) {}

        // Implicit reference constructor for a read-only `GSpan<const T>` type
        template <typename V, typename X = EnableIfConvertibleFrom<V>, typename Y = EnableIfConstView<V>>
        G_HOST_DEVICE constexpr GSpan(const V& v) noexcept : GSpan(v.data(), v.size()) {}


        G_HOST_DEVICE iterator begin() { return ptr; }

        G_HOST_DEVICE iterator end() { return ptr + n; }

        G_HOST_DEVICE const_iterator begin() const { return ptr; }

        G_HOST_DEVICE const_iterator end() const { return ptr + n; }


        G_HOST_DEVICE T& operator[](size_t i) {
            //DCHECK_LT(i, size());
            return ptr[i];
        }

        G_HOST_DEVICE const T& operator[](size_t i) const {
            //DCHECK_LT(i, size());
            return ptr[i];
        }

        G_HOST_DEVICE size_t size() const { return n; };

        G_HOST_DEVICE bool empty() const { return size() == 0; }

        G_HOST_DEVICE T* data() { return ptr; }

        G_HOST_DEVICE const T* data() const { return ptr; }

        G_HOST_DEVICE T front() const { return ptr[0]; }

        G_HOST_DEVICE T back() const { return ptr[n - 1]; }

        G_HOST_DEVICE void remove_prefix(size_t count) {
            ptr += count;
            n -= count;
        }

        G_HOST_DEVICE void remove_suffix(size_t count) {
            n -= count;
        }

        G_HOST_DEVICE GSpan subspan(size_t pos, size_t count = GMath::dynamic_extent) {
            size_t np = count < (size() - pos) ? count : (size() - pos);
            return GSpan(ptr + pos, np);
        }

    private:
        T* ptr;
        size_t n;
    };

    template <int &...ExplicitArgumentBarrier, typename T>
    G_HOST_DEVICE inline constexpr GSpan<T> MakeSpan(T* ptr, size_t size) noexcept {
        return GSpan<T>(ptr, size);
    }
}