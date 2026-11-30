//
//  GrLog.h
//  GrLib
//
//  Created by Roald Christesen on 24.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrLog_h__
#define __GrLog_h__



#include "stdio.h"
#include "stdint.h"
#include "GrTypes.h"
#include "GrFix.h"
#include "GrRGB.h"
#include "GrRGBA.h"
#include "GrMat3.h"
#include "GrVec3.h"



class GrMessage;
class GrSignal;



class GrLog {
	
private:
	FILE *ivStream = stderr;
	int32_t ivIndent = 0;
	int32_t ivTabWidth = 3;
	
public:
	GrLog() noexcept {}
	GrLog(FILE *stream) noexcept : ivStream(stream) {}
	GrLog(FILE *stream, int32_t indent) noexcept : ivStream(stream), ivIndent(indent) {}


	void putChar(int32_t c) const noexcept { fputc(c, ivStream); }
	void putStr(const char *str) const noexcept { if (str) fputs(str, ivStream); else fputs("NULL", ivStream); }
	void putStr(const std::string str) const noexcept { fputs(str.c_str(), ivStream); }

	void putColon() const noexcept { putStr(": "); }
	void putComma() const noexcept { putStr(", "); }
	void putHyphen() const noexcept { putStr(" - "); }
	void putCross() const noexcept { putStr(" x "); }
	void putNULL() const noexcept { putStr("NULL"); }
	void newLine() const noexcept { putStr("\n"); }
	
	void putLabel(const char *label) const noexcept { if (label) { putStr(label); putColon(); } }
	void putDataType(GrDataType dataType) const noexcept;
	void putBool(bool flag) const noexcept { putStr(flag ? "TRUE" : "FALSE"); }
	void putBoolYesNo(bool flag) const noexcept { putStr(flag ? "YES" : "NO"); }
	void putInt32(int32_t value) const noexcept { fprintf(ivStream, "%d", value); }
	void putInt32(int32_t value1, int32_t value2) const noexcept;
	void putInt32(int32_t value1, int32_t value2, int32_t value3) const noexcept;
	void putUInt32(uint32_t value) const noexcept { fprintf(ivStream, "%d", value); }
	void putUInt32(uint32_t value1, uint32_t value2) const noexcept;
	void putUInt32(uint32_t value1, uint32_t value2, uint32_t value3) const noexcept;
	void putUInt32Hex(uint32_t value) const noexcept { fprintf(ivStream, "0x%08d", value); }
	void putInt64(int64_t value) const noexcept { fprintf(ivStream, "%lld", value); }
	void putUInt64(uint64_t value) const noexcept { fprintf(ivStream, "%lld", value); }
	void putReal32(real32_t value) const noexcept;
	void putReal32(real32_t value1, real32_t value2) const noexcept;
	void putReal32(real32_t value1, real32_t value2, real32_t value3) const noexcept;
	void putReal32(const real32_t *values, int32_t n) const noexcept;
	void putReal64(real64_t value) const noexcept;
	void putReal64(real64_t value1, real64_t value2) const noexcept;
	void putReal64(real64_t value1, real64_t value2, real64_t value3) const noexcept;
	void putReal64(const real64_t *values, int32_t n) const noexcept;
	void putFourCC(fourcc_t value, const char *label = nullptr) const noexcept;
	void putFix(GrFix value, const char *label = nullptr) const noexcept;
	void putTime(gr_time_t time, const char *label = nullptr) const noexcept;
	void putSize(size_t size, const char *label = nullptr) const noexcept;
	void putVec2(const GrVec2f &vec, const char *label = nullptr) const noexcept;
	void putVec2(const GrVec2f *vec, const char *label = nullptr) const noexcept;
	void putVec3(const GrVec3f &vec, const char *label = nullptr) const noexcept;
	void putVec3(const GrVec3f *vec, const char *label = nullptr) const noexcept;
	void putRect(const GrRect &rect, const char *label = nullptr) const noexcept;
	void putMat3(const GrMat3f &matrix) const noexcept;
	void putQuickTimeTime(int64_t time) const noexcept;
	void putRational(GrRational value, const char *label = nullptr) const noexcept;
	void putURational(GrURational value, const char *label = nullptr) const noexcept;
	void putPtr(void *ptr) const noexcept { fprintf(ivStream, "%ld", (long)ptr); }

