//
//  GrFix.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

#include "GrFix.h"
#include "GrString.h"


GrFix::GrFix(const GrString &string) noexcept {

    setStr(string.utf8());
}



bool GrFix::setStr(const char *str) noexcept {
	
	static const i64_t frcScale[] = {
		0L,
		100000000,
		10000000,
		1000000,
		100000,
		10000,
		1000,
		100,
		10,
		1
	};

	i64_t remembered = mValue;
	mValue = 0L;
	
	if (str) {
		i32_t len = (i32_t)strlen(str);
		if (len < 1)
			return mValue != remembered;
		
		bool decimalMark = false;
		bool negative = false;
		i64_t intValue = 0L;
		i64_t frcValue = 0L;
		i32_t intN = 0;
		i32_t frcN = 0;
		i32_t i = 0;
		if (str[0] == '-') {
			negative = true;
			i++;
		}


		while (i < len) {
            
			char c = str[i];

            if (GrString::charIsWhiteSpace(c)) {
                // Ignore white spaces.
            }
			else if (c >= '0' && c <= '9') {
				if (intN > 0)
					intValue *= 10;
				intValue += (i64_t)(c - '0');
				intN++;
			}
			else if (c == '.' || c == ',') {
				decimalMark = true;
				i++;
				break;
			}
			else {
				mValue = 0L;
				return mValue != remembered;
			}
			i++;
		}
		
		if (decimalMark) {
			while (i < len) {
				char c = str[i];
				if (c >= '0' && c <= '9') {
					if (frcN > 0)
						frcValue *= 10;
					frcValue += (i64_t)(c - '0');
					frcN++;
					if (frcN == 9)
						break;
				}
				else {
					mValue = 0L;
					return mValue != remembered;
				}
				i++;
			}
		}

		mValue = intValue * GR_FIX_FRC_SCALE + frcValue * frcScale[frcN];
		if (negative)
			mValue = -mValue;
	}

	return mValue != remembered;
}



void GrFix::toStr(char *outStr, i32_t strSize, i32_t precision) const noexcept {
    
	static const char *format[] = {
		"%.0f", "%.1f", "%.2f", "%.3f", "%.4f", "%.5f", "%.6f", "%.7f", "%.8f", "%.9f",
	};


	if (outStr) {
	
        if (precision < 0)
            precision = 0;
        else if (precision > GR_FIX_DECIMAL_PRECISION)
            precision = GR_FIX_DECIMAL_PRECISION;

        snprintf(outStr, strSize, format[precision], (r64_t)mValue / GR_FIX_SCALE);
		i32_t len = (i32_t)strlen(outStr);
		bool dotFound = false;
		i32_t dotPos = -1;
		i32_t frcDigitN = 0;
		for (i32_t i = 0; i < len; i++) {
			if (dotFound) {
				frcDigitN++;
			}
			if (outStr[i] == '.') {
				dotFound = true;
				dotPos = i;
			}
		}
		if (dotFound) {

			// Delete zeroes at end of string
			
			for (i32_t i = len - 1; i > 0; i--) {
				if (outStr[i] == '0') {
					outStr[i] = 0;
				}
				else if (outStr[i] == '.') {
					outStr[i] = 0;
					break;
				}
				else
					break;
			}
		}
	}
}



void GrFix::toString(GrString &outString, i32_t precision) const noexcept {

    char buffer[GrFix::STR_BUFFER_SIZE];
    toStr(buffer, GrFix::STR_BUFFER_SIZE, precision);
    outString.set(buffer);
}

