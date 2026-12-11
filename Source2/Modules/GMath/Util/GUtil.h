#pragma once
#include <GMath/Types/BasicTypes.h>
#include <GMath/Types/GTypeDeclaration.h>
#include <GCore/GHostDevice.h>
#include <algorithm>
#include <cmath>
namespace GMath {
	template <typename T>
	 G_HOST_DEVICE inline void Swap(T& a, T& b) {
		T tmp = std::move(a);
		a = std::move(b);
		b = std::move(tmp);
	}

	template <typename T>
	 G_HOST_DEVICE inline T Mod(T a, T b) {
		T result = a - b * (a / b);
		return (T)((result < 0) ? result + b : result);
	}

	template <template <typename> class Child, typename T>
	typename std::enable_if <!std::is_same<Child<T>, T>::value, Child<T> > ::type
	G_HOST_DEVICE inline  Mod(Child<T> a, T b) {
		return { fmodf(a.x, b), fmodf(a.y, b), fmodf(a.z, b) };
	}

	template <template <typename> class Child, typename T>
	 G_HOST_DEVICE inline Child<T> Mod(Child<T> a, Child<T> b) {
		return { fmodf(a.x, b.x), fmodf(a.y, b.y), fmodf(a.z, b.z) };
	}

	template <typename T, typename U, typename V>
	G_HOST_DEVICE inline constexpr T Clamp(T val, U low, V high) {
		if (val < low)
			return T(low);
		else if (val > high)
			return T(high);
		else
			return val;
	}

	template <typename T>
	 G_HOST_DEVICE inline T Mix(T a, T b, T s) {
		T result = (1.f - s) * a + s * b;
		return result;
	}


	 G_HOST_DEVICE inline GFloat SinXOverX(GFloat x) {
		if (1 + x * x == 1)
			return 1;
		return std::sin(x) / x;
	}

	 G_HOST_DEVICE inline GFloat Sinc(GFloat x) {
		return SinXOverX(Pi * x);
	}

	 G_HOST_DEVICE inline GFloat WindowedSinc(GFloat x, GFloat radius, GFloat tau) {
		if (std::abs(x) > radius)
			return 0;
		return Sinc(x) * Sinc(x / tau);
	}

	//template <typename Ta, typename Tb, typename Tc, typename Td>
	//CPU_GPU G_HOST_DEVICE inline auto DifferenceOfProducts(Ta a, Tb b, Tc c, Td d) {
	//	auto cd = c * d;
	//	auto differenceOfProducts = FMA(a, b, -cd);
	//	auto error = FMA(-c, d, cd);
	//	return differenceOfProducts + error;
	//}

	template <typename T>
	struct complex {
	    complex(T re) : re(re), im(0) {}
	    complex(T re, T im) : re(re), im(im) {}

	    complex operator-() const { return {-re, -im}; }

	    complex operator+(complex z) const { return {re + z.re, im + z.im}; }

	    complex operator-(complex z) const { return {re - z.re, im - z.im}; }

	    complex operator*(complex z) const {
	        return {re * z.re - im * z.im, re * z.im + im * z.re};
	    }

	    complex operator/(complex z) const {
	        T scale = 1 / (z.re * z.re + z.im * z.im);
	        return {scale * (re * z.re + im * z.im), scale * (im * z.re - re * z.im)};
	    }

	    friend complex operator+(T value, complex z) {
	        return complex(value) + z;
	    }

	    friend complex operator-(T value, complex z) {
	        return complex(value) - z;
	    }

	    friend complex operator*(T value, complex z) {
	        return complex(value) * z;
	    }

	    friend complex operator/(T value, complex z) {
	        return complex(value) / z;
	    }

	    T re, im;
	};

	template <typename T>
	 T real(const complex<T> &z) {
	    return z.re;
	}

	template <typename T>
	 T imag(const complex<T> &z) {
	    return z.im;
	}

	template <typename T>
	 T norm(const complex<T> &z) {
	    return z.re * z.re + z.im * z.im;
	}

	template <typename T>
	 T abs_complex(const complex<T> &z) {
	    return ::sqrtf(norm(z));
	}

	template <typename T>
	 complex<T> sqrt_complex(const complex<T> &z) {
	    T n = abs_complex(z), t1 = ::sqrtf(T(.5) * (n + ::fabsf(z.re))),
	      t2 = T(.5) * z.im / t1;

	    if (n == 0)
	        return 0;

	    if (z.re >= 0)
	        return {t1, t2};
	    else
	        return { ::fabsf(t2), ::copysignf(t1, z.im)};
	}

}
