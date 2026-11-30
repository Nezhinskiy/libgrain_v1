//
//  GrFix.h
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

/**
 *  @brief Fixed-Point Decimal Value.
 *
 *  GrFix represents a fixed-point decimal value, composed of a 32-bit integer part and a 32-bit fractional part.
 *  The fractional part uses a scale of 1/1000000000, providing precise decimal representation with 9 digits of precision.
 *  This type is useful for accurately storing decimal values within a defined range.
 *
 *  GrFix is employed where rounding errors and inaccurate values of float are not acceptable.
 */

#ifndef __GrFix_h__
#define __GrFix_h__

#include "Gr.h"



#define GR_FIX_MAX 999999999
#define GR_FIX_MIN -999999999

#define GR_FIX_SCALE 1000000000.0L
#define GR_FIX_INV_SCALE 0.000000001L
#define GR_FIX_FRC_SCALE 1000000000
#define GR_FIX_DECIMAL_PRECISION 9  // Number of dezimal digits


#define _GrFix_FromReal(v) ((i64_t)roundl((r64_t)v * GR_FIX_SCALE))
#define _GrFix_FromInt(v) ((i64_t)roundl((i64_t)v * GR_FIX_FRC_SCALE))


class GrString;


class GrFix {

public:
	enum {
		STR_BUFFER_SIZE = 40
	};
	
protected:
	i64_t mValue = 0L;

public:
	GrFix() noexcept {}
	GrFix(i32_t v) noexcept { mValue = (i64_t)v * GR_FIX_FRC_SCALE; }
	GrFix(r64_t v) noexcept { mValue = _GrFix_FromReal(v); }
	GrFix(i32_t i, u32_t f) noexcept { mValue = (i64_t)i * GR_FIX_FRC_SCALE + f; }
	GrFix(const char *str) noexcept { setStr(str); }
    GrFix(const GrString &string) noexcept;
	~GrFix() noexcept {}
	

	explicit operator bool() const { return (bool)mValue; }

	GrFix& operator = (const GrFix &v) { mValue = v.mValue; return *this; }
	GrFix& operator = (i32_t v) { mValue = (i64_t)v * GR_FIX_FRC_SCALE; return *this; }
	GrFix& operator = (r32_t v) { mValue = _GrFix_FromReal(v); return *this; }
	GrFix& operator = (r64_t v) { mValue = _GrFix_FromReal(v); return *this; }


	bool operator == (const GrFix &v) const { return mValue == v.mValue; }
	bool operator == (i32_t v) const { return mValue == _GrFix_FromInt(v); }

	bool operator != (const GrFix &v) const { return mValue != v.mValue; }
	bool operator != (i32_t v) const { return mValue != _GrFix_FromInt(v); }

	bool operator > (const GrFix &v) const { return mValue > v.mValue; }
	bool operator > (i32_t v) const { return mValue > _GrFix_FromInt(v); }
	bool operator > (r32_t v) const { return mValue > _GrFix_FromReal(v); }
	bool operator > (r64_t v) const { return mValue > _GrFix_FromReal(v); }

	bool operator >= (const GrFix &v) const { return mValue >= v.mValue; }
	bool operator >= (i32_t v) const { return mValue >= _GrFix_FromInt(v); }
	bool operator >= (r32_t v) const { return mValue >= _GrFix_FromReal(v); }
	bool operator >= (r64_t v) const { return mValue >= _GrFix_FromReal(v); }

    bool operator < (const GrFix &v) const { return mValue < v.mValue; }
	bool operator < (i32_t v) const { return mValue < _GrFix_FromInt(v); }
	bool operator < (r32_t v) const { return mValue < _GrFix_FromReal(v); }
	bool operator < (r64_t v) const { return mValue < _GrFix_FromReal(v); }

    bool operator <= (const GrFix &v) const { return mValue <= v.mValue; }
	bool operator <= (i32_t v) const { return mValue <= _GrFix_FromInt(v); }
	bool operator <= (r32_t v) const { return mValue <= _GrFix_FromReal(v); }
	bool operator <= (r64_t v) const { return mValue <= _GrFix_FromReal(v); }

	GrFix operator - () const { GrFix result; result.mValue = -mValue; return result; }

	GrFix operator + (const GrFix &v) const {
		GrFix result;
		result.mValue = mValue + v.mValue;
		return result;
	}

	GrFix operator - (const GrFix &v) const {
		GrFix result;
		result.mValue = mValue - v.mValue;
		return result;
	}

	GrFix operator * (const GrFix &v) const {
		r64_t a = (r64_t)mValue * GR_FIX_INV_SCALE;
        r64_t b = (r64_t)v.mValue * GR_FIX_INV_SCALE;
		GrFix result;
		result.mValue = _GrFix_FromReal(a * b);
		return result;
	}

	GrFix operator * (i32_t v) const {
		GrFix result;
		result.mValue = _GrFix_FromReal(((r64_t)mValue * GR_FIX_INV_SCALE) * v);
		return result;
	}

	GrFix operator * (r64_t v) const {
		GrFix result;
		result.mValue = _GrFix_FromReal(((r64_t)mValue * GR_FIX_INV_SCALE) * v);
		return result;
	}

	GrFix operator / (const GrFix &v) const {
        r64_t a = (r64_t)mValue * GR_FIX_INV_SCALE;
        r64_t b = (r64_t)v.mValue * GR_FIX_INV_SCALE;
		GrFix result;
		result.mValue = _GrFix_FromReal(a / b);
		return result;
	}
	
	GrFix& operator += (const GrFix &v) { mValue += v.mValue; return *this; }
	GrFix& operator += (i32_t v) { mValue += _GrFix_FromInt(v); return *this; }
	GrFix& operator += (r32_t v) { mValue += _GrFix_FromReal(v); return *this; }
	GrFix& operator += (r64_t v) { mValue += _GrFix_FromReal(v); return *this; }

	GrFix& operator -= (const GrFix &v) { mValue -= v.mValue; return *this; }
	GrFix& operator -= (i32_t v) { mValue -= _GrFix_FromInt(v); return *this; }
	GrFix& operator -= (r32_t v) { mValue -= _GrFix_FromReal(v); return *this; }
	GrFix& operator -= (r64_t v) { mValue -= _GrFix_FromReal(v); return *this; }

	GrFix& operator *= (const GrFix &v) { *this = *this * v; return *this; }
	GrFix& operator *= (const i32_t &v) { mValue = _GrFix_FromReal(real64() * v); return *this; }
	GrFix& operator *= (const r32_t &v) { mValue = _GrFix_FromReal(real64() * v); return *this; }
	GrFix& operator *= (const r64_t &v) { mValue = _GrFix_FromReal(real64() * v); return *this; }

	GrFix& operator /= (const GrFix &v) { *this = *this / v; return *this; }
	GrFix& operator /= (const i32_t &v) { mValue = _GrFix_FromReal(real64() / v); return *this; }
	GrFix& operator /= (const r32_t &v) { mValue = _GrFix_FromReal(real64() / v); return *this; }
	GrFix& operator /= (const r64_t &v) { mValue = _GrFix_FromReal(real64() / v); return *this; }

	
    bool boolean() const noexcept { return int32() != 0; }
    i64_t _value() const noexcept { return mValue; }
    const i64_t *_valuePtr() const noexcept { return &mValue; }
    i32_t int32() const noexcept { return (i32_t)std::round((r64_t)mValue * GR_FIX_INV_SCALE); }
	r32_t real32() const noexcept { return (r32_t)((r64_t)mValue * GR_FIX_INV_SCALE); }
	r32_t real64() const noexcept { return (r64_t)((r64_t)mValue * GR_FIX_INV_SCALE); }

	
	bool set(const GrFix &value) noexcept {
		if (mValue != value.mValue) {
			mValue = value.mValue;
			return true;
		}
		return false;
	}

	bool set(i32_t i, u32_t f) noexcept {
		i64_t remembered = mValue;
		mValue = (i64_t)i * GR_FIX_FRC_SCALE + f;
		return mValue != remembered;
	}
	
	bool set(const GrFix &value, const GrFix &min, const GrFix &max, i32_t precision) noexcept {
		GrFix newValue = value;
		newValue.clamp(min, max);
		newValue.setPrecision(precision);
		return set(newValue);
	}

	bool setInt32(i32_t value) noexcept {
		i64_t remembered = mValue;
		mValue = (i64_t)value * GR_FIX_FRC_SCALE;
		return mValue != remembered;
	}
	
	bool setReal32(r32_t value) noexcept { return setReal64(value); }

	bool setReal64(r64_t value) noexcept {
		i64_t remembered = mValue;
		mValue = _GrFix_FromReal(value);
		return mValue != remembered;
	}

	void setFraction(i32_t dividend) noexcept {
		switch (dividend) {
			case 1: setInt32(1); break;
			case 2: mValue = 500000000L; break;
			case 3: mValue = 333333333L; break;
			case 4: mValue = 250000000L; break;
			case 5: mValue = 200000000L; break;
			case 6: mValue = 166666667L; break;
			case 8: mValue = 125000000L; break;
			case 9: mValue = 111111111L; break;
			case 10: mValue = 100000000L; break;
			case 11: mValue = 90909091L; break;
			case 12: mValue = 83333333L; break;
			case 15: mValue = 66666667L; break;
			case 16: mValue = 62500000L; break;
			case 18: mValue = 55555556L; break;
			case 20: mValue = 50000000L; break;
			case 25: mValue = 40000000L; break;
			default:
				setReal64(1.0 / dividend);
				break;
		}
	}

	bool setStr(const char *str) noexcept;

	void toggleSign() noexcept { mValue = -mValue; }

    static inline GrFix minOf(const GrFix &a, const GrFix &b) { return a < b ? a : b; }
    static inline GrFix maxOf(const GrFix &a, const GrFix &b) { return a > b ? a : b; }

	void clamp(const GrFix &min, const GrFix &max) noexcept {
		if (mValue < min.mValue)
			mValue = min.mValue;
		else if (mValue > max.mValue)
			mValue = max.mValue;
	}
	
    static GrFix remap(GrFix iMin, GrFix iMax, GrFix oMin, GrFix oMax, GrFix v) noexcept {
        return iMax != iMin ? ((v - iMin) / (iMax - iMin)) * (oMax - oMin) + oMin : oMin;
    }

	void setPrecision(i32_t precision) noexcept {
		static const i64_t scale [] = {
			1000000000L,
			100000000L,
			10000000L,
			1000000L,
			100000L,
			10000L,
			1000L,
			100L,
			10L
		};
		if (precision < GR_FIX_DECIMAL_PRECISION) {
			if (precision < 0)
				precision = 0;
			mValue = (mValue / scale[precision]) * scale[precision];
		}
	}
	
	void toStr(char *outStr, i32_t strSize, i32_t precision = GR_FIX_DECIMAL_PRECISION) const noexcept;
    void toString(GrString &outString, i32_t precision = GR_FIX_DECIMAL_PRECISION) const noexcept;

	
	void flip(const GrFix min, const GrFix max) noexcept {
		if (mValue > max.mValue) {
			mValue = min.mValue + (mValue - max.mValue);
		}
		else if (mValue < min.mValue) {
			mValue = max.mValue - (min.mValue - mValue);
		}
	}
	
	bool isPositive() const noexcept { return mValue > 0; }
	bool isNegative() const noexcept { return mValue < 0; }
	bool isNotZero() const noexcept { return mValue != 0; }

		
	void invalidate() noexcept { mValue = 0x7FFFFFFFFFFFFFFFL; }
};


#endif  /* __GrFix_h__ */
