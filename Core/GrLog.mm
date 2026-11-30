//
//  GrLog.mm
//  GrLib
//
//  Created by Roald Christesen on 24.03.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#include "Gr.h"
#include "GrLog.h"
#include "GrMessage.h"
#include "GrTimeStamp.h"
#include "GrApp.h"
#include "GrCalendar.h"
#include "GrSignal.h"
#include <string>

#include <Cocoa/Cocoa.h>



void GrLog::putDataType(GrDataType dataType) const noexcept {
	putStr(Gr::dataTypeName(dataType));
}



void GrLog::putInt32(int32_t value1, int32_t value2) const noexcept {
	
	putInt32(value1); putComma();
	putInt32(value2);
}



void GrLog::putInt32(int32_t value1, int32_t value2, int32_t value3) const noexcept {
	
	putInt32(value1); putComma();
	putInt32(value2); putComma();
	putInt32(value3);
}



void GrLog::putUInt32(uint32_t value1, uint32_t value2) const noexcept {
	
	putUInt32(value1); putComma();
	putUInt32(value2);
}



void GrLog::putUInt32(uint32_t value1, uint32_t value2, uint32_t value3) const noexcept {
	
	putUInt32(value1); putComma();
	putUInt32(value2); putComma();
	putUInt32(value3);
}




void GrLog::putReal32(real32_t value) const noexcept {

	char buffer[100];
	sprintf(buffer, "%.6f", value);
	int32_t len = (int32_t)strlen(buffer);
	int32_t i = len - 1;
	while (i >= 0) {
		if (buffer[i] == '.') {
			buffer[i] = 0;
			break;
		}
		
		if (buffer[i] != '0') {
			buffer[i + 1] = 0;
			break;
		}
		
		i--;
	}
	
	fputs(buffer, ivStream);
}



void GrLog::putReal32(real32_t value1, real32_t value2) const noexcept {
	
	putReal32(value1); putComma();
	putReal32(value2);
}



void GrLog::putReal32(real32_t value1, real32_t value2, real32_t value3) const noexcept {
	
	putReal32(value1); putComma();
	putReal32(value2); putComma();
	putReal32(value3);
}


void GrLog::putReal32(const real32_t *values, int32_t n) const noexcept {

	if (values) {
		for (int32_t i = 0; i < n; i++) {
			if (i > 0)
				putComma();
			putReal32(values[i]);
		}
	}
}




void GrLog::putReal64(real64_t value) const noexcept {
	
	char buffer[100];
	sprintf(buffer, "%.8f", value);
	int32_t len = (int32_t)strlen(buffer);
	int32_t i = len - 1;
	while (i >= 0) {
		if (buffer[i] == '.') {
			buffer[i] = 0;
			break;
		}
		
		if (buffer[i] != '0') {
			buffer[i + 1] = 0;
			break;
		}
		
		i--;
	}
	
	fputs(buffer, ivStream);
}



void GrLog::putReal64(real64_t value1, real64_t value2) const noexcept {
	
	putReal64(value1); putComma();
	putReal64(value2);
}



void GrLog::putReal64(real64_t value1, real64_t value2, real64_t value3) const noexcept {
	
	putReal64(value1); putComma();
	putReal64(value2); putComma();
	putReal64(value3);
}



void GrLog::putReal64(const real64_t *values, int32_t n) const noexcept {
	
	if (values) {
		for (int32_t i = 0; i < n; i++) {
			if (i > 0)
				putComma();
				putReal64(values[i]);
		}
	}
}



void GrLog::putFourCC(fourcc_t value, const char *label) const noexcept {

	putLabel(label);

	char buffer[GR_FOURCC_STRING_LENGTH];
	Gr::fourCCToStr(value, buffer);
	putStr(buffer);
}



void GrLog::putFix(GrFix value, const char *label) const noexcept {
	
	putLabel(label);
	
	char buffer[GrFix::STR_BUFFER_SIZE];
	value.getStr(buffer);
	putStr(buffer);
}



void GrLog::putTime(gr_time_t time, const char *label) const noexcept {

	putLabel(label);

	char buffer[100];
	GrTimeStamp::timeStampToString(time, buffer);
	fputs(buffer, ivStream);
}



void GrLog::putSize(size_t size, const char *label) const noexcept {
	
	putLabel(label);
	
	char buffer[100];
	sprintf(buffer, "%zu", size);
	fputs(buffer, ivStream);
}



void GrLog::putVec2(const GrVec2f &vec, const char *label) const noexcept {
	
	if (label) {
		putStr(label);
		putColon();
	}

	putReal32(vec.ivX, vec.ivY);
}



void GrLog::putVec2(const GrVec2f *vec, const char *label) const noexcept {
	
	if (label) {
		putStr(label);
		putColon();
	}

	if (vec)
		putReal32(vec->ivX, vec->ivY);
	else
		putNULL();
}



void GrLog::putVec3(const GrVec3f &vec, const char *label) const noexcept {
	
	if (label) {
		putStr(label);
		putColon();
	}
	
	putReal32(vec.ivX, vec.ivY, vec.ivZ);
}