	void startLine(int32_t extraIndent = 0) const noexcept;
	void startLabel(const char *label, const char *defaultLabel = nullptr) const noexcept;
	void startLabelRight(const char *label, const char *defaultLabel = nullptr) noexcept;
	
	void right() noexcept { ivIndent++; }
	void left() noexcept { ivIndent--; }

	void str(const char *str) const noexcept;
	void str(const char *label, const char *str) const noexcept;
	void dataType(const char *label, GrDataType dataType) const noexcept;
	void boolean(const char *label, bool flag) const noexcept;
	void booleanYesNo(const char *label, bool flag) const noexcept;
	void int32(const char *label, int32_t value) const noexcept;
	void int32(const char *label, int32_t value1, int32_t value2) const noexcept;
	void int32(const char *label, int32_t value1, int32_t value2, int32_t value3) const noexcept;
	void uint32(const char *label, uint32_t value) const noexcept;
	void uint32(const char *label, uint32_t value1, uint32_t value2) const noexcept;
	void uint32(const char *label, uint32_t value1, uint32_t value2, uint32_t value3) const noexcept;
	void uint8Flags(const char *label, uint8_t flags) const noexcept;
	void uint16Flags(const char *label, uint16_t flags) const noexcept;
	void uint32Flags(const char *label, uint32_t flags) const noexcept;
	void uint32Hex(const char *label, uint32_t value) const noexcept;
	void int64(const char *label, int64_t value) const noexcept;
	void uint64(const char *label, uint64_t value) const noexcept;
	void real32(const char *label, real32_t value) const noexcept;
	void real32(const char *label, real32_t value1, real32_t value2) const noexcept;
	void real32(const char *label, real32_t value1, real32_t value2, real32_t value3) const noexcept;
	void real32(const char *label, const real32_t *values, int32_t n) const noexcept;
	void real64(const char *label, real64_t value) const noexcept;
	void real64(const char *label, real64_t value1, real64_t value2) const noexcept;
	void real64(const char *label, real64_t value1, real64_t value2, real64_t value3) const noexcept;
	void real64(const char *label, const real64_t *values, int32_t n) const noexcept;
	void flags32(const char *label, GrFlags32 flags) const noexcept;
	void fourCC(const char *label, fourcc_t value) const noexcept;
	void fix(const char *label, GrFix value) const noexcept;
	void time(const char *label, gr_time_t time) const noexcept;
	void size(const char *label, size_t size) const noexcept;
	void vec2(const char *label, const GrVec2f &vec) const noexcept;
	void vec2(const char *label, const GrVec2f *vec) const noexcept;
	void vec3(const char *label, const GrVec3f &vec) const noexcept;
	void vec3(const char *label, const GrVec3f *vec) const noexcept;
	void rect(const char *label, const GrRect &rect) const noexcept;
	void mat3(const char *label, const GrMat3f &matrix) const noexcept;
	void rgb(const char *label, const GrRGB &color) const noexcept;
	void quickTimeTime(const char *label, int64_t time) const noexcept;
	void rational(const char *label, GrRational value) const noexcept;
	void uRational(const char *label, GrURational value) const noexcept;
	void ptr(const char *label, void *ptr) const noexcept;

	
	void err(const char *label, gr_err_t errCode) const noexcept;
	void message(GrMessage *message) const noexcept;
};



void GrLogErr(FILE *stream, const char *label, gr_err_t errCode) noexcept;



#endif
