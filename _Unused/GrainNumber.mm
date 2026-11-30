//
//  GrainNumber.mm
//  GrainLib
//
//  Created by Roald Christesen on 17.06.17.
//  Copyright (c) 2017 Roald Christesen. All rights reserved.
//

#include "GrainNumber.h"

#include "GrainDataFile.h"
#include "GrainLog.h"
#include <cmath>



void GrainNumber::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {

	GrainLog log(stream, indent);
	
	log.str(name ? name : "GrainNumber");

	log.int32("integer size", getIntSize());
	log.int32("fractional size", getFractionalSize());

	char buffer[STR_BUFFER_SIZE];
	getStr(buffer);
	log.str("string", buffer);

	getBinaryStr(buffer);
	log.str("binary", buffer);

	log.real64("real64", getReal64());
}



bool GrainNumber::setInt64(int64_t value) noexcept {
	
	if (value < -99999999999999L || value > 99999999999999L) {
		nan();
		return false;
	}

	_ivBits = 0x0L;

	bool negative = value < 0;
	if (negative) {
		value = -value;
	}
	
	int32_t n = 0;		// Counts the digits
	while (value) {
		_ivBits >>= 4;
		_ivBits |= (value % 10) << 52;
		value /= 10;
		n++;
	}
	
	_ivBits |= (int64_t)n << 60;
	if (negative) {
		_ivBits |= (0x1UL << SIGN_BIT);
	}
	
	return true;

/*
	// Old version using sprintf
	char buffer[STR_BUFFER_SIZE];
	sprintf(buffer, "%lld", value);
	return setStr(buffer);
 */
}



bool GrainNumber::setReal80(real80_t value) noexcept {

	// TODO: Implementation without sprintf

	if (isnan(value)) {
		nan();
		return true;
	}
	

	int64_t iv = (int64_t)truncl(value);	// Integer part
	if (iv < -99999999999999L || iv > 99999999999999L) {
		nan();
		return false;
	}

	
	// Same code as in method setInt64
	
	_ivBits = 0x0L;
	
	bool negative = value < 0;
	if (negative) {
		value = -value;
		iv = -iv;
	}
	
	int32_t n = 0;		// Counts the digits
	int64_t ivt = iv;
	while (ivt) {
		_ivBits >>= 4;
		_ivBits |= (ivt % 10) << 52;
		ivt /= 10;
		n++;
	}
	
	_ivBits |= (int64_t)n << 60;
	if (negative) {
		_ivBits |= (0x1UL << SIGN_BIT);
	}
	

	// Fractional digits

	int32_t fn = 14 - n;
	
//	printf("........................................\n");
//	printf("value: %Lf\n", value);
//	printf("iv: %lld\n", iv);
//	printf("n: %d\n", n);
//	printf("fn: %d\n", fn);
	if (fn > 0) {
		static real80_t f[] = {
			1.0L,
			10.0L,
			100.0L,
			1000.0L,
			10000.0L,
			100000.0L,
			1000000.0L,
			10000000.0L,
			100000000.0L,
			1000000000.0L,
			10000000000.0L,
			100000000000.0L,
			1000000000000.0L,
			10000000000000.0L,
			100000000000000.0L
		};
//		printf("f: %Lf\n", f[fn]);
		int64_t fv = (value - iv) * f[fn];
//		printf("fv: %lld\n", fv);
		
		int32_t i = 0;
		int32_t shift = fn * 4 - 4;
//		printf("shift: %d\n", shift);
		int64_t fBits = 0x0L;
		while (fv) {
//			printf("   i: %d ... %lld\n", i, (fv % 10));
			fBits >>= 4;
			fBits |= (fv % 10) << shift;
//			printf("      fBits: 0x%llX\n", fBits);
			fv /= 10;
			i++;
		}
		
		if (i < fn) {
			fBits >>= (fn - i) * 4;
		}
		
		_ivBits |= fBits;
	}
	
//	writeLog("...");

	return true;
	
/*
	// Old version using sprintf
	char buffer[STR_BUFFER_SIZE];
	sprintf(buffer, "%.14Lf", value);
	return setStr(buffer);
 */
}