void GrLog::putVec3(const GrVec3f *vec, const char *label) const noexcept {
	
	if (label) {
		putStr(label);
		putColon();
	}

	if (vec)
		putReal32(vec->ivX, vec->ivY, vec->ivZ);
	else
		putNULL();
}



void GrLog::putRect(const GrRect &rect, const char *label) const noexcept {
	
	if (label) {
		putStr(label);
		putColon();
	}
	
	putReal32(rect.ivX); putComma();
	putReal32(rect.ivY); putComma();
	putReal32(rect.ivWidth); putComma();
	putReal32(rect.ivHeight);
}




void GrLog::putMat3(const GrMat3f &matrix) const noexcept {

	const real64_t *v = matrix.getPtr();
	startLine(1); putReal32(v[0], v[1], v[2]); newLine();
	startLine(1); putReal32(v[3], v[4], v[5]); newLine();
	startLine(1); putReal32(v[6], v[7], v[8]); newLine();
}



void GrLog::putQuickTimeTime(int64_t time) const noexcept {

	GrCalendar *calendar = GrApp::getCalendar();
	calendar->setByQTMovieTime(time);
	char dateTimeString[20];
	calendar->getDateTimeString(dateTimeString);
	
	fputs(dateTimeString, ivStream);
}



void GrLog::putRational(GrRational value, const char *label) const noexcept {
	
	putLabel(label);
	fprintf(ivStream, "%d/%d", value.ivNumerator, value.ivDenominator);
}



void GrLog::putURational(GrURational value, const char *label) const noexcept {

	putLabel(label);
	fprintf(ivStream, "%d/%d", value.ivNumerator, value.ivDenominator);
}



void GrLog::startLine(int32_t extraIndent) const noexcept {
	
	for (int32_t i = 0; i < (ivIndent + extraIndent) * ivTabWidth; i++)
		putChar(' ');
}



void GrLog::startLabel(const char *label, const char *defaultLabel) const noexcept {

	startLine();
	if (!label)
		label = defaultLabel;
	if (label) {
		putStr(label);
		putColon();
	}
}



void GrLog::startLabelRight(const char *label, const char *defaultLabel) noexcept {
	
	startLine();
	if (!label)
		label = defaultLabel;
	if (label) {
		putStr(label);
		newLine();
		right();
	}
}



void GrLog::str(const char *str) const noexcept {
	
	if (str) {
		startLine();
		putStr(str);
		newLine();
	}
}



void GrLog::str(const char *label, const char *str) const noexcept {
	
	startLabel(label);
	putStr(str);
	newLine();
}



void GrLog::dataType(const char *label, GrDataType dataType) const noexcept {
	
	startLabel(label);
	putDataType(dataType);
	newLine();
}



void GrLog::boolean(const char *label, bool flag) const noexcept {
	
	startLabel(label);
	putBool(flag);
	newLine();
}



void GrLog::booleanYesNo(const char *label, bool flag) const noexcept {
	
	startLabel(label);
	putBoolYesNo(flag);
	newLine();
}



void GrLog::int32(const char *label, int32_t value) const noexcept {
	
	startLabel(label);
	putInt32(value);
	newLine();
}



void GrLog::int32(const char *label, int32_t value1, int32_t value2) const noexcept {
	
	startLabel(label);
	putInt32(value1, value2);
	newLine();
}



void GrLog::int32(const char *label, int32_t value1, int32_t value2, int32_t value3) const noexcept {
	
	startLabel(label);
	putInt32(value1, value2, value3);
	newLine();
}



void GrLog::uint32(const char *label, uint32_t value) const noexcept {
	
	startLabel(label);
	putUInt32(value);
	newLine();
}



void GrLog::uint32(const char *label, uint32_t value1, uint32_t value2) const noexcept {
	
	startLabel(label);
	putUInt32(value1, value2);
	newLine();
}



void GrLog::uint32(const char *label, uint32_t value1, uint32_t value2, uint32_t value3) const noexcept {
	
	startLabel(label);
	putInt32(value1, value2, value3);
	newLine();
}



void GrLog::uint32Flags(const char *label, uint32_t flags) const noexcept {
	
	startLabel(label);
	for (int32_t i = 31; i >= 0; i--) {
		putChar(flags & (0x1 << i) ? '1' : '0');
		if ((i % 8) == 0)
			putChar(' ');
	}
	newLine();
}



void GrLog::uint8Flags(const char *label, uint8_t flags) const noexcept {
	
	startLabel(label);
	for (int32_t i = 7; i >= 0; i--) {
		putChar(flags & (0x1 << i) ? '1' : '0');
	}
	newLine();
}



void GrLog::uint16Flags(const char *label, uint16_t flags) const noexcept {
	
	startLabel(label);
	for (int32_t i = 15; i >= 0; i--) {
		putChar(flags & (0x1 << i) ? '1' : '0');
		if ((i % 8) == 0)
			putChar(' ');
	}
	newLine();
}




void GrLog::uint32Hex(const char *label, uint32_t value) const noexcept {
	
	startLabel(label);
	putUInt32Hex(value);
	newLine();
}



