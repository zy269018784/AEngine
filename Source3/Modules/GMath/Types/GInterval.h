#pragma once
#include <GCore/GExport.h>
#include <GCore/GHostDevice.h>
#include <GMath/Utils/Util.h>
#include <GMath/Types/GFloat.h>
#include <cmath>

namespace GMath {
    //  GInterval Definition
    class GEXPORT GInterval {
    public:
        //  GInterval Public Methods
        GInterval() = default;
        G_HOST_DEVICE explicit  GInterval( GFloat v) : low(v), high(v) {}
        
        G_HOST_DEVICE constexpr  GInterval( GFloat low,  GFloat high)
            : low(std::min(low, high)), high(std::max(low, high)) {}

         
       G_HOST_DEVICE static  GInterval FromValueAndError( GFloat v,  GFloat err) {
            GInterval i;
            if (err == 0)
                i.low = i.high = v;
            else {
                i.low = SubRoundDown(v, err);
                i.high = AddRoundUp(v, err);
            }
            return i;
        }

        G_HOST_DEVICE GInterval& operator=( GFloat v) {
            low = high = v;
            return *this;
        }

        G_HOST_DEVICE GFloat UpperBound() const { return high; }

        G_HOST_DEVICE GFloat LowerBound() const { return low; }

        G_HOST_DEVICE GFloat Midpoint() const { return (low + high) / 2; }

        G_HOST_DEVICE GFloat Width() const { return high - low; }

     
        G_HOST_DEVICE GFloat operator[](int i) const
        {
            return (i == 0) ? low : high;
        }
        
        G_HOST_DEVICE explicit operator  GFloat() const { return Midpoint(); }
        
        G_HOST_DEVICE bool Exactly( GFloat v) const { return low == v && high == v; }
        
        G_HOST_DEVICE bool operator==( GFloat v) const { return Exactly(v); }
        
        G_HOST_DEVICE GInterval operator-() const { return { -high, -low }; }
        
        G_HOST_DEVICE GInterval operator+( GInterval i) const
        {
            return { AddRoundDown(low, i.low), AddRoundUp(high, i.high) };
        }

         
        G_HOST_DEVICE GInterval operator-( GInterval i) const
        {
            return { SubRoundDown(low, i.high), SubRoundUp(high, i.low) };
        }

         
        G_HOST_DEVICE GInterval operator*( GInterval i) const
        {
             GFloat lp[4] = { MulRoundDown(low, i.low), MulRoundDown(high, i.low),
                           MulRoundDown(low, i.high), MulRoundDown(high, i.high) };
             GFloat hp[4] = { MulRoundUp(low, i.low), MulRoundUp(high, i.low),
                           MulRoundUp(low, i.high), MulRoundUp(high, i.high) };
            return { std::min({lp[0], lp[1], lp[2], lp[3]}),
                    std::max({hp[0], hp[1], hp[2], hp[3]}) };
        }

        G_HOST_DEVICE GInterval operator/( GInterval i) const;

        G_HOST_DEVICE bool operator==( GInterval i) const {
            return low == i.low && high == i.high;
        }

         
        G_HOST_DEVICE bool operator!=(float f) const { return f < low || f > high; }

        // std::string ToString() const;

        G_HOST_DEVICE GInterval& operator+=( GInterval i) {
            *this =  GInterval(*this + i);
            return *this;
        }

        G_HOST_DEVICE GInterval& operator-=( GInterval i) {
            *this =  GInterval(*this - i);
            return *this;
        }
        
        G_HOST_DEVICE GInterval& operator*=( GInterval i)
        {
            *this =  GInterval(*this * i);
            return *this;
        }
        
         G_HOST_DEVICE GInterval& operator/=( GInterval i)
        {
            *this =  GInterval(*this / i);
            return *this;
        }
         
        G_HOST_DEVICE GInterval& operator+=( GFloat f) { return *this +=  GInterval(f); }

        G_HOST_DEVICE GInterval& operator-=( GFloat f) { return *this -=  GInterval(f); }
         
        G_HOST_DEVICE GInterval& operator*=( GFloat f) {
            if (f > 0)
                *this =  GInterval(MulRoundDown(f, low), MulRoundUp(f, high));
            else
                *this =  GInterval(MulRoundDown(f, high), MulRoundUp(f, low));
            return *this;
        }
         
        G_HOST_DEVICE GInterval& operator/=( GFloat f) {
            if (f > 0)
                *this =  GInterval(DivRoundDown(low, f), DivRoundUp(high, f));
            else
                *this =  GInterval(DivRoundDown(high, f), DivRoundUp(low, f));
            return *this;
        }

        G_HOST_DEVICE bool operator!=(GInterval i) const {
            return low != i.low || high != i.high;
        }


    private:
         GFloat low, high;
    };

    G_HOST_DEVICE inline bool InRange(GFloat v,  GInterval i) {
        return v >= i.LowerBound() && v <= i.UpperBound();
    }

