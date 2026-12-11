#pragma once
#include <GMath/Types/BasicTypes.h>
#include <GMath/Types/GFloat.h>
#include <type_traits>

namespace GMath {
    // GCompensatedFloat Definition
    struct GCompensatedFloat {
    public:
        // GCompensatedFloat Public Methods
        GCompensatedFloat(GFloat v, GFloat err = 0) : v(v), err(err) {}
        
        explicit operator float() const { return v + err; }
        
        explicit operator double() const { return double(v) + double(err); }

        GFloat v, err;
    };

    inline GCompensatedFloat TwoProd(GFloat a, GFloat b) {
        GFloat ab = a * b;
        return { ab, FMA(a, b, -ab) };
    }

    inline GCompensatedFloat TwoSum(GFloat a, GFloat b) {
        GFloat s = a + b, delta = s - a;
        return { s, (a - (s - delta)) + (b - delta) };
    }
    namespace internal {
        // InnerProduct Helper Functions
        template <typename GFloat>
        inline GCompensatedFloat InnerProduct(GFloat a, GFloat b) {
            return TwoProd(a, b);
        }

        // Accurate dot products with FMA: Graillat et al.,
        // http://rnc7.loria.fr/louvet_poster.pdf
        //
        // Accurate summation, dot product and polynomial evaluation in complex
        // floating point arithmetic, Graillat and Menissier-Morain.
        template <typename GFloat, typename... T>
        inline GCompensatedFloat InnerProduct(GFloat a, GFloat b, T... terms) {
            GCompensatedFloat ab = TwoProd(a, b);
            GCompensatedFloat tp = InnerProduct(terms...);
            GCompensatedFloat sum = TwoSum(ab.v, tp.v);
            return { sum.v, ab.err + (tp.err + sum.err) };
        }
    }
    template <typename... T>
    inline std::enable_if_t<std::conjunction_v<std::is_arithmetic<T>...>, GFloat>
        InnerProduct(T... terms) {
        GCompensatedFloat ip = internal::InnerProduct(terms...);
        return GFloat(ip);
    }
}