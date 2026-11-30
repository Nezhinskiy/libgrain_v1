//
//  GrCSVString.cpp
//  GrLib
//
//  Created by Roald Christesen on 30.05.14.
//

#include "GrCSVString.h"

#include "GrFix.h"
#include "GrFlags.h"
#include "GrVec2.h"
#include "GrMat3.h"
#include "GrRGB.h"
#include "GrRGBA.h"
#include "GrHSV.h"



void GrCSVString::setLine(const char *str) noexcept {

	mData = str;
	mLength = str != nullptr ? (i32_t)strlen(str) : 0;
	mLineFinished = false;
	mPos = 0;

	_resetField();
}



bool GrCSVString::skipKey() noexcept {

	if (mData != nullptr) {
		const char *ptr = strchr(mData, ':');
		if (ptr) {
			if (ptr >= mData) {
				mPos = (i32_t)((size_t)ptr - (size_t)mData) + 1;
				return true;
			}
		}
	}
	
	return false;
}



void GrCSVString::_resetField() noexcept {

	mFieldMode = false;
	mFieldIndex = 0;
	mFieldLength = -1;
	mQuotedMode = false;
	mQuotedModeCheckEnd = false;
	mQuotedRestMode = false;
}



void GrCSVString::_finishField(i32_t index) noexcept {
	
	mValueStr[index] = 0;
	mFieldLength = index + 1;

    _resetField();
}



i32_t GrCSVString::pushChar(char c) noexcept {
	
	if (c == 0) {	// EOS
		_finishField(mFieldIndex);
		return LINE_END;
	}

	if (mQuotedRestMode == true) {
		
		if (c == 10 || c == 13) {
			_finishField(mFieldIndex);
			return LINE_END;
		}
		
		if (c == mFieldDelimiter) {
			_finishField(mFieldIndex);
			return FIELD_END;
		}

		return CONTINUE;
	}

	if (mFieldMode == false) {

        if (c == 13 || c == 10) {
            return LINE_END;
        }
		
		if (c == mFieldDelimiter) {
			mValueStr[0] = 0;
			mFieldLength = 0;
			_resetField();
			return FIELD_END;
		}

		mFieldMode = true;
		mQuotedMode = c == mFieldQuote;
        if (mQuotedMode == true) {
            return CONTINUE;
        }
	}

	if (mQuotedMode == true) {
		
		if (c == mFieldQuote) {

			if (mQuotedModeCheckEnd == true) {
				mQuotedModeCheckEnd = false;
				mValueStr[mFieldIndex] = c;
				mFieldIndex++;
				return CONTINUE;
			}
			else {
				mQuotedModeCheckEnd = true;
				return CONTINUE;
			}
		}
		else if (mQuotedModeCheckEnd == true) {

			if (c == mFieldDelimiter) {
				_finishField(mFieldIndex);
				return FIELD_END;
			}
			else if (c == 10 || c == 13) {
				_finishField(mFieldIndex);
				return LINE_END;
			}
			else {
				mQuotedRestMode = true;
				return CONTINUE;
			}
		}
	}
	else {
		if (c == mFieldDelimiter) {
			_finishField(mFieldIndex);
			return FIELD_END;
		}
		else if (c == 10 || c == 13) {
			_finishField(mFieldIndex);
			return LINE_END;
		}
	}

	if (mQuotedModeCheckEnd == false) {
		mValueStr[mFieldIndex] = c;
		mFieldIndex++;
	}
	
	return CONTINUE;
}



bool GrCSVString::next() noexcept {

    if (mLineFinished == true) {
        return false;
    }

	i32_t status = CONTINUE;
	while (status == CONTINUE) {
		status = pushChar(mData[mPos]);
		mPos++;
	}

    if (status == LINE_END) {
        mLineFinished = true;
    }

	return true;
}



bool GrCSVString::nextBool(bool &outValue) noexcept {
	
	bool hasNext = next();
    if (hasNext == true) {
        outValue = int32FromValueStr() != 0;
    }
	return hasNext;
}



bool GrCSVString::nextInt8(i8_t &outValue) noexcept {
	
	bool hasNext = next();
    if (hasNext == true) {
        outValue = int8FromValueStr();
    }
	return hasNext;
}



bool GrCSVString::nextUInt8(u8_t &outValue) noexcept {
	
	bool hasNext = next();
    if (hasNext == true) {
        outValue = uInt8FromValueStr();
    }
	return hasNext;
}



bool GrCSVString::nextInt16(i16_t &outValue) noexcept {
	
	bool hasNext = next();
    if (hasNext == true) {
        outValue = int16FromValueStr();
    }
	return hasNext;
}



bool GrCSVString::nextUInt16(u16_t &outValue) noexcept {
	
	bool hasNext = next();
    if (hasNext == true) {
        outValue = uInt16FromValueStr();
    }
	return hasNext;
}