void GrLog::int64(const char *label, int64_t value) const noexcept {
	
	startLabel(label);
	putInt64(value);
	newLine();
}



void GrLog::uint64(const char *label, uint64_t value) const noexcept {
	
	startLabel(label);
	putUInt64(value);
	newLine();
}



void GrLog::real32(const char *label, real32_t value) const noexcept {

	startLabel(label);
	putReal32(value);
	newLine();
}



void GrLog::real32(const char *label, real32_t value1, real32_t value2) const noexcept {
	
	startLabel(label);
	putReal32(value1, value2);
	newLine();
}



void GrLog::real32(const char *label, real32_t value1, real32_t value2, real32_t value3) const noexcept {
	
	startLabel(label);
	putReal32(value1, value2, value3);
	newLine();
}



void GrLog::real32(const char *label, const real32_t *values, int32_t n) const noexcept {
	
	if (n > 0 && values) {

		startLabel(label);
		for (int32_t i = 0; i < n; i++) {
			if (i > 0)
				putComma();
			putReal32(values[i]);
		}
		newLine();
	}
}



void GrLog::real64(const char *label, real64_t value) const noexcept {
	
	startLabel(label);
	putReal64(value);
	newLine();
}



void GrLog::real64(const char *label, real64_t value1, real64_t value2) const noexcept {
	
	startLabel(label);
	putReal64(value1, value2);
	newLine();
}



void GrLog::real64(const char *label, real64_t value1, real64_t value2, real64_t value3) const noexcept {
	
	startLabel(label);
	putReal64(value1, value2, value3);
	newLine();
}



void GrLog::real64(const char *label, const real64_t *values, int32_t n) const noexcept {
	
	if (n > 0 && values) {
		
		startLabel(label);
		for (int64_t i = 0; i < n; i++) {
			if (i > 0)
				putComma();
				putReal32(values[i]);
		}
		newLine();
	}
}



void GrLog::flags32(const char *label, GrFlags32 flags) const noexcept {
	
	startLabel(label);
	for (int32_t i = 31; i >= 0; i--) {
		putChar(flags.hasFlag(0x1 << i) ? '1' : '0');
		if ((i % 8) == 0)
			putChar(' ');
	}
	newLine();
	newLine();
}



void GrLog::fourCC(const char *label, fourcc_t value) const noexcept {
	
	startLabel(label);
	putFourCC(value);
	newLine();
}



void GrLog::fix(const char *label, GrFix value) const noexcept {
	
	startLabel(label);
	putFix(value);
	newLine();
}



void GrLog::time(const char *label, gr_time_t time) const noexcept {

	startLabel(label);
	putTime(time);
	newLine();
}



void GrLog::size(const char *label, size_t size) const noexcept {
	
	startLabel(label);
	putSize(size);
	newLine();
}



void GrLog::vec2(const char *label, const GrVec2f &vec) const noexcept {

	startLabel(label);
	putVec2(vec);
	newLine();
}



void GrLog::vec2(const char *label, const GrVec2f *vec) const noexcept {
	
	startLabel(label);
	putVec2(vec);
	newLine();
}



void GrLog::vec3(const char *label, const GrVec3f &vec) const noexcept {
	
	startLabel(label);
	putVec3(vec);
	newLine();
}



void GrLog::vec3(const char *label, const GrVec3f *vec) const noexcept {
	
	startLabel(label);
	putVec3(vec);
	newLine();
}



void GrLog::rect(const char *label, const GrRect &rect) const noexcept {
	
	startLabel(label);
	putRect(rect);
	newLine();
}



void GrLog::mat3(const char *label, const GrMat3f &matrix) const noexcept {
	
	startLabel(label);
	newLine();
	putMat3(matrix);
}



void GrLog::rgb(const char *label, const GrRGB &color) const noexcept {

	real32(label, color.ivComp, 3);
}



void GrLog::quickTimeTime(const char *label, int64_t time) const noexcept {
	
	startLabel(label);
	putQuickTimeTime(time);
	newLine();
}



void GrLog::rational(const char *label, GrRational value) const noexcept {
	
	startLabel(label);
	putRational(value);
	newLine();
}



void GrLog::uRational(const char *label, GrURational value) const noexcept {
	
	startLabel(label);
	putURational(value);
	newLine();
}



void GrLog::ptr(const char *label, void *ptr) const noexcept {
	
	startLabel(label);
	putPtr(ptr);
	newLine();
}



void GrLog::err(const char *label, gr_err_t errCode) const noexcept {
	
	startLabel(label);
	putStr(Gr::getErrString(errCode));
	putChar(' ');
	putChar('[');
	putInt32(errCode);
	putChar(']');
	newLine();
}



void GrLog::message(GrMessage *message) const noexcept {

	if (message) {

		char buffer[500];
		message->getString(500, buffer);
		startLine();
		putStr(buffer);
		newLine();
	}
}



void GrLogErr(FILE *stream, const char *label, gr_err_t errCode) noexcept {
	
	GrLog log(stream, 0);
	log.err(label, errCode);
}


