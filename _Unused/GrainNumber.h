//
//  GrainNumber.h
//	GrainLib
//
//
//  Created by Roald Christesen on 17.06.17.
//  Copyright (c) 2017 Roald Christesen. All rights reserved.
//

#ifndef __GrainNumber_h__
#define __GrainNumber_h__



#include "GrainTypes.h"

#include "stdlib.h"
#include "GrainRGB.h"
#include "GrainHSV.h"
#include "GrainVec2.h"
#include "GrainVec3.h"



class GrainString;
class GrainDataFile;



class GrainNumber {

	friend class GrainNumberVec2;
	friend class GrainNumberVec3;

public:
	enum {
		MAX_DIGITS = 14,
		
		SIGN_BIT = 59,
		NAN_BIT = 58,
		
		STR_BUFFER_SIZE = 100	// A char buffer of this size can handle all string conversions
	};


private:
	uint64_t _ivBits = 0x0UL;
	
public:
	GrainNumber() noexcept {}
	GrainNumber(int32_t value) noexcept { setInt32(value); }
	GrainNumber(int64_t value) noexcept { setInt64(value); }
	GrainNumber(real32_t value) noexcept { setReal32(value); }
	GrainNumber(real80_t value) noexcept { setReal80(value); }
	GrainNumber(const char *str) noexcept { setStr(str); }
	GrainNumber(const GrainString *string) noexcept { setString(string); }
	
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	bool set(GrainNumber number) noexcept {
		if (different(number)) {
			_ivBits = number._ivBits;
			return true;
		}
		return false;
	}
	bool setInt32(int32_t value) noexcept { return setInt64((int64_t)value); }
	bool setInt64(int64_t value) noexcept;
	bool setReal32(real32_t value) noexcept { return setReal80((real80_t)value); }
	bool setReal64(real64_t value) noexcept { return setReal80((real80_t)value); }
	bool setReal80(real80_t value) noexcept;
	bool setStr(const char *str) noexcept;
	bool setString(const GrainString *string) noexcept;
	bool setClamped(GrainNumber number, GrainNumber min, GrainNumber max) noexcept {
		number.clamp(min, max);
		return set(number);
	}
	bool setClampedNormal(GrainNumber number) noexcept {
		if (number.hasSign())
			number.zero();
		else if (number.greaterThan(1.0L))
			number.one();
		return set(number);
	}

	void zero() noexcept { _ivBits = 0x0UL; }
	void one() noexcept { _ivBits = 0x1010000000000000UL; }
	void oneHalf() noexcept { _ivBits = 0x50000000000000UL; }
	void negMax() noexcept { _ivBits = 0xE8FFFFFFFFFFFFFFUL; }
	void max() noexcept { _ivBits = 0xE0FFFFFFFFFFFFFFUL; }
	void nan() noexcept { _ivBits = 0x1UL << NAN_BIT; }
		
	void round(int32_t precision) noexcept;
	void clamp(const GrainNumber min, const GrainNumber max) noexcept;
	void flip(const GrainNumber min, const GrainNumber max) noexcept;
	
	bool different(GrainNumber number) const noexcept { return _ivBits != number._ivBits; }
	bool same(GrainNumber number) const noexcept { return _ivBits == number._ivBits; }
	bool greaterThan(GrainNumber number) const noexcept { return getReal80() > number.getReal80(); }
	bool greaterThan(real80_t value) const noexcept { return getReal80() > value; }
	bool lessThan(GrainNumber number) const noexcept { return getReal80() < number.getReal80(); }
	bool lessThan(real80_t value) const noexcept { return getReal80() < value; }
	bool isZero() const noexcept { return _ivBits == 0x0UL; }
	bool isOne() const noexcept { return _ivBits == 0x1010000000000000UL; }
	bool isPositive() const noexcept { return !isZero() && !hasSign(); }
	bool isNegative() const noexcept { return !isZero() && hasSign(); }
	bool hasSign() const noexcept { return _ivBits & (0x1UL << SIGN_BIT); }
	bool isNan() const noexcept { return _ivBits & (0x1UL << NAN_BIT); }
		

