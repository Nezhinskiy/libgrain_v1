//
//  GrCSVString.h
//	GrLib
//
//  Created by Roald Christesen on 30.05.14.
//

#ifndef __GrCSVString_h__
#define __GrCSVString_h__

#include "Gr.h"
#include "GrString.h"
#include "GrVec2.h"
#include "GrMat3.h"



class GrFix;
class GrFlags;
class GrRGB;
class GrRGBA;
class GrHSV;



class GrCSVString {

public:
	enum {
		CONTINUE = 0,
		LINE_END,
		FIELD_END,
		
		MAX_VALUE_STR_LENGTH = 10000	// Todo: 10000 bytes ok?
	};

private:
	const char *mData = nullptr;
	i32_t mLength = 0;
	i32_t mPos = 0;
	bool mLineFinished = false;

	char mValueStr[MAX_VALUE_STR_LENGTH];	// Todo: Is dynamic allocation better?

	char mFieldDelimiter = ',';
	char mFieldQuote = '"';
	bool mFieldMode = false;
	bool mQuotedMode = false;
	bool mQuotedModeCheckEnd = false;
	bool mQuotedRestMode = false;
	bool mNonSpaceChar = false;
	i32_t mFieldIndex = 0;
	i32_t mFieldLength = -1;

	
public:
	GrCSVString() noexcept { setLine(nullptr); }
	GrCSVString(const char *str) noexcept { setLine(str); }
    GrCSVString(const GrString &string) noexcept { setLine(string.utf8()); }


	const char *getData() const noexcept { return mData; }
	i32_t length() const noexcept { return mLength; }
	i32_t pos() const noexcept { return mPos; }
	bool isLineFinished() const noexcept { return mLineFinished; }
	
	
	
	void setLine(const char *str) noexcept;
	bool skipKey() noexcept;

	void _resetField() noexcept;
	void _finishField(i32_t index) noexcept;

	i32_t pushChar(char c) noexcept;
	char *valueStr() noexcept { return mValueStr; }
	
	bool next() noexcept;
	bool nextBool(bool &outValue) noexcept;
	bool nextInt8(i8_t &outValue) noexcept;
	bool nextUInt8(u8_t &outValue) noexcept;
	bool nextInt16(i16_t &outValue) noexcept;
	bool nextUInt16(u16_t &outValue) noexcept;
	bool nextInt32(i32_t &outValue) noexcept;
	bool nextUInt32(u32_t &outValue) noexcept;
	bool nextInt64(i64_t &outValue) noexcept;
	bool nextReal32(r32_t &outValue) noexcept;
	i32_t nextReal32(i32_t n, r32_t *outValues) noexcept;
	bool nextReal64(r64_t &outValue) noexcept;
    i32_t nextReal64(i32_t n, r64_t *outValues) noexcept;
	bool nextFix(GrFix &outValue) noexcept;
	bool nextFlags(GrFlags &outFlags) noexcept;
	bool nextVec2(GrVec2f &outVec) noexcept;
	bool nextVec2(GrVec2d &outVec) noexcept;
	bool nextMat3(GrMat3f &outMatrix) noexcept;
	bool nextMat3(GrMat3d &outMatrix) noexcept;
	bool nextRGB(GrRGB &outColor) noexcept;
    bool nextRGBA(GrRGBA &outColor) noexcept;
	bool nextHSV(GrHSV &outColor) noexcept;
	bool nextStr(char **outStr) noexcept;
	bool nextStr(i32_t maxLength, char *outStr) noexcept;
    bool nextString(GrString &outString) noexcept;

	
	bool boolFromValueStr() noexcept { return atoi(mValueStr) != 0; }
	i8_t int8FromValueStr() noexcept { return atoi(mValueStr); }
	u8_t uInt8FromValueStr() noexcept { return (u8_t)atoi(mValueStr); }
	i16_t int16FromValueStr() noexcept { return (i16_t)atoi(mValueStr); }
	u16_t uInt16FromValueStr() noexcept { return (u16_t)atoi(mValueStr); }
	i32_t int32FromValueStr() noexcept { return (i32_t)atoi(mValueStr); }
	u32_t uInt32FromValueStr() noexcept { return (u32_t)atol(mValueStr); }
	i64_t int64FromValueStr() noexcept { return (i64_t)atoll(mValueStr); }
	r32_t real32FromValueStr() noexcept { return (r32_t)atof(mValueStr); }
	r64_t real64FromValueStr() noexcept { return (r64_t)atof(mValueStr); }
};



#endif  /* __GrCSVString_h__ */