bool GrainNumber::setStr(const char *str) noexcept {

	bool result = false;
	
	uint64_t a = 0x0UL;
	uint64_t b = 0x0UL;
	bool started = false;
	bool aStarted = false;
	bool bStarted = false;
	int32_t aLength = 0;
	int32_t bLength = 0;
	bool sign = false;

	try {

		if (!str) {
			GRAIN_THROW(1);
		}
		
		int32_t i = 0;
		while (true) {
			
			char c = str[i++];

			if (c == 0)		// EOS
				GRAIN_THROW(Grain::SUCCESS);
			
			if (!started) {
				if ((c >= '0' && c <= '9') || c == '.') {
					started = true;
				}
				else if (c == ' ' || c == '\t') {
					continue;
				}
				else if (c == '-') {
					if (sign)	// Multiple signs
						GRAIN_THROW(1);
					sign = true;
					continue;
				}
				else
					GRAIN_THROW(1);
			}
			
			if (c == '-') {
				if (started)	// Multiple signs
					GRAIN_THROW(Grain::SUCCESS);
			}
			else if (c == '.') {
				if (bStarted)
					GRAIN_THROW(Grain::SUCCESS);
				bStarted = true;
				continue;
			}
			else if (c == ' ' || c == '\t') {
				if (started)
					GRAIN_THROW(Grain::SUCCESS);
			}
			else if (c < '0' || c > '9') {
				GRAIN_THROW(Grain::SUCCESS);
			}
			
			if (bStarted) {
				b <<= 4;
				b |= (uint64_t)(c - '0');
				bLength++;
				if (aLength + bLength >= MAX_DIGITS)
					GRAIN_THROW(Grain::SUCCESS);
			}
			else {
				if (!aStarted && c != '0')
					aStarted = true;
				
				if (aStarted) {
					a <<= 4;
					a |= (uint64_t)(c - '0');
					aLength++;
					if (aLength > MAX_DIGITS) {
						GRAIN_THROW(1);
					}
				}
			}
		}
	}
	catch (grain_err_t excValue) {

		if (excValue == 0) {

			_ivBits = (uint64_t)aLength << 60;

			if (sign)
				_ivBits |= 0x1UL << SIGN_BIT;

			if (aLength > 0)
				_ivBits |= a << 4 * (MAX_DIGITS - aLength);
			
			if (bLength > 0)
				_ivBits |= b << 4 * (MAX_DIGITS - aLength - bLength);
			
			result = true;
		}
	}

	return result;
}
				
				
				
bool GrainNumber::setString(const GrainString *string) noexcept {

	return string ? set(string->getUTF8StrPtr()) : false;
}

				
				
void GrainNumber::round(int32_t precision) noexcept {
	
	uint64_t mask[] = {
		0xFFFFFFFFFFFFFFF0UL,
		0xFFFFFFFFFFFFFF00UL,
		0xFFFFFFFFFFFFF000UL,
		0xFFFFFFFFFFFF0000UL,
		0xFFFFFFFFFFF00000UL,
		0xFFFFFFFFFF000000UL,
		0xFFFFFFFFF0000000UL,
		0xFFFFFFFF00000000UL,
		0xFFFFFFF000000000UL,
		0xFFFFFF0000000000UL,
		0xFFFFF00000000000UL,
		0xFFFF000000000000UL,
		0xFFF0000000000000UL
	};

	real80_t f[] = {
		1.0L,
		10.0L,
		100.0L,
		1000.0L,
		10000.0L,
		100000.0L,
		1000000.0L,
		10000000.0L,
		100000000.0L,
		1000000000.0L,
		10000000000.0L,
		100000000000.0L,
		1000000000000.0L,
	};


	if (precision >= 0 || precision <= 12) {

		setReal80(roundl(getReal80() * f[precision]) / f[precision]);
	
		int32_t index = getFractionalSize() - precision - 1;
		if (index >= 0 && index <= 12) {
			_ivBits &= mask[index];
		}
	}
}
				
				

void GrainNumber::clamp(const GrainNumber min, const GrainNumber max) noexcept {

	real80_t value = getReal80();

	real80_t minValue = min.getReal80();
	if (value < minValue)
		_ivBits = min._ivBits;

	real80_t maxValue = max.getReal80();
	if (value > maxValue)
		_ivBits = max._ivBits;
}
				
				
				
void GrainNumber::flip(const GrainNumber min, const GrainNumber max) noexcept {
					
	real80_t value = getReal80();
	real80_t minValue = min.getReal80();
	real80_t maxValue = max.getReal80();

	if (value > maxValue) {
		value = minValue + (value - maxValue);
		set(value);
	}
	else if (value < minValue) {
		value = maxValue - (minValue - value);
		set(value);
	}
}