	void toggleSign() noexcept { _ivBits ^= (0x1UL << SIGN_BIT); }
	void add(GrainNumber number) noexcept { setReal80(getReal80() + number.getReal80()); }
	void add(real80_t value) noexcept { setReal80(getReal80() + value); }
	void sub(GrainNumber number) noexcept { setReal80(getReal80() - number.getReal80()); }
	void sub(real80_t value) noexcept { setReal80(getReal80() - value); }
	void mul(GrainNumber factor) noexcept { setReal80(getReal80() * factor.getReal80()); }
	void mul(real80_t factor) noexcept { setReal80(getReal80() * factor); }
	void div(GrainNumber divisor) noexcept { setReal80(getReal80() / divisor.getReal80()); }
	void div(real80_t divisor) noexcept { setReal80(getReal80() / divisor); }

	int32_t getIntSize() const noexcept { return (int32_t)((_ivBits >> 60) & 0xFUL); }
	void shiftDecimalPoint(int32_t shift) noexcept {
		_ivBits = (_ivBits & 0xFFFFFFFFFFFFFFFUL) | ((uint64_t)(getIntSize() + shift) << 60);
	}
	int32_t getFractionalSize() const noexcept { return MAX_DIGITS - getIntSize(); }
	int32_t getPrecision() const noexcept { return MAX_DIGITS; }
	int32_t getInt32() const noexcept { return (int32_t)getInt64(); }
	int64_t getInt64() const noexcept;
	real32_t getReal32() const noexcept { return (real32_t)getReal80(); }
	real64_t getReal64() const noexcept { return (real64_t)getReal80(); }
	real80_t getReal80() const noexcept;
	void getStr(char *outStr) const noexcept;
	void getStr(char *outStr, int32_t fractionalSize) const noexcept;
	void getBinaryStr(char *outStr) const noexcept;
	
	void writeText(GrainDataFile *dataFile) const noexcept;
		
	static real80_t getReal80NAN() noexcept;
		
	static bool test();
};



class GrainNumberVec2 {
			
private:
	GrainNumber ivComp[2];

public:
	GrainNumberVec2() noexcept {
		zero();
	}
			
			
	void zero() noexcept {
		ivComp[0].zero();
		ivComp[1].zero();
	}
			
	GrainNumber get(int32_t index) noexcept {
		return index >= 0 && index <= 1 ? ivComp[index] : GrainNumber();
	}
			
	void set(int32_t index, GrainNumber number) noexcept {
		if (index >= 0 && index <= 1) {
			ivComp[index] = number;
		}
	}
			
	real32_t getReal32(int32_t index) const noexcept {
		return index >= 0 && index <= 1 ? ivComp[index].getReal32() : 0.0f;
	}
			
	real64_t getReal64(int32_t index) const noexcept {
		return index >= 0 && index <= 1 ? ivComp[index].getReal64() : 0.0;
	}
			
	real80_t getReal80(int32_t index) const noexcept {
		return index >= 0 && index <= 1 ? ivComp[index].getReal80() : 0.0L;
	}
			
	void setReal80(int32_t index, real80_t value) noexcept {
		if (index >= 0 && index <= 1) {
			ivComp[index].setReal80(value);
		}
	}
			
	void setReal32(int32_t index, real32_t value) noexcept { setReal80(index, value); }
	void setReal64(int32_t index, real64_t value) noexcept { setReal80(index, value); }
			
			
	bool different(GrainNumberVec2 *v) const noexcept {
		if (!v)
			return true;
		if (v->ivComp[0]._ivBits != ivComp[0]._ivBits || v->ivComp[1]._ivBits != ivComp[1]._ivBits)
			return true;
		return false;
	}
			
	bool same(GrainNumberVec2 *v) const noexcept { return !different(v); }
			
