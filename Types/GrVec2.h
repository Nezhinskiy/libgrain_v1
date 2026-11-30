//
//  GrVec2.h
//  GrLib
//
//  Created by Roald Christesen on 30.09.19.
//

/**
 *  @brief 2D Vector.
 *
 *  GrVec2 represents two-dimensional vectors with components for the x and y axes.
 *  This templated class supports various data types and can be used for different numerical representations.
 *  Predefined specialized versions include datatypes u8_t, i32_t, r32_t, and r64_t, named as GrVec2u8, GrVec2i, GrVec2l, GrVec2f, and GrVec2d respectively.
 */

#ifndef __GrVec2_h__
#define __GrVec2_h__

#include "Gr.h"



template <class T> class GrVec2 {

public:
	T mX, mY;
	
public:
	GrVec2() noexcept : mX(0), mY(0) {}
    GrVec2(T x, T y) noexcept : mX(x), mY(y) {}

    GrVec2(const GrVec2<i32_t> &v) noexcept : mX(static_cast<T>(v.mX)), mY(static_cast<T>(v.mY)) {}
    GrVec2(const GrVec2<i64_t> &v) noexcept : mX(static_cast<T>(v.mX)), mY(static_cast<T>(v.mY)) {}
    GrVec2(const GrVec2<r32_t> &v) noexcept : mX(static_cast<T>(v.mX)), mY(static_cast<T>(v.mY)) {}
    GrVec2(const GrVec2<r64_t> &v) noexcept : mX(static_cast<T>(v.mX)), mY(static_cast<T>(v.mY)) {}

    GrVec2(const char *csv) noexcept { setCSV(csv); }
    GrVec2(const NSPoint &p) noexcept : mX(p.x), mY(p.y) {}

    virtual const char *className() const noexcept { return "GrVec2"; }

    
    // Overloading the << operator.
    friend std::ostream& operator << (std::ostream &os, const GrVec2 &v) {
        if (std::is_same<T, i8_t>::value || std::is_same<T, u8_t>::value) {
            // Force to print integer values instead of chars.
            os << static_cast<i32_t>(v.mX) << ", " << static_cast<i32_t>(v.mY);
        }
        else {
            os << v.mX << ", " << v.mY;
        }
        return os;
    }

    // Copy assignment operator.
	GrVec2& operator = (const GrVec2 &v) {
        if (this == &v) return *this;
        mX = v.mX; mY = v.mY; return *this;
    }

    // Template specialization for assigning from GrVec2 of type U to GrVec2 of type T.
    template <typename U>
    GrVec2& operator = (const GrVec2<U> &v);
    
    // Move constructor (default provided by the compiler).
    GrVec2(GrVec2&&) = default;

    // Move assignment operator (default provided by the compiler).
    GrVec2& operator = (GrVec2&&) = default;

    
    GrVec2& operator = (const NSPoint &p) { mX = p.x; mY = p.y; return *this; }

	bool operator == (const GrVec2 &v) const { return mX == v.mX && mY == v.mY; }
	bool operator != (const GrVec2 &v) const { return mX != v.mX || mY != v.mY; }

	GrVec2 operator - () const { return GrVec2(-mX, -mY); }
	
	GrVec2 operator + (const GrVec2 &v) const { return GrVec2(mX + v.mX, mY + v.mY); }
	GrVec2 operator - (const GrVec2 &v) const { return GrVec2(mX - v.mX, mY - v.mY); }
	GrVec2 operator * (const GrVec2 &v) const { return GrVec2(mX * v.mX, mY * v.mY); }
	GrVec2 operator / (const GrVec2 &v) const { return GrVec2(mX / v.mX, mY / v.mY); }

	GrVec2& operator += (const GrVec2 &v) { mX += v.mX; mY += v.mY; return *this; }
	GrVec2& operator -= (const GrVec2 &v) { mX -= v.mX; mY -= v.mY; return *this; }
	GrVec2& operator *= (const GrVec2 &v) { mX *= v.mX; mY *= v.mY; return *this; }
	GrVec2& operator /= (const GrVec2 &v) { mX /= v.mX; mY /= v.mY; return *this; }

	GrVec2 operator * (T s) const { return GrVec2(mX * s, mY * s); }
	GrVec2 operator / (T s) const { return GrVec2(mX / s, mY / s); }
	
	GrVec2& operator *= (T s) { mX *= s; mY *= s; return *this; }
	GrVec2& operator /= (T s) { mX /= s; mY /= s; return *this; }

	
	T x() const noexcept { return mX; }
	T y() const noexcept { return mY; }
	T *data() const noexcept { return (T *)&mX; }
	
	NSPoint nsPoint() const noexcept { return NSMakePoint(mX, mY); }
	CGPoint cgPoint() const noexcept { return CGPointMake(mX, mY); }

	GrVec2 fipped() const noexcept { return GrVec2(-mX, -mY); }
	GrVec2 normalized() const noexcept { GrVec2 result = *this; result.normalize(); return result; }
	r64_t length() const noexcept { return std::sqrt(mX * mX + mY * mY); }
    	
    r64_t distance(const GrVec2 &v) const noexcept {
		T dx = v.mX - mX;
		T dy = v.mY - mY;
		return std::sqrt(dx * dx + dy * dy);
	}

    r64_t distance(const GrVec2 *v) const noexcept {
        if (v) {
            T dx = v->mX - mX;
            T dy = v->mY - mY;
            return std::sqrt(dx * dx + dy * dy);
        }
        else {
            return NAN;
        }
    }

    r64_t angle(const GrVec2 &v) const noexcept {
		return atan2(cross(v), dot(v)) / M_PI * 180.0 + 180.0;
	}
	
	r64_t angle(const GrVec2 &a, const GrVec2 &b) const noexcept {
		GrVec2 va = a - *this;
		GrVec2 vb = b - *this;
		return atan2(va.cross(vb), va.dot(vb)) / M_PI * 180.0;
	}
	
	r64_t sign(const GrVec2 &a, const GrVec2 &b) const noexcept {
		return (mX - b.mX) * (a.mY - b.mY) - (a.mX - b.mX) * (mY - b.mY);
	}

	bool isNumber() const noexcept { return mX == mX && mY == mY; }
	bool isHorizontal() const noexcept { return std::fabs(mX) > std::fabs(mY); }
	bool isVertical() const noexcept { return std::fabs(mY) > std::fabs(mX); }


	void set(T x, T y) noexcept { mX = x; mY = y; }


	void setCSV(const char *csv) noexcept  {
		std::cout << "dummy uni\n";	// TODO: Implement!
	}
	

	void zero() noexcept { mX = mY = 0; }
	void initRight() noexcept { mX = 1; mY = 0; }
	void initLeft() noexcept { mX = -1; mY = 0; }
	void initUp() noexcept { mX = 0; mY = 1; }
	void initDown() noexcept { mX = 0; mY = -1; }

	void clampX(T min, T max) noexcept {
		if (mX < min)
			mX = min;
		else if (mX > max)
			mX = max;
	}

	void clampY(T min, T max) noexcept {
		if (mY < min)
			mY = min;
		else if (mY > max)
			mY = max;
	}
	
	void normalize() noexcept {
		r64_t l = length();
		if (l != 0.0) {
			r64_t s = 1.0 / l;
            mX *= s;
			mY *= s;
		}
	}

	void setLength(r64_t length) noexcept {
		normalize();
		mX *= length;
		mY *= length;
	}

	void truncate(r64_t max) noexcept {
		if (max > 0.0) {
			r64_t l = length();
			if (l > max) {
				mX = mX / l * max;
				mY = mY / l * max;
			}
		}
	}

	void flip() noexcept { mX = -mX; mY = -mY; }
	void flipX() noexcept { mX = -mX; }
	void flipY() noexcept { mY = -mY; }

	void rotate(r64_t deg) noexcept  { rotateRad(deg / 180.0 * M_PI); }
	
	void rotateRad(r64_t rad) noexcept {
		r64_t c = std::cos(rad);
		r64_t s = std::sin(rad);
		r64_t tx = mX * c - mY * s;
		r64_t ty = mX * s + mY * c;
		mX = tx;
		mY = ty;
	}
	
	void rotate(const GrVec2 &pivot, r64_t deg) noexcept {
		mX -= pivot.mX;
		mY -= pivot.mY;
		rotate(deg);
		mX += pivot.mX;
		mY += pivot.mY;
	}


	void ortho() noexcept { T temp = mY; mY = -mX; mX = temp; }

    void translate(const GrVec2 &v) noexcept { mX += v.mX; mY += v.mY; }
	void translate(T x, T y) noexcept { mX += x; mY += y; }
	void translateX(T x) noexcept { mX += x; }
	void translateY(T y) noexcept { mY += y; }

	void scale(T s) noexcept { mX *= s; mY *= s; }
	void scale(T sx, T sy) noexcept { mX *= sx; mY *= sy; }

	void scale(const GrVec2 &pivot, T s) noexcept {
		mX = pivot.mX + (mX - pivot.mX) * s;
		mY = pivot.mY + (mY - pivot.mY) * s;
	}
    
    void snap(T gridStep) {
        mX = static_cast<T>(std::round(static_cast<r64_t>(mX) / gridStep) * gridStep);
        mY = static_cast<T>(std::round(static_cast<r64_t>(mY) / gridStep) * gridStep);
    }

    void snap(T gridStepX, T gridStepY) {
        mX = static_cast<T>(std::round(static_cast<r64_t>(mX) / gridStepX) * gridStepX);
        mY = static_cast<T>(std::round(static_cast<r64_t>(mY) / gridStepY) * gridStepY);
    }

	
	r64_t dot(const GrVec2 &v) const noexcept { return mX * v.mX + mY * v.mY; }
	r64_t cross(const GrVec2 &v) const noexcept { return (mX * v.mY) - (mY * v.mX); }
	

    T lerp(r64_t t) noexcept { return mX + t * (mY - mX); }
    T invlerp(r64_t v) noexcept { return mX != mY ? (v - mX) / (mY - mX) : 0.0; }

    void lerp(const GrVec2 &v, r64_t t) noexcept {
		mX += t * (v.mX - mX);
		mY += t * (v.mY - mY);
	}

    static GrVec2 lerp(const GrVec2 &a, const GrVec2 &b, r64_t t) noexcept {
        return GrVec2(a.mX + t * (b.mX - a.mX), a.mY + t * (b.mY - a.mY));
    }

    void setLerp(const GrVec2 &a, const GrVec2 &b, r64_t t) noexcept {
        mX = a.mX + t * (b.mX - a.mX);
        mY = a.mY + t * (b.mY - a.mY);
    }

    void random(T v) noexcept { mX = Gr::random(v); mY = Gr::random(v); }
    void random(T x, T y) noexcept { mX = Gr::random(x); mY = Gr::random(y); }
    void randomBidirectional(T v) noexcept { mX = Gr::random(-v, v); mY = Gr::random(-v, v); }
    void randomBidirectional(T x, T y) noexcept { mX = Gr::random(-x, x); mY = Gr::random(-y, y); }
    void randomRange(r64_t minX, r64_t minY, r64_t maxX, r64_t maxY) noexcept {
        mX = Gr::random(minX, maxX);
        mY = Gr::random(minY, maxY);
    }
    void randomDirection() noexcept { mX = 0; mY = 1; rotate(Gr::random(360)); }

    void randomize(T v) noexcept { mX += Gr::random(v); mY += Gr::random(v); }
    void randomize(T x, T y) noexcept { mX += Gr::random(x); mY += Gr::random(y); }
    void randomizeBidirectional(T v) noexcept { mX += Gr::random(-v, v); mY += Gr::random(-v, v); }
    void randomizeBidirectional(T x, T y) noexcept { mX += Gr::random(-x, x); mY += Gr::random(-y, y); }


    /**
     *  @brief Converts a location to a position.
     *
     *  Location has angle in degree an distance.
     *  Position has x and y.
     */
	GrVec2 locToPos() const noexcept {
		GrVec2 result(0, mY);
		result.rotate(-mX);
		return result;
	}

    /**
     *  @brief Converts position to a location.
     */
	GrVec2 posToLoc() const noexcept {
		T distance = std::sqrt(mX * mX + mY * mY);
		T angle = distance > 0 ? (atan2(-mX, -mY) / M_PI) * 180 + 180 : 0;
		return GrVec2(angle, distance);
	}
};


// Standard types

typedef GrVec2<u8_t> GrVec2u8;      // 8 bit unsigned integer
typedef GrVec2<i32_t> GrVec2i;      // 32 bit integer
typedef GrVec2<i64_t> GrVec2l;      // 64 bit integer
typedef GrVec2<r32_t> GrVec2f;      // 32 bit floating point
typedef GrVec2<r64_t> GrVec2d;      // 64 bit floating point


// Specialized methods

template <> void GrVec2i::setCSV(const char *csv) noexcept;
template <> void GrVec2l::setCSV(const char *csv) noexcept;
template <> void GrVec2f::setCSV(const char *csv) noexcept;
template <> void GrVec2d::setCSV(const char *csv) noexcept;



#endif  /* __GrVec2_h__ */