bool GrCSVString::nextInt32(i32_t &outValue) noexcept {
	
	bool hasNext = next();
    if (hasNext == true) {
        outValue = int32FromValueStr();
    }
	return hasNext;
}



bool GrCSVString::nextUInt32(u32_t &outValue) noexcept {
	
	bool hasNext = next();
    if (hasNext == true) {
        outValue = uInt32FromValueStr();
    }
	return hasNext;
}



bool GrCSVString::nextInt64(i64_t &outValue) noexcept {
	
	bool hasNext = next();
    if (hasNext == true) {
        outValue = int64FromValueStr();
    }
	return hasNext;
}



bool GrCSVString::nextReal32(r32_t &outValue) noexcept {
	
	bool hasNext = next();
	if (hasNext == true) {
		GrString::strToReal32(valueStr(), outValue);
	}

	return hasNext;
}



i32_t GrCSVString::nextReal32(i32_t n, r32_t *outValues) noexcept {
	
	i32_t i = 0;
	for (i = 0; i < n; i++) {
		char str[100];
		if (nextStr(100, str) == true) {
            GrString::strToReal32(str, outValues[i]);
		}
        else {
            break;
        }
	}
	
	return i;
}



bool GrCSVString::nextReal64(r64_t &outValue) noexcept {
	
	bool hasNext = next();
    if (hasNext == true) {
        GrString::strToReal64(valueStr(), outValue);
    }
	return hasNext;
}



i32_t GrCSVString::nextReal64(i32_t n, r64_t *outValues) noexcept {
	
	i32_t i = 0;
	for (i = 0; i < n; i++) {
		char str[100];
		if (nextStr(100, str) == true) {
            GrString::strToReal64(str, outValues[i]);
		}
        else {
            break;
        }
	}
	
	return i;
}



bool GrCSVString::nextFix(GrFix &outValue) noexcept {
	
	bool hasNext = next();
    if (hasNext == true) {
        outValue.setStr(valueStr());
    }
	return hasNext;
}



bool GrCSVString::nextFlags(GrFlags &outFlags) noexcept {
	
	bool hasNext = next();
    if (hasNext == true) {
        outFlags.set(valueStr());
    }
	return hasNext;
}



bool GrCSVString::nextVec2(GrVec2f &outVec) noexcept {
	
	r32_t values[2];
    i32_t result = nextReal32(2, values);
	if (result == 2) {
		outVec.mX = values[0];
		outVec.mY = values[1];
	}
	return result == 2;
}



bool GrCSVString::nextVec2(GrVec2d &outVec) noexcept {
	
	r64_t values[2];
    i32_t result = nextReal64(2, values);
	if (result == 2) {
		outVec.mX = values[0];
		outVec.mY = values[1];
	}
	return result == 2;
}



bool GrCSVString::nextMat3(GrMat3f &outMatrix) noexcept {
	
	r32_t values[9];
    i32_t result = nextReal32(9, values);
	if (result == 9) {
		outMatrix.set(values);
	}
	
	return result == 9;
}



bool GrCSVString::nextMat3(GrMat3d &outMatrix) noexcept {
	
	r64_t values[9];
	i32_t result = nextReal64(9, values);
	if (result == 9) {
		outMatrix.set(values);
	}
	
	return result == 9;
}



bool GrCSVString::nextRGB(GrRGB &outColor) noexcept {
	
	r32_t values[3];
    i32_t result = nextReal32(3, values);
    if (result == 3) {
        outColor.set(values);
    }
    return result == 3;
}



bool GrCSVString::nextRGBA(GrRGBA &outColor) noexcept {
    
    r32_t values[4];
    i32_t result = nextReal32(4, values);
    if (result == 4) {
        outColor.set(values);
    }
    return result == 4;
}



bool GrCSVString::nextHSV(GrHSV &outColor) noexcept {
	
	r32_t values[3];
    i32_t result = nextReal32(3, values);
    if (result == 3) {
        outColor.set(values);
    }
    return result == 3;
}



bool GrCSVString::nextStr(char **outStr) noexcept {
	
	bool hasNext = next();
    if (hasNext == true && outStr != nullptr) {
        *outStr = mValueStr;
    }
    return hasNext;
}



bool GrCSVString::nextStr(i32_t maxLength, char *outStr) noexcept {

	char *str;
	
    if (nextStr(&str) == true) {
        if (strlen(str) >= maxLength) {
			return false;
		}
        strcpy(outStr, str);
        return true;
	}

    return false;
}



bool GrCSVString::nextString(GrString &outString) noexcept {

    char *str;
    
    if (nextStr(&str) == true) {
        outString.set(str);
        return true;
    }

    return false;
}
