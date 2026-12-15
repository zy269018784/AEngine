#pragma once
#include <GMath/Types/BasicTypes.h>

namespace GMath
{
	template <typename T>
	class GVector2;
	template <typename T>
	class GVector3;
	template <typename T>
	class GPoint2;
	template <typename T>
	class GPoint3;
	template <typename T>
	class GBounds2;
	template <typename T>
	class GBounds3;
	template <typename T>
	class GNormal2;
	template <typename T>
	class GNormal3;
	using GPoint2f  = GPoint2<GFloat>;
	using GPoint2i  = GPoint2<GInt32>;
	using GPoint2u  = GPoint2<GUInt32>;
	using GPoint3f  = GPoint3<GFloat>;
	using GPoint3i  = GPoint3<GInt32>;
	using GPoint3u  = GPoint3<GUInt32>;
	using GVector2f = GVector2<GFloat>;
	using GVector2i = GVector2<GInt32>;
	using GVector2u = GVector2<GUInt32>;
	using GVector3f = GVector3<GFloat>;
	using GVector3i = GVector3<GInt32>;
	using GVector3u = GVector3<GUInt32>;
	using GBounds2f = GBounds2<GFloat>;
	using GBounds2i = GBounds2<GInt32>;
	using GBounds3f = GBounds3<GFloat>;
	using GBounds3i = GBounds3<GInt32>;
	using GNormal2f = GNormal2<GFloat>;
	using GNormal2i = GNormal2<GInt32>;
	using GNormal3f = GNormal3<GFloat>;
	using GNormal3i = GNormal3<GInt32>;

	#define Pi		3.14159265358979323846f
	#define InvPi	0.31830988618379067154f
	#define Inv2Pi	0.15915494309189533577f
	#define Inv4Pi	0.07957747154594766788f
	#define PiOver2 1.57079632679489661923f
	#define PiOver4 0.78539816339744830961f
	#define Sqrt2	1.41421356237309504880f
	#define Infinity std::numeric_limits<GFloat>::infinity()
}