//
//  GrFixVec3.h
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

/**
 *  @brief 3D Vector with GrFix data type.
 */

#ifndef __GrFixVec3_h__
#define __GrFixVec3_h__

#include "GrFix.h"
#include "GrVec3.h"
#include "GrRGB.h"
#include "GrHSV.h"



class GrFixVec3 {
			
public:
	GrFix mX, mY, mZ;

public:
	GrFixVec3() noexcept { zero(); }
			

	bool operator == (const GrFixVec3 &v) const {
		return v.mX == mX && v.mY == mY && v.mZ == mZ;
	}
	
	bool operator != (const GrFixVec3 &v) const {
		return v.mX != mX || v.mY != mY || v.mZ != mZ;
	}

	
	bool set(i32_t x, i32_t y, i32_t z) noexcept {
		if (mX != x && mY != y && mZ != z) {
            mX = x;
            mY = y;
            mZ = z;
			return true;
		}
		return false;
	}
	
	bool set(const GrFix &x, const GrFix &y, const GrFix &z) noexcept {
		if (x != mX || y != mY || z != mZ) {
            mX = x;
            mY = y;
            mZ = z;
			return true;
		}
		return false;
	}
	
	void zero() noexcept { mX = 0; mY = 0; mZ = 0; }


	GrFix x() const noexcept { return mX; }
	GrFix y() const noexcept { return mY; }
	GrFix z() const noexcept { return mZ; }
    r32_t xReal32() const noexcept { return mX.real32(); }
    r32_t yReal32() const noexcept { return mY.real32(); }
    r32_t zReal32() const noexcept { return mZ.real32(); }
    r64_t xReal64() const noexcept { return mX.real64(); }
    r64_t yReal64() const noexcept { return mY.real64(); }
    r64_t zReal64() const noexcept { return mZ.real64(); }
	
	void vec3f(GrVec3f &outVec) const noexcept {
		outVec.mX = mX.real32();
		outVec.mY = mY.real32();
		outVec.mZ = mZ.real32();
	}
			
	void rgb(GrRGB &outRGB) const noexcept {
		outRGB.mData[0] = mX.real32();
		outRGB.mData[1] = mY.real32();
		outRGB.mData[2] = mZ.real32();
	}
			
	void hsv(GrHSV &outHSV) const noexcept {
		outHSV.mData[0] = mX.real32();
		outHSV.mData[1] = mY.real32();
		outHSV.mData[2] = mZ.real32();
	}
			
	void setVec3f(const GrVec3f &vec) noexcept {
        mX.setReal32(vec.mX);
        mY.setReal32(vec.mY);
        mZ.setReal32(vec.mZ);
	}
			
	void setRGB(const GrRGB &rgb) noexcept {
        mX.setReal32(rgb.mData[0]);
        mY.setReal32(rgb.mData[1]);
        mZ.setReal32(rgb.mData[2]);
	}
			
	void setHSV(const GrHSV &hsv) noexcept {
        mX.setReal32(hsv.mData[0]);
        mY.setReal32(hsv.mData[1]);
        mZ.setReal32(hsv.mData[2]);
	}
	
	void setPrecision(i32_t precision) noexcept {
        mX.setPrecision(precision);
        mY.setPrecision(precision);
        mZ.setPrecision(precision);
	}
};


#endif  /* __GrFixVec3_h__ */
