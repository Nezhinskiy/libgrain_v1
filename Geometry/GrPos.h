//
//  GrPos.h
//  GrLib
//
//  Created by Roald Christesen on 03.08.15.
//

/**
 *  @brief Class for precise positioning and data traversal.
 *
 *  `GrPos` combines an integer component and a floating-point component to represent precise positions.
 *  This class is designed to facilitate data traversal with high accuracy, offering methods for stepping through positions.
 *
 *  This class is particularly useful in scenarios where precise navigation through data or
 *  positions is required.
 */

#ifndef __GrPos_h__
#define __GrPos_h__

#include "Gr.h"



class GrPos {

public:
	i32_t mI = 0;			// Integer part
	r32_t mF = 0.0f;		// Fractional part
	i32_t mIS = 1;			// Integer step
	r32_t mFS = 0.0f;		// Fractional step

public:
	GrPos() noexcept {}
	GrPos(i32_t pos) noexcept : mI(pos) {}
	GrPos(r64_t pos) noexcept { mI = (i32_t)pos; mF = (r32_t)(pos - mI); }
	GrPos(i32_t iPos, r32_t fPos) noexcept : mI(iPos), mF(fPos) {}
	GrPos(i32_t iPos, r32_t fPos, i32_t iStep, r32_t fStep) noexcept : mI(iPos), mF(fPos), mIS(iStep), mFS(fStep) {}


	
	// Operator overloading
	
	GrPos& operator = (i32_t value) { mI = value; mF = 0; return *this; }
	GrPos& operator = (r32_t value) { mI = (i32_t)value; mF = (r32_t)(value - mI); return *this; }
	GrPos& operator = (r64_t value) { mI = (i32_t)value; mF = (r32_t)(value - mI); return *this; }

	bool operator > (const GrPos &v) const {
		if (mI > v.mI) return true;
		if (mI < v.mI) return false;
		return mF > v.mF;
	}

	bool operator < (const GrPos &v) const {
		if (mI < v.mI) return true;
		if (mI > v.mI) return false;
		return mF < v.mF;
	}

	GrPos& operator += (const GrPos &v) {
		mI += v.mI; mF += v.mF; _validate(); return *this;
	}

	GrPos& operator -= (const GrPos &v) {
		mI += v.mI; mF += v.mF; _validate(); return *this;
	}


	
	r64_t real64Value() const noexcept { return (r64_t)mI + mF; }
	r64_t real64Step() const noexcept { return (r64_t)mIS + mFS; }

	
	void setPos(i32_t iPos, r32_t fPos) noexcept { mI = iPos; mF = fPos; _validate(); }

	void setStep(r64_t step) noexcept { mIS = (i32_t)step; mFS = (r32_t)(step - mIS); }
	void setStep(const GrPos &step) noexcept { mIS = step.mI; mFS = step.mF; }

	void add(r32_t value) noexcept {
		i32_t i = (i32_t)value;
		r32_t r = value - i;
		mI += i;
		mF += r;
		_validate();
	}

	void add(const GrPos &pos) noexcept { mI += pos.mI; mF += pos.mF; _validate(); }

	void stepForward() noexcept { mI += mIS; mF += mFS; _validate(); }
	void stepForward(r32_t step) noexcept { mF += step; _validate(); }
	void stepBackward() noexcept { mI -= mIS; mF -= mFS; _validate(); }
	void stepBackward(r32_t step) noexcept { mF -= step; _validate(); }
	
	void _validate() noexcept {
		i32_t temp = (i32_t)mF;
		if (temp != 0) {
			mI += temp;
			mF -= temp;
		}
		if (mF < 0) {
			mI -= 1;
			mF += 1;
		}
	}
};


#endif  /* __GrPos_h__ */