int64_t GrainNumber::getInt64() const noexcept {

	int32_t intSize = getIntSize();
	int64_t intValue = 0L;
	
	int32_t shift = 13 * 4;
	for (int32_t i = 0; i < intSize; i++) {
		intValue *= 10;
		intValue += (_ivBits >> shift) & 0xFUL;
		shift -= 4;
	}

	return hasSign() ? -intValue : intValue;
}


				
real80_t GrainNumber::getReal80() const noexcept {

	const real80_t frcTable[] = {
		0,
		1.0L / 10,
		1.0L / 100,
		1.0L / 1000,
		1.0L / 10000,
		1.0L / 100000,
		1.0L / 1000000,
		1.0L / 10000000,
		1.0L / 100000000,
		1.0L / 1000000000,
		1.0L / 10000000000,
		1.0L / 100000000000,
		1.0L / 1000000000000,
		1.0L / 10000000000000,
		1.0L / 100000000000000
	};

	
	if (isNan())
		return GrainNumber::getReal80NAN();
	
	int32_t intSize = getIntSize();
	int32_t frcSize = getFractionalSize();

	uint64_t intValue = 0L;
	uint64_t frc = 0L;
	real80_t value = 0.0L;
	
	int32_t shift = 13 * 4;
	for (int32_t i = 0; i < intSize; i++) {
		intValue *= 10;
		intValue += (_ivBits >> shift) & 0xFUL;
		shift -= 4;
	}
	
	value = intValue;
	
	if (frcSize > 0) {
		for (int32_t i = 0; i < frcSize; i++) {
			frc *= 10;
			frc += (_ivBits >> shift) & 0xFUL;
			shift -= 4;
		}
	
		value += (real80_t)frc * frcTable[frcSize];
	}

	return hasSign() ? -value : value;
}



void GrainNumber::getStr(char *outStr) const noexcept {

	if (outStr) {

		if (isZero()) {
			outStr[0] = '0';
			outStr[1] = 0;
			return;
		}

		
		char *d = outStr;
		if (hasSign())
			*d++ = '-';

		int32_t shift = 13 * 4;
		int32_t intSize = getIntSize();
		if (intSize < 1) {
			*d++ = '0';
		}
		else {
			for (int32_t i = 0; i < intSize; i++) {
				*d++ = (char)((_ivBits >> shift) & 0xFUL) + '0';
				shift -= 4;
			}
		}
		
		int32_t frcSize = getFractionalSize();
		int32_t n = frcSize;
		
		for (int32_t i = 0; i < n; i++) {
			if (((_ivBits >> (i * 4)) & 0xFUL) == 0) {
				frcSize--;
			}
			else
				break;
		}

		if (frcSize > 0)
			*d++ = '.';

		for (int32_t i = 0; i < frcSize; i++) {
			*d++ = (char)((_ivBits >> shift) & 0xFUL) + '0';
			shift -= 4;
		}

		*d = 0;

		if (outStr[0] == '-' && outStr[1] == 0)
			outStr[0] = '0';
	}
}

				
				
void GrainNumber::getStr(char *outStr, int32_t fractionalSize) const noexcept {
					
	GrainNumber temp = *this;
	temp.round(fractionalSize);
	temp.getStr(outStr);
}

				

void GrainNumber::getBinaryStr(char *outStr) const noexcept {
	
	if (outStr) {

		char *d = outStr;

		uint64_t m = 0x1UL << 63;
		for (int32_t i = 0; i < 16 * 4; i++) {
			if (i && !(i % 4))
		 		*d++ = ' ';
			*d++ = (_ivBits & m) ? '1' : '0';
			 m >>= 1;
		}
		
		*d = 0;
	}
}



void GrainNumber::writeText(GrainDataFile *dataFile) const noexcept {

	if (dataFile) {
		
		char buffer[STR_BUFFER_SIZE];
		getStr(buffer);
		dataFile->writeStr(buffer);
	}
}

				
				
real80_t GrainNumber::getReal80NAN() noexcept {

	static bool mustInit = true;
	static real80_t value;
	
	if (mustInit)
		value = std::nanl("0");

	return value;
}



bool GrainNumber::test() {

	
	printf("GrainNumber::getReal80NAN(): %Lf\n", GrainNumber::getReal80NAN());

	
	{
		printf("Test GrainNumber - int32_t\n");

		GrainNumber number;
		for (int32_t i = INT_MIN; i < INT_MAX; i++) {
			
			if (!(i % 100000))
				printf("   i: %d\n", i);

			number.setInt32(i);
			if (number.getInt32() != i) {
				
				printf("   error: %d\n", i);
				exit(0);
			}
		}
	}

	
	{
		printf("Test GrainNumber - real80_t\n");

		GrainNumber n;
		
		int32_t length = 30000000;
		int32_t errCount = 0;
		for (int32_t i = 0; i < length; i++) {

			real80_t v = (real80_t)Grain::random(10000) * (real80_t)Grain::random(10000);
			if (Grain::randomBool())
				v = -v;

			n.setReal80(v);

			if (!(i % 10000))
				printf("   i: %d\n", i);

			char buffer1[100];
			n.getStr(buffer1);

			char buffer2[100];
			sprintf(buffer2, "%.15Lf", v);
			
			int c = strncmp(buffer1, buffer2, strlen(buffer1));
			if (c) {
				printf("%d: %s, %s ... %d\n", i, buffer1, buffer2, c);
				errCount++;
			}
		}

		printf("   %d error(s)\n", errCount);
	}

	return true;
}