	void getVec2(GrainVec2 *outVec) const noexcept {
		if (outVec) {
			outVec->ivX = ivComp[0].getReal32();
			outVec->ivY = ivComp[1].getReal32();
		}
	}
			
	void setVec2(GrainVec2 *vec) noexcept {
		if (vec) {
			ivComp[0].setReal32(vec->ivX);
			ivComp[1].setReal32(vec->ivY);
		}
	}
};

		
		
class GrainNumberVec3 {
	
private:
	GrainNumber ivComp[3];

public:
	GrainNumberVec3() noexcept {
		zero();
	}


	void zero() noexcept {
		ivComp[0].zero();
		ivComp[1].zero();
		ivComp[2].zero();
	}
	
	GrainNumber get(int32_t index) noexcept {
		return index >= 0 && index <= 2 ? ivComp[index] : GrainNumber();
	}

	void set(int32_t index, GrainNumber number) noexcept {
		if (index >= 0 && index <= 2) {
			ivComp[index] = number;
		}
	}

	real32_t getReal32(int32_t index) const noexcept {
		return index >= 0 && index <= 2 ? ivComp[index].getReal32() : 0.0f;
	}
		
	real64_t getReal64(int32_t index) const noexcept {
		return index >= 0 && index <= 2 ? ivComp[index].getReal64() : 0.0;
	}

	real80_t getReal80(int32_t index) const noexcept {
		return index >= 0 && index <= 2 ? ivComp[index].getReal80() : 0.0L;
	}

	void setReal80(int32_t index, real80_t value) noexcept {
		if (index >= 0 && index <= 2) {
			ivComp[index].setReal80(value);
		}
	}

	void setReal32(int32_t index, real32_t value) noexcept { setReal80(index, value); }
	void setReal64(int32_t index, real64_t value) noexcept { setReal80(index, value); }

		
	bool different(GrainNumberVec3 *v) const noexcept {
		if (!v)
			return true;
		if (v->ivComp[0]._ivBits != ivComp[0]._ivBits ||
			v->ivComp[1]._ivBits != ivComp[1]._ivBits ||
			v->ivComp[2]._ivBits != ivComp[2]._ivBits)
			return true;
		return false;
	}

	bool same(GrainNumberVec3 *v) const noexcept { return !different(v); }
		
	void getVec3(GrainVec3 *outVec) const noexcept {
		if (outVec) {
			outVec->ivX = ivComp[0].getReal32();
			outVec->ivY = ivComp[1].getReal32();
			outVec->ivZ = ivComp[2].getReal32();
		}
	}

	void getRGB(GrainRGB *outRGB) const noexcept {
		if (outRGB) {
			outRGB->ivComp[0] = ivComp[0].getReal32();
			outRGB->ivComp[1] = ivComp[1].getReal32();
			outRGB->ivComp[2] = ivComp[2].getReal32();
		}
	}

	void getHSV(GrainHSV *outHSV) const noexcept {
		if (outHSV) {
			outHSV->ivComp[0] = ivComp[0].getReal32();
			outHSV->ivComp[1] = ivComp[1].getReal32();
			outHSV->ivComp[2] = ivComp[2].getReal32();
		}
	}

	void setVec3(GrainVec3 *vec) noexcept {
		if (vec) {
			ivComp[0].setReal32(vec->ivX);
			ivComp[1].setReal32(vec->ivY);
			ivComp[2].setReal32(vec->ivZ);
		}
	}

	void setRGB(GrainRGB *rgb) noexcept {
		if (rgb) {
			ivComp[0].setReal32(rgb->ivComp[0]);
			ivComp[1].setReal32(rgb->ivComp[1]);
			ivComp[2].setReal32(rgb->ivComp[2]);
		}
	}

	void setHSV(GrainHSV *hsv) noexcept {
		if (hsv) {
			ivComp[0].setReal32(hsv->ivComp[0]);
			ivComp[1].setReal32(hsv->ivComp[1]);
			ivComp[2].setReal32(hsv->ivComp[2]);
		}
	}
};



#endif