    inline  GInterval  GInterval::operator/( GInterval i) const
    {
        if (InRange(0, i))
            // The interval we're dividing by straddles zero, so just
            // return an interval of everything.
            return  GInterval(-Infinity, Infinity);

         GFloat lowQuot[4] = { DivRoundDown(low, i.low), DivRoundDown(high, i.low),
                            DivRoundDown(low, i.high), DivRoundDown(high, i.high) };
         GFloat highQuot[4] = { DivRoundUp(low, i.low), DivRoundUp(high, i.low),
                             DivRoundUp(low, i.high), DivRoundUp(high, i.high) };
        return { std::min({lowQuot[0], lowQuot[1], lowQuot[2], lowQuot[3]}),
                std::max({highQuot[0], highQuot[1], highQuot[2], highQuot[3]}) };
    }

      inline  GInterval Sin( GInterval i) {
        //CHECK_GE(i.LowerBound(), -1e-16);
        //CHECK_LE(i.UpperBound(), 2.0001 * Pi);
         GFloat low = std::sin(std::max< GFloat>(0, i.LowerBound()));
         GFloat high = std::sin(i.UpperBound());
        if (low > high)
            Swap(low, high);
        low = std::max< GFloat>(-1, NextFloatDown(low));
        high = std::min< GFloat>(1, NextFloatUp(high));
        if (InRange(Pi / 2, i))
            high = 1;
        if (InRange((3.f / 2.f) * Pi, i))
            low = -1;

        return  GInterval(low, high);
    }

      inline  GInterval Cos( GInterval i) {
        //CHECK_GE(i.LowerBound(), -1e-16);
        //CHECK_LE(i.UpperBound(), 2.0001 * Pi);
         GFloat low = std::cos(std::max< GFloat>(0, i.LowerBound()));
         GFloat high = std::cos(i.UpperBound());
        if (low > high)
            Swap(low, high);
        low = std::max< GFloat>(-1, NextFloatDown(low));
        high = std::min< GFloat>(1, NextFloatUp(high));
        if (InRange(Pi, i))
            low = -1;

        return  GInterval(low, high);
    }


      inline  GInterval operator+( GFloat f,  GInterval i) {
        return  GInterval(f) + i;
    }

      inline  GInterval operator-( GFloat f,  GInterval i) {
        return  GInterval(f) - i;
    }

      inline  GInterval operator*( GFloat f,  GInterval i) {
        if (f > 0)
            return  GInterval(MulRoundDown(f, i.LowerBound()), MulRoundUp(f, i.UpperBound()));
        else
            return  GInterval(MulRoundDown(f, i.UpperBound()), MulRoundUp(f, i.LowerBound()));
    }

      inline  GInterval operator/( GFloat f,  GInterval i) {
        if (InRange(0, i))
            // The interval we're dividing by straddles zero, so just
            // return an interval of everything.
            return  GInterval(-Infinity, Infinity);

        if (f > 0)
            return  GInterval(DivRoundDown(f, i.UpperBound()), DivRoundUp(f, i.LowerBound()));
        else
            return  GInterval(DivRoundDown(f, i.LowerBound()), DivRoundUp(f, i.UpperBound()));
    }

      inline  GInterval operator+( GInterval i,  GFloat f) {
        return i +  GInterval(f);
    }

      inline  GInterval operator-( GInterval i,  GFloat f) {
        return i -  GInterval(f);
    }

      inline  GInterval operator*( GInterval i,  GFloat f) {
        if (f > 0)
            return  GInterval(MulRoundDown(f, i.LowerBound()), MulRoundUp(f, i.UpperBound()));
        else
            return  GInterval(MulRoundDown(f, i.UpperBound()), MulRoundUp(f, i.LowerBound()));
    }

      inline  GInterval operator/( GInterval i,  GFloat f) {
        if (f == 0)
            return  GInterval(-Infinity, Infinity);

        if (f > 0)
            return  GInterval(DivRoundDown(i.LowerBound(), f), DivRoundUp(i.UpperBound(), f));
        else
            return  GInterval(DivRoundDown(i.UpperBound(), f), DivRoundUp(i.LowerBound(), f));
    }

    G_HOST_DEVICE inline GBool IsNaN(const GInterval& i) {
        return IsNaN(i.LowerBound()) || IsNaN(i.UpperBound());
    }


    //  inline  GInterval Sqr( GInterval i) {
    //     GFloat alow = std::abs(i.LowerBound()), ahigh = std::abs(i.UpperBound());
    //    if (alow > ahigh)
    //        Swap(alow, ahigh);
    //    if (InRange(0, i))
    //        return  GInterval(0, MulRoundUp(ahigh, ahigh));
    //    return  GInterval(MulRoundDown(alow, alow), MulRoundUp(ahigh, ahigh));
    //}
    //
    //  inline  GInterval Sqrt( GInterval i) {
    //    return { SqrtRoundDown(i.LowerBound()), SqrtRoundUp(i.UpperBound()) };
    //}
}