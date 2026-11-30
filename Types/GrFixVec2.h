//
//  GrFixVec2.h
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

/**
 *  @brief 2D Vector with GrFix data type.
 */

#ifndef __GrFixVec2_h__
#define __GrFixVec2_h__

#include "GrFix.h"
#include "GrVec2.h"



class GrFixVec2 {
	

public:
	GrFix mX, mY;
	
public:
	GrFixVec2() noexcept { zero(); }
	GrFixVec2(const GrFix x, const GrFix y) noexcept { mX = x; mY = y; }

	
	bool operator == (const GrFixVec2 &v) const { return v.mX == mX && v.mY == mY; }
	bool operator != (const GrFixVec2 &v) const { return v.mX != mX || v.mY != mY; }

	
	inline r32_t xReal32() const noexcept { return mX.real32(); }
	inline r32_t xReal64() const noexcept { return mX.real64(); }
	inline r32_t yReal32() const noexcept { return mY.real32(); }
	inline r32_t yReal64() const noexcept { return mY.real64(); }
	inline GrFix *xData() noexcept { return &mX; }
	inline GrFix *yData() noexcept { return &mY; }


	bool set(const GrFixVec2 &vec) noexcept {
		if (vec != *this) {
			*this = vec;
			return true;
		}
		return false;
	}
	
	bool set(i32_t x, i32_t y) noexcept {
		if (mX != x && mY != y) {
            mX = x;
            mY = y;
			return true;
		}
		return false;
	}

	bool set(const GrFix &x, const GrFix &y) noexcept {
		if (x != mX || y != mY) {
            mX = x;
            mY = y;
			return true;
		}
		return false;
	}
	
	void zero() noexcept { mX = 0; mY = 0; }


	void clampX(const GrFix &min, const GrFix &max) noexcept { mX.clamp(min, max); }
	void clampY(const GrFix &min, const GrFix &max) noexcept { mY.clamp(min, max); }

	
	GrVec2f vec2f() const noexcept { return GrVec2f(mX.real32(), mY.real32()); }
	GrVec2d vec2d() const noexcept { return GrVec2d(mX.real64(), mY.real64()); }

	void vec2f(GrVec2f &outVec) const noexcept {
		outVec.mX = mX.real32();
		outVec.mY = mY.real32();
	}
		
	void setVec2(const GrVec2f &vec) noexcept {
        mX.setReal32(vec.mX);
        mY.setReal32(vec.mY);
	}
	
	void setPrecision(i32_t precision) noexcept {
        mX.setPrecision(precision);
        mY.setPrecision(precision);
	}
};


#endif  /* __GrFixVec2_h__ */
