//
//  GrString.cpp
//  GrLib
//
//  Created by Roald Christesen on 13.02.16.
//

#include "GrString.h"
#include "GrByteData.h"
#include "GrFile.h"


const char *GrString::gEmptyData = "";
const GrString GrString::gEmptyString;



/**
 *  @brief Constructs an empty GrString with a capacity of 32 bytes.
 */
GrString::GrString() noexcept {

    checkCapacity(32);
}



/**
 *  @brief Constructs an empty GrString with user-defined capacity.
 *
 *  @param capacity The default capacity, measured in bytes. Values below 32 result in a capacity of 32 bytes.
 *  @note If the specified capacity is below 32, a capacity of 32 bytes is used.
 */
GrString::GrString(i32_t capacity) noexcept {
    
    checkCapacity(MAX(capacity, 32));
}



/**
 *  @brief Constructs a GrString with a copy of a given C-string.
 *
 *  @param str A pointer to a C-string. A nullptr results in an empty string with a default capacity of 32 bytes.
 */
GrString::GrString(const char *str) noexcept {

    if (!str) {
        checkCapacity(32);
    }
    else {
        i32_t length = (i32_t)strlen(str);
        checkCapacity(GR_MAX(length, 32));
        append(str);
    }
}



/**
 *  @brief Constructs a GrString with a copy of a given C-string, limited to a maximum length.
 *
 *  @param str A pointer to a C-string. A nullptr results in an empty string with a default capacity of 32 bytes.
 *  @param maxLength Limits the length of the resulting string. If the length of the input string exceeds maxLength, it will be truncated.
 */
GrString::GrString(const char *str, i32_t maxLength) noexcept {

    if (!str) {
        checkCapacity(32);
    }
    else {
        checkCapacity(MAX(maxLength + 1, 32));
        setByBuffer(str, maxLength);
    }
}



/**
 *  @brief Constructs a GrString as a copy of another GrString.
 *
 *  @param string A reference to the string which should be copied. The original string is not modified.
 */
GrString::GrString(const GrString &string) noexcept {

    checkCapacity(GR_MAX(string.length(), 32));
    append(string.utf8());
}



/**
 *  @brief Constructs a GrString with a substring of another GrString.
 *
 *  @param string The source GrString from which to extract the substring.
 *  @param index The character index of the substring.
 *  @param length The character length of the substring.
 */
GrString::GrString(const GrString &string, i32_t index, i32_t length) noexcept {

    string.subString(index, index + length - 1, *this);
}



GrString::~GrString() noexcept {

    _free();
}



void GrString::print(FILE *stream) const {
    
    fprintf(stream, "GrString: length: %d, byteLength: %d, retainCount: %d\n", length(), byteLength(), retainCount());
    
    i32_t symbolIndex = 0;
    i32_t symbolLength = 0;
    
    if (toSymbolRange(0, 128, symbolIndex, symbolLength)) {
        char buffer[symbolLength + 1];
        memcpy(buffer, mData, symbolLength);
        buffer[symbolLength] = 0;
        fprintf(stream, "%s", buffer);
        if (length() > 128) {
            fprintf(stream, "... %d more UTF-8 characters", length() - 128);
        }
        fprintf(stream, "\n");
    }
}



/**
 *  @brief Check if string is valid UTF-8.
 *
 *  @param [out] outSymbolIndex In case of invalid UTF-8, this variable contains the symbolIndex where coding was incorrect.
 *
 *  @return true if valid UTF-8.
 */
bool GrString::isValid(i32_t *outSymbolIndex) const noexcept {

	if (mData != nullptr) {
		i32_t symbolIndex = 0;

        while (symbolIndex < mDataLength) {
            i32_t symbolLength = GrString::utf8ValidSymbolLength((u8_t *)&mData[symbolIndex]);
        
            if (symbolLength < 1) {
                if (outSymbolIndex != nullptr) {
                    *outSymbolIndex = symbolIndex;
                }
                return false;
            }
			
            symbolIndex += symbolLength;
		}

        if (outSymbolIndex != nullptr) {
            *outSymbolIndex = symbolIndex;
        }
        return true;
	}
	
    return false;
}



/**
 *  @brief Check all chars are pure 7 bit ASCII.
 *
 *  @return true if all chars are 7 bit ASCII.
 */
bool GrString::isAscii() const noexcept {

    if (mData != nullptr && mDataLength > 0) {
 
        auto p = (u8_t *)mData;
        i32_t n = mDataLength;

        while (n--) {
            if (*p & 0x80) {
                return false;
            }
        }

        return true;
    }
    
    return false;
}



/**
 *  @brief Check if string represents a valid natural or real number.
 *
 *  @return true if string represents a valid natural or real number.
 */
bool GrString::isValidNumber() const noexcept {

    if (mData == nullptr || mData[0] == 0) {
        // Empty string is not a valid number.
        return false;
    }

    i32_t i = 0;
    i32_t length = (i32_t)strlen(mData);

    // Check for optional sign.
    if (isSignChar(mData[i])) {
        i++;
    }

    // Check for digits before the decimal point.
    while (i < length && isDigit(mData[i])) {
        i++;
    }

    // Check for optional decimal point.
    if (i < length && mData[i] == '.') {
        i++;
    }

    // Check for digits after the decimal point.
    while (i < length && isDigit(mData[i])) {
        i++;
    }

    // Check for optional exponent part.
    if (i < length && isExponentChar(mData[i])) {
        i++;

        // Check for optional sign after the exponent character.
        if (i < length && isSignChar(mData[i])) {
            i++;
        }

        // Check for digits in the exponent part.
        while (i < length && isDigit(mData[i])) {
            i++;
        }
    }

    // The string is valid if we have consumed the entire input.
    return i == length;
}



/**
 *  @brief Check if string starts and ends with double quotes.
 *
 *  @return true, if string starts and ends with double quotes.
 */
bool GrString::isQuoted() const noexcept {
    
    return mData && mDataLength > 1 && mData[0] == '"' && mData[mDataLength - 1] == '"';
}



/**
 *  @brief Check if a index is in a valid range.
 *
 *  @param index The index to check.
 *
 *  @return true if index is within a valid range.
 */
bool GrString::isIndexInRange(i32_t index) const noexcept {
    
    return mData && index >= 0 && index < mLength;
}



/**
 *  @brief Check if a symbol index is in a valid range.
 *
 *  @param symbolIndex The symbol index to check.
 *
 *  @return true if symbolIndex is within a valid range.
 */
bool GrString::isSymbolIndexRange(i32_t symbolIndex) const noexcept {
    
    return mData && symbolIndex >= 0 && symbolIndex < mDataLength;
}



/**
 *  @brief Convert a index to a symbol index.
 *
 *  @param index The index to be converted.
 *
 *  @return The corresponding symbol index for the given index or -1, if the provided index is out of range.
 */
i32_t GrString::indexToSymbolIndex(i32_t index) const noexcept {
	
    if (!isIndexInRange(index)) {
        return -1;
    }
	
	i32_t symbolIndex = 0;

    for (i32_t i = 0; i < index; i++) {

        i32_t sequenceLength = symbolLengthAtSymbolIndex(symbolIndex);
        if (sequenceLength < 1)
			return -2;
		
        symbolIndex += sequenceLength;
	}
	
	return symbolIndex;
}



/**
 *  @brief Convert a symbol index to an index.
 *
 *  @param symbolIndex The symbol index to be converted.
 *
 *  @return The corresponding index for the given symbol index or -1 if the provided symbol index is out of range.
 */
i32_t GrString::indexFromSymbolIndex(i32_t symbolIndex) const noexcept {
	
    if (mData == nullptr || symbolIndex >= mDataLength) {
        return -1;
    }
	
	i32_t index = 0;

    for (i32_t i = 0; i < symbolIndex; ) {
		i32_t sequenceLength = symbolLengthAtSymbolIndex(i);
	
        if (sequenceLength < 1)
			return -2;

		i += sequenceLength;
        index++;
	}
	
	return index;
}



/**
 *  @brief Get the length of a UTF-8 coded symbol.
 *
 *  @param symbolIndex The index (in memory) where the symbol data starts.
 *
 *  @return The length of the symbol in bytes or 0 if the symbol cannot be decoded or symbolIndex is out of range.
 */
i32_t GrString::symbolLengthAtSymbolIndex(i32_t symbolIndex) const noexcept {
	
	return isSymbolIndexRange(symbolIndex) == true ? symbolLengthByStartByte(mData[symbolIndex]) : 0;
}



/**
 *  @brief Get the number of bytes for an UTF-8 symbol.
 *
 *  @param startByte The starting char of the UTF-8 code sequence.
 *
 *  @return The length in bytes or 0 if startByte not represents a unicode start byte..
 */
i32_t GrString::symbolLengthByStartByte(u8_t startByte) noexcept {
	
    if (startByte < 128) {
        return 1;
    }
    else {
        
        // Back order due to mask operation
        
        if ((startByte >> 5) == 0b110) {
            return 2;
        }
        else if ((startByte >> 4) == 0b1110) {
            return 3;
        }
        else if ((startByte >> 3) == 0b11110) {
            return 4;
        }
        else {
            return 0;
        }
    }
}



/**
 *  @brief Get the number of characters in a given C-string.
 *
 *  A character is a multi length encoded UTF-8 sequence.
 *
 *  @param str Pointer to a C-string.
 *
 *  @return The number of characters in str or -1 if str is a null pointer or contains invalid UTF-8 encoding.
 */
i32_t GrString::stringLengthOfStr(const char *str) noexcept {

    if (str == nullptr) {
        return -1;
    }
    else {
        
        i32_t n = (i32_t)strlen(str);
        i32_t length = 0;
        
        for (i32_t symbolIndex = 0; symbolIndex < n; ) {

            i32_t symbolLength = GrString::symbolLengthByStartByte(str[symbolIndex]);
            if (symbolLength < 1) {
                return -1;	// UTF-8 sequence error.
            }
            
            symbolIndex += symbolLength;
            length++;
        }
        
        return length;
    }
}



/**
 *  @brief Check if a given character at a specific index represents a whitespace character.
 *
 *  @param index The index of the character to test.
 *
 *  @return true, if character represents a white space character.
 */
bool GrString::isSpaceAtIndex(i32_t index) const noexcept {
    
    if (mData != nullptr) {
        const char *data = utf8AtIndex(index);
        if (data != nullptr) {
            return utf8IsWhiteSpace(data);
        }
    }
    
    return false;
}



/**
 *  @brief Clamp given index and length values for accessing parts of the string.
 *
 *  @param [in,out] index - A given index. The resulting index will be updated.
 *  @param [in,out] length - A given length. The resulting length will be updated.
 *
 *  @return true, if the provided index and length values could be clamped to represent a valid part of the string.
 */
bool GrString::clampRange(i32_t &index, i32_t &length) const noexcept {

	if (mData != nullptr) {

		if (index < mLength && length > 0) {

			if (index < 0) {
				length += index;
				index = 0;
			}

			i32_t maxLength = mLength - index;

            if (length > maxLength)
				length = maxLength;

			return length > 0;
		}
	}
	
	length = 0;

    return false;
}



/**
 *  @brief Converts a range from character space to symbol space.
 *
 *  @param index An index in character space.
 *  @param length A length in character space.
 *  @param [out] outSymbolIndex The resulting index in symbol space.
 *  @param [out] outSymbolLength The resulting length in symbol space.
 *
 *  @return true on success.
 */
bool GrString::toSymbolRange(i32_t index, i32_t length, i32_t &outSymbolIndex, i32_t &outSymbolLength) const noexcept {

	if (clampRange(index, length)) {

        outSymbolIndex = indexToSymbolIndex(index);
        
		i32_t lastIndex = index + length - 1;
		i32_t lastSymbolIndex = indexToSymbolIndex(lastIndex);
		i32_t lastSymbolLength = symbolLengthAtSymbolIndex(lastSymbolIndex);

		if (isSymbolIndexRange(outSymbolIndex)) {
            outSymbolLength = (lastSymbolIndex + lastSymbolLength) - outSymbolIndex;
            return outSymbolLength > 0;
		}
	}
	
	return false;
}



/**
 *  @brief Count whitespace characters at the head.
 *
 *  @return Number of whitespaces or a negative error code.
 */

i32_t GrString::whiteSpaceHead() const noexcept {

    if (mData == nullptr) {
        return -1;  // Return error code.
    }

    i32_t symbolIndex = 0;
    i32_t n = 0;    // Whitespaces counter.

    char *p = mData;

    while (*p != 0) {
        i32_t symbolLength = symbolLengthAtSymbolIndex(symbolIndex);
        if (symbolLength < 1) {
            return -1;  // Error code.
        }

        if (!utf8IsWhiteSpace(p)) {
            return n;
        }

        n++;

        // Check if there is an EOS in the symbol data!
        // Should never occure in correct strings.
        for (i32_t i = 1; i < symbolLength; i++) {
            p++;
            if (*p == 0) {
                return -1;  // Return error code.
            }
        }

        p++;
        symbolIndex += symbolLength;
    }

    return n;
}



/**
 *  @brief Count whitespace characters at the tail.
 *
 *  @return Number of whitespaces or a negative error code.
 */
i32_t GrString::whiteSpaceTail() const noexcept {
    
    // Todo: Must be optimized by looking for white spaces from the tail side.
    
    if (mData == nullptr) {
        return -1;  // Return error code.
    }

    i32_t symbolIndex = 0;
    i32_t n = 0;    // Whitespaces counter.

    char *p = mData;

    while (*p != 0) {
        i32_t symbolLength = symbolLengthAtSymbolIndex(symbolIndex);
        if (symbolLength < 1) {
            return -1;  // Error code.
        }

        if (utf8IsWhiteSpace(p)) {
            n++;
        }
        else {
            n = 0;  // Restart counting
        }
        
        // Check if there is an EOS in the symbol data!
        // Should not occure in correct strings.
        // Coould occure incorrect data.
        for (i32_t i = 1; i < symbolLength; i++) {
            p++;
            if (*p == 0) {
                return -1;  // Return error code.
            }
        }

        p++;
        symbolIndex += symbolLength;
    }

    return n;
}



/**
 *  @brief Empty the string.
 */
void GrString::clear() noexcept {
	
	mDataLength = mLength = 0;
    if (mData != nullptr) {
        mData[0] = 0;
    }
}



/**
 *  @brief Set the content of the string using a C-string.
 *
 *  @param str A pointer to a C-string.
 *  @return true if the method succeeded.
 *
 *  @notice If str is a nullptr, the string will be empty.
 */
bool GrString::set(const char *str) noexcept {

	clear();
	return append(str);
}



/**
 *  @brief Set the content of the string using a CFStringRef.
 *
 *  @param cfString A Core Foundation String Reference.
 *  @return true if the method succeeded.
 *
 *  @notice If cfString is a nullptr, the string will be empty.
 */
bool GrString::set(const CFStringRef cfString) noexcept {

	clear();
	return cfString != nullptr ? append([(__bridge NSString *)cfString UTF8String]) : true;
}



/**
 *  @brief Set the content of the string using a NSString.
 *
 *  @param nsString A pointer to a NSString.
 *  @return true if the method succeeded.
 *
 *  @notice If nsString is a nullptr, the string will be empty.
 */
bool GrString::set(const NSString *nsString) noexcept {

    clear();
    return nsString != nullptr ? append([nsString UTF8String]) : true;
}



/**
 *  @brief Set the string to be a substring of another string.
 *
 *  @param string The string, from which the substring is be taken.
 *  @param index The index of the first character of the substring.
 *  @param length The length of the substring.
 *
 *  @return true if the method succeeded.
 *
 *  @notice Parameters index and length will be internally clamped to a useful range.
 */
bool GrString::set(const GrString &string, i32_t index, i32_t length) noexcept {

    if (&string != this) {
        if (string.subString(index, index + length - 1, *this) == length) {
            return true;
        }
	}
	
	return false;
}



/**
 *  @brief Set the content of the string to match another string.
 *
 *  @param string The source string.
 *  @return true if the method succeeded.
 */
bool GrString::set(const GrString &string) noexcept {
	
	return set(string, 0, string.length());
}



/**
 *  @brief Set the content of the string to match another string.
 *
 *  @param string A pointer to the source string.
 *  @return true if the method succeeded.
 */
bool GrString::set(const GrString *string) noexcept {
	
	if (string != nullptr) {
		clear();
		return true;
	}
    else {
        return set(*string, 0, string->length());
    }
}



/**
 *  @brief Set the content of the string by a char buffer.
 *
 *  @param buffer A pointer to the buffer containing the chars.
 *  @param start Index to the first char in buffer.
 *  @param end Index to the last char in buffer.
 *  @return true if the method succeeded.
 */
bool GrString::setByBuffer(const char *buffer, i32_t start, i32_t end) noexcept {

    if (start < 0 || end < start) {
        clear();
        return false;
    }
    else {
        return setByBuffer(&buffer[start], end - start + 1);
    }
}



/**
 *  @brief Set the content of the string by a char buffer.
 *
 *  @param buffer A pointer to the buffer containing the chars.
 *  @param length Number of chars to be copied.
 *  @return true if the method succeeded.
 */
bool GrString::setByBuffer(const char *buffer, i32_t length) noexcept {

    if (buffer == nullptr || length < 1) {
        clear();
        return true;
    }
    else {
        i32_t l = 0;
        const char *p = buffer;
        while (*p++ != 0) {
            l++;
            if (l >= length) {
                break;
            }
        }
        length = l;
        
        if (checkCapacity(length)) {
            memcpy(mData, buffer, length);
            mData[length] = 0;
            mDataLength = (i32_t)strlen(mData);
            mLength = stringLengthOfStr(mData);
            return true;
        }
        else {
            return false;
        }
    }
}



/**
 *  @brief Set the content of the string by data.
 *
 *  @param byteData A pointer to the data containing the chars.
 *  @param length Number of chars to be copied.
 *  @return true if the method succeeded.
 */
bool GrString::setByByteData(const GrByteData *byteData, i32_t length) noexcept {

    if (byteData) {
        return setByBuffer((char *)byteData->data(), length);
    }
    else {
        return false;
    }
}



/**
 *  @brief Set the content using a format similar to the C-function printf.
 *
 *  @param maxLength The maximum length of the resulting string.
 *  @return true if the method succeeded.
 */
bool GrString::setFormatted(i32_t maxLength, const char *format, ...) noexcept {

    if (maxLength < 128) {
        maxLength = 128;
    }

    // Buffer to hold the formatted string.
    char buffer[maxLength];
    
    // Initialize the variadic argument list.
    va_list args;
    va_start(args, format);
    
    // Format the string using snprintf.
    i32_t len = std::vsnprintf(buffer, sizeof(buffer), format, args);
    
    // Cleanup the argument list.
    va_end(args);
    
    if (len >= 0 && len < static_cast<int>(sizeof(buffer))) {
        return set(buffer);
    }
    else {
        return false;
    }
}



/**
 *  @brief Appends to the content using a format similar to the C-function printf.
 *
 *  @param maxLength The maximum length of the resulting string.
 *  @return true if the method succeeded.
 */
bool GrString::appendFormatted(i32_t maxLength, const char *format, ...) noexcept {
    
    if (maxLength < 128) {
        maxLength = 128;
    }

    // Buffer to hold the formatted string.
    char buffer[maxLength];
    
    // Initialize the variadic argument list.
    va_list args;
    va_start(args, format);
    
    // Format the string using snprintf
    i32_t len = std::vsnprintf(buffer, sizeof(buffer), format, args);
    
    // Cleanup the argument list.
    va_end(args);
    
    if (len >= 0 && len < static_cast<int>(sizeof(buffer))) {
        return append(buffer);
    }
    else {
        return false;
    }
}



/**
 *  @brief Append a character at the end of the string.
 *
 *  @param c The character code to append.
 *  @return true if the method succeeded.
 *
 *  @notice Only 7-bit ASCII characters can be appended.
 */
bool GrString::appendChar(char c) noexcept {

    if (c <= 0) {
        // Not a 7 bit Ascii code.
        return false;
    }
    
    if (_checkExtraCapacity(1)) {
		
        mData[mDataLength] = c;
		mData[mDataLength + 1] = 0;
		mDataLength++;
		mLength++;

        return true;
	}
    
    return false;
}



/**
 *  Todo: Documentation
 */
bool GrString::appendChars(char c, i32_t n) noexcept {
    
    if (c <= 0) {
        // Not a 7 bit Ascii code.
        return false;
    }

    if (n < 1) {
        // Nothing to append.
        return false;
    }

    if (_checkExtraCapacity(n)) {

        for (i32_t i = 0; i < n; i++) {
            mData[mDataLength + i] = c;
        }

        mData[mDataLength + n] = 0;
        mDataLength += n;
        mLength += n;

        return true;
    }

    return false;
}



/**
 *  Todo: Documentation
 */
bool GrString::append(const char *str) noexcept {
	
	if (str != nullptr) {
	
		i32_t length = (i32_t)strlen(str);

        if (length > 0) {
            if (_checkExtraCapacity(length + 1)) {
				memcpy(&mData[mDataLength], str, length);
				mData[mDataLength + length] = 0;
                mDataLength = mDataLength + length; // (i32_t)strlen(mData);
				mLength = stringLengthOfStr(mData);
				return true;
			}
		}
	}
	
	return false;
}



/**
 *  Todo: Documentation
 */
bool GrString::append(const char *str, i32_t length) noexcept {
    
    if (str != nullptr) {
    
        length = Gr::minOfInt32((i32_t)strlen(str), length);
        
        if (length > 0) {
            if (_checkExtraCapacity(length + 1)) {
                memcpy(&mData[mDataLength], str, length);
                mData[mDataLength + length] = '\0'; // EOS
                mDataLength = mDataLength + length;
                mLength = stringLengthOfStr(mData);
                return true;
            }
        }
    }
    
    return false;
}



/**
 *  Todo: Documentation
 */
bool GrString::append(const GrString &string) noexcept {
	
	return append(string.utf8());
}



/**
 * @brief Append a substring from another string.
 *
 * This function appends a substring from the specified string to the current string.
 *
 * @param string The string from which a substring will be taken.
 * @param start The index of the first character of the substring to append.
 * @param end The index of the last character of the substring to append.
 *
 * @return true if at least one character could be successfully appended, false otherwise.
 *
 * @note The substring to be appended includes the character at the 'start' index
 *       and continues up to the character at the 'end' index.
 *
 * @note If 'start' or 'end' is out of bounds for the source string, the function
 *       behavior is undefined. Ensure that the indices are valid before calling
 *       this function.
 */
bool GrString::append(const GrString &string, i32_t start, i32_t end) noexcept {
    
    i32_t s = string.indexToSymbolIndex(start);
    i32_t e = string.indexToSymbolIndex(end);
    if (s < 0 || e < 0) {
        return false;
    }
    else {
        return append(&string.mData[s], e - s + 1);
    }
}



/**
 *  Todo: Documentation
 */
bool GrString::append(const GrString *string) noexcept {
    
    if (string) {
        return append(string->utf8());
    }
    else {
        return false;
    }
}



/**
 *  Todo: Documentation
 */
i32_t GrString::appendSymbol(const GrString &string, i32_t &symbolIndex) noexcept {
    
    i32_t symbolLength = string.symbolLengthAtSymbolIndex(symbolIndex);
    if (symbolLength > 0) {
        append(&string.mData[symbolIndex], symbolLength);
    }

    return symbolLength;
}



/**
 *  Todo: Documentation
 */
bool GrString::appendInt64(i64_t value) noexcept {

    return appendFormatted(128, "%lld", value);
}



/**
 *  Todo: Documentation
 */
bool GrString::appendUInt64(u64_t value) noexcept {

    return appendFormatted(128, "%llu", value);
}



/**
 *  Todo: Documentation
 */
bool GrString::appendReal64(r64_t value, i32_t precision) noexcept {

    static const char *format[] = {
        "%.0f", "%.1f", "%.2f", "%.3f", "%.4f", "%.5f", "%.6f", "%.7f", "%.8f", "%.9f",
    };

    GR_CLAMP(precision, 0, 9);
    return appendFormatted(128, format[precision], value);
}



/**
 *  Todo: Documentation
 */
bool GrString::insert(const char *str, i32_t index) noexcept {
    
    if (!GrString::isValid()) {
        return false;
    }
    
    if (str == nullptr) {
        return false;
    }
    
    if (index == mLength) {
        append(str);
        return true;
    }
    
    if (!isIndexInRange(index)) {
        return false;
    }
    
    i32_t dataLength = (i32_t)strlen(str);
    if (dataLength < 1) {
        return false;
    }
    
    i32_t length = GrString::stringLengthOfStr(str);
    if (length < 1) {
        return false;
    }
    
    if (!_checkExtraCapacity(dataLength)) {
        return false;
    }
    
    i32_t symbolIndex = indexToSymbolIndex(index);
    if (!isSymbolIndexRange(symbolIndex)) {
        return false;
    }
    
    i32_t n = mDataLength - symbolIndex + 1;
    if (n < 1) {
        return false;
    }
	
	char *d = &mData[mDataLength + dataLength];
	const char *s = &mData[mDataLength];
	while (n--) {
		*d-- = *s--;
	}
	
	d = &mData[symbolIndex];
	s = str;
	n = dataLength;
	while (n--) {
		*d++ = *s++;
	}
	
	mLength += length;
	mDataLength += dataLength;
	mData[mDataLength] = 0;

	return true;
}



/**
 *  Todo: Documentation
 */
bool GrString::insert(const GrString &string, i32_t index) noexcept {
	
    if (&string != this) {
        return insert(string.utf8(), index);
    }
		
	return false;
}



/**
 *  Todo: Documentation
 */
bool GrString::remove(i32_t index, i32_t length) noexcept {

	if (clampRange(index, length)) {

		i32_t symbolIndex, symbolLength;
		if (toSymbolRange(index, length, symbolIndex, symbolLength)) {

			_removeData(symbolIndex, symbolLength, length);
			return true;
		}
	}

	return false;
}



/**
 *  Todo: Documentation
 */
bool GrString::truncate(i32_t index) noexcept {

    return remove(index, length() - index);
}



/**
 *  Todo: Documentation
 */
bool GrString::trim() noexcept {

	if (mData != nullptr) {

		i32_t head = whiteSpaceHead();
		i32_t tail = whiteSpaceTail();
        i32_t newLength = length();
        
        i32_t symbolIndex = 0;
        i32_t symbolLength = 0;

        if (head > 0) {
            toSymbolRange(0, head, symbolIndex, symbolLength);
            memmove(mData, &mData[symbolLength], mDataLength - symbolLength + 1);
            newLength -= head;
        }
        
        if (tail > 0) {
            toSymbolRange(newLength - tail, 1, symbolIndex, symbolLength);
            if (symbolIndex >= 0 && symbolIndex < mDataLength) {
                mData[symbolIndex] = 0;
            }
        }
        
        _updateInternalLengthInfo();
        
		return (head + tail) > 0;
	}

	return false;
}



/**
 *  Todo: Documentation
 */
bool GrString::replaceChar(i32_t index, const char *c) noexcept {
	
	if (isIndexInRange(index) && c) {
		
        if (GrString::stringLengthOfStr(c) != 1) {
            return false;
        }

		i32_t symbolIndex = indexToSymbolIndex(index);
        if (!isSymbolIndexRange(symbolIndex)) {
            return false;
        }
		
		i32_t symbolLength = symbolLengthAtSymbolIndex(symbolIndex);
        if (symbolLength < 1) {
            return false;
        }
		
		i32_t newSymbolLength = (i32_t)strlen(c);
        if (newSymbolLength < 1) {
            return false;
        }
		
		if (newSymbolLength < symbolLength) {
			_removeData(symbolIndex, symbolLength - newSymbolLength, 0);
		}
		
		for (i32_t i = 0; i < newSymbolLength; i++) {
			mData[symbolIndex + i] = c[i];
		}
	}
	
	return false;
}



/**
 *  Todo: Documentation
 */
bool GrString::replaceChar(i32_t index, const GrString &srcString, i32_t srcIndex) noexcept {

	if (srcString.isIndexInRange(srcIndex)) {

        i32_t n = srcString.symbolLengthAtSymbolIndex(srcIndex);
        if (n > 0) {
			char buffer[n + 1];
			strncpy(buffer, srcString.utf8AtIndex(srcIndex), n);
			buffer[n] = 0;

			return replaceChar(index, buffer);
		}
	}

	return false;
}



/**
 *  Todo: Documentation
 */
i32_t GrString::replace(const GrString &searchStr, const GrString &replacementStr) noexcept {

    return replace(searchStr.utf8(), replacementStr.utf8());
}



/**
 *  Todo: Documentation
 */
i32_t GrString::replace(const char *searchStr, const char *replacementStr) noexcept {

	i32_t n = 0;

	if (searchStr && replacementStr) {
		
		i32_t searchStrLength = stringLengthOfStr(searchStr);
		i32_t replacementStrLength = stringLengthOfStr(replacementStr);

		if (searchStrLength > 0) {
	
			i32_t index = 0;
			i32_t newIndex;
	
			while ((newIndex = find(searchStr, index)) >= 0) {
	
				remove(newIndex, searchStrLength);

				if (replacementStrLength > 0) {
					insert(replacementStr, newIndex);
					index = newIndex + replacementStrLength;
				}
				else
					index = newIndex;

				n++;
			}
		}
	}

	return n;
}



/**
 *  Todo: Documentation
 */
gr_err_t GrString::removeScientificNotation() noexcept {

    if (isValidNumber() == false) {
        return Gr::ERR_NOT_A_VALID_NUMBER;
    }
    else {
        i32_t expIndex = findOneOf("eE");
        if (expIndex < 0) {
            return Gr::SUCCESS;
        }
        
        GrString expString;
        subString(expIndex + 1, expString);
        
        i32_t exp = expString.int32();
        i32_t dotIndex = find(".");
        
        char sign = 0;
        i32_t start = 0;
        if (isSignChar(mData[0])) {
            sign = mData[0];
            start = 1;
        }

        GrString integerPart;
        GrString floatPart;
        if (dotIndex < 0) {
            subString(start, expIndex - 1, integerPart);
        }
        else {
            subString(start, dotIndex - 1, integerPart);
            subString(dotIndex + 1, expIndex - 1, floatPart);
        }
        
        
        // Remove leading zeros from integer part.
        i32_t index = 0;
        while (integerPart.mData[index] == '0') {
            index++;
        }
        integerPart.remove(0, index);
        
        // Remove trailing zeros from floating point part.
        index = floatPart.byteLength() - 1;
        while (index >= 0 && floatPart.mData[index] == '0') {
            index--;
        }
        floatPart.truncate(index + 1);

        
        i32_t integerPartLength = integerPart.length();
        i32_t floatPartLength = floatPart.length();

        GrString newString;
        newString.appendChar(sign);
        
        if (exp == 0) {
            newString.append(integerPart);
            newString.appendChar('.');
            newString.append(floatPart);
        }
        else if (exp < 1) {
            i32_t shift = -exp;
            if (shift == integerPartLength) {
                newString.append("0.");
                newString.append(integerPart);
                newString.append(floatPart);
            }
            else {
                if (shift > integerPartLength) {
                    newString.append("0.");
                    newString.appendChars('0', shift - integerPartLength);
                    newString.append(integerPart);
                }
                else {
                    newString.append(integerPart, 0, integerPartLength - shift - 1);
                    newString.appendChar('.');
                    newString.append(integerPart, integerPartLength - shift, integerPartLength - 1);
                }
                newString.append(floatPart);
            }
        }
        else {
            i32_t shift = exp;
            i32_t zeroes = 0;
            newString.append(integerPart);
            if (floatPartLength <= shift) {
                newString.append(floatPart);
                zeroes = shift - floatPartLength;
            }
            else {
                newString.append(floatPart, 0, shift - 1);
                newString.appendChar('.');
                newString.append(floatPart, shift, floatPartLength - 1);
                zeroes = shift - floatPartLength;
            }

            if (zeroes > 0) {
                newString.appendChars('0', zeroes);
            }
        }

        return set(newString);
    }
}



/**
 *  Todo: Documentation
 */
void GrString::removeStringDoubleQuotes() noexcept {
    
    if (isQuoted()) {
        remove(mDataLength - 1, 1);
        remove(0, 1);
    }
}



/**
 *  Todo: Documentation
 */
gr_err_t GrString::randomName(i32_t length) noexcept {

    if (length < 1) {
        return Gr::ERR_BAD_ARGS;
    }

    if (!checkCapacity(length)) {
        return Gr::ERR_MEM_CANT_GROW;
    }

    randomName(length, mData);

    return Gr::SUCCESS;
}



/**
 *  Todo: Documentation
 */
gr_err_t GrString::randomName(const char *mask, const char *path) noexcept {
    
    i32_t length = randomNameLength(mask, path);

    if (length < 1) {
        return Gr::ERR_BAD_ARGS;
    }

    if (!checkCapacity(length)) {
        return Gr::ERR_MEM_CANT_GROW;
    }

    return randomName(mask, path, length + 1, mData);
}



/**
 *  @brief Find a string from a given index.
 *
 *  @param str The C-string to find.
 *  @param index An index where to begin finding str.
 *  @return The position where the first occurrence of str could be found or a negative error code:
 *          -1: A memory error occured.
 *          -2: str is nullptr.
 *          -3: index is out of range.
 *          -4: symbol index is out of range.
 *          -5: nothing found.
 */
i32_t GrString::find(const char *str, i32_t index) const noexcept {
	
    if (mData == nullptr) {
        return FIND_MEM_ERROR;
    }

    if (str == nullptr) {
        return FIND_STR_ERROR;
    }

    if (index < 0 || index >= mLength) {
        return FIND_INDEX_OUT_OF_RANGE;
    }

	i32_t symbolIndex = indexToSymbolIndex(index);
    if (symbolIndex < 0 || symbolIndex >= mDataLength) {
        return FIND_SYMBOL_INDEX_OUT_OF_RANGE;
    }
	
	char *ptr = strstr(&mData[symbolIndex], str);
    if (ptr == nullptr) {
        return FIND_NOTHING_FOUND;
    }

    i32_t pos = indexFromSymbolIndex((i32_t)(ptr - mData));
    if (pos < 0) {
        return FIND_CONVERSION_INDEX_FAILED;
    }

	return pos;
}



/**
 *  Todo: Documentation
 */
i32_t GrString::find(const GrString &string, i32_t index) const noexcept {
    
    return &string != this ? find(string.utf8(), index) : 0;
}



/**
 *  Todo: Documentation
 */
i32_t GrString::findOneOf(const GrString &string, i32_t index) const noexcept {
    
    char buffer[MAX_UTF8_SYMBOL_LENGTH];
    
    for (i32_t i = 0; i < length(); i++) {
        string.utf8SymbolAtSymbolIndex(i, buffer);
        i32_t result = find(buffer, index);
        if (result >= 0) {
            return result;
        }
    }
    
    return FIND_NOTHING_FOUND;
}



/**
 *  @brief Count how often a C-string is contained.
 *
 *  @param str The C-string to look for.
 *  @param index An optional index where to start searching.
 *
 *  @return Number of occurrences.
 */
i32_t GrString::count(const char *str, i32_t index) const noexcept {

    i32_t n = 0;

    while (true) {
        i32_t newIndex = find(str, index);
        if (newIndex > 0) {
            index = newIndex + 1;
            n++;
        }
        else {
            break;
        }
    }
    
    return n;
}



/**
 *  @brief Count how often a string is contained.
 *
 *  @param string The string to be found.
 *  @param index An optional index where to start searching.
 *
 *  @return Number of occurrences.
 */
i32_t GrString::count(const GrString &string, i32_t index) const noexcept {

    return &string != this ? count(string.utf8(), index) : 0;
}



/**
 *  Todo: Documentation
 */
bool GrString::compareCharAtIndex(char c, i32_t index) const noexcept {
    
    char cInString;
    if (charAtIndex(index, cInString) == true) {
        return cInString == c;
    }
    else {
        return false;
    }
}



/**
 *  Todo: Documentation
 */
i32_t GrString::compare(const char *str) const noexcept {
	
	return str && mData ? strcmp(mData, str) : -1;
}



/**
 *  Todo: Documentation
 */
i32_t GrString::compare(const GrString &string) const noexcept {
	
	return compare(string.utf8());
}



/**
 *  Todo: Documentation
 */
i32_t GrString::compareCaseInsensitive(const char *str) const noexcept {
	
	return str && mData ? strcasecmp(mData, str) : -1;
}



/**
 *  Todo: Documentation
 */
i32_t GrString::compareCaseInsensitive(const GrString &string) const noexcept {
	
	return compareCaseInsensitive(string.utf8());
}



/**
 *  Todo: Documentation
 */
i32_t GrString::split(const GrString &delimiter, GrStringList &outList, Trim trim) const noexcept {
    
    outList.clear();

    if (delimiter.length() < 1) {
        outList.add(*this);
    }
    else {
        GrStringSplitter splitter(*this, delimiter, trim);
        while (splitter.next()) {
            outList.add(splitter.part());
        }
    }
    
    return (i32_t)outList.length();
}



/**
 *  Todo: Documentation
 */
void GrString::_csvSplit_addValue(GrString &value, GrStringList &outList, Trim trim) const noexcept {

    if (trim == Trim::All) {
        value.trim();
    }
    
    outList.add(value);
    value.clear();
}



/**
 * @brief Split a string into values.
 *
 * This function splits a string into values using the specified delimiter and qualifier.
 *
 * @param delimiter A delimiter that must be present between the values. It can be of any size but must be at least one character long.
 * @param qualifier A qualifier, which parenthesizes the value. It can be of any size. If it is empty, it will be ignored.
 * @param outList [out] The array that holds the extracted values.
 * @param qualifierRequired A flag for specifying whether the qualifier is required or not.
 * @param trim How values should be trimmed before adding to outList.
 *
 * @return Number of parts that could be extracted.
 */
i32_t GrString::csvSplit(const GrString &delimiter, const GrString &qualifier, GrStringList &outList, bool qualifierRequired, GrString::Trim trim) const noexcept {

    i32_t result = 0;

    bool qualifierMode = true;

    if (delimiter.length() < 1) {
        return -1;
    }
    
    if (qualifier.length() < 1) {
        qualifierMode = false;
        qualifierRequired = false;
    }
        
    try {

        Gr::exc(delimiter.byteLength() > 63, Gr::ERR_SPECIFIC);
        Gr::exc(qualifier.byteLength() > 63, Gr::ERR_SPECIFIC);

        const char *s = utf8();             // Source
        const char *d = delimiter.utf8();   // Delimiter
        const char *q = qualifier.utf8();   // Qualifier

        i32_t dl = delimiter.byteLength();
        i32_t ql = qualifier.byteLength();
        i32_t si = 0;

        bool hasQualifier = false;
        bool valueMode = false;
        bool valueReady = false;
        bool valueAppended = false;

        i32_t symbolCode = CSV_SYMBOL_UNDEFINED;
        i32_t prevSymbolCode = CSV_SYMBOL_UNDEFINED;
        GrString value;

        
        i32_t state = qualifierMode ? CSV_STATE_QUALIFIER : CSV_STATE_VALUE;

        // Todo: Timeout
        
        do {

            i32_t sl = symbolLengthAtSymbolIndex(si);
            if (sl < 1) {
                Gr::exc(Gr::ERR_SPECIFIC + 0);
            }

            char symbol[10];
            memcpy(symbol, &s[si], sl);
            symbol[sl] = 0;

            symbolCode = CSV_SYMBOL_UNDEFINED;

            if (s[si] == '\\') {
                symbolCode = CSV_SYMBOL_ESCAPE;
            }
            else if (strncmp(&s[si], d, dl) == 0) {
                symbolCode = CSV_SYMBOL_DELIMITER;
            }
            else if (strncmp(&s[si], q, ql) == 0) {
                symbolCode = CSV_SYMBOL_QUALIFIER;
            }
            else {
                symbolCode = CSV_SYMBOL_CHARACTER;
            }


            // printf("state: %d, si: %d, sl: %d, needs: %d, valueMode: %d, hasQualifier: %d, symbolCode: %d, prevSymbolCode: %d, symbol: %s\n", state, si, sl, needs, valueMode, hasQualifier, symbolCode, prevSymbolCode, symbol);
            
            
            ///
            

            if (state == CSV_STATE_QUALIFIER) {
                if (symbolCode == CSV_SYMBOL_QUALIFIER) {
                    // printf("  ... Qualifier found at si: %d\n", si);
                    hasQualifier = true;
                    si += ql;
                    state = CSV_STATE_VALUE;
                    symbolCode = CSV_SYMBOL_UNDEFINED;
                }
                else {
                    if (!GrString::utf8IsWhiteSpace(&s[si])) {
                        // printf("   ... No whitespace at si: %d\n", si);

                        if (qualifierRequired) {
                            // Qualifier needed but not found
                            // printf("   ... Qualifier needed but not found at si: %d\n", si);
                            Gr::exc(Gr::ERR_SPECIFIC + 1);  // QUALIFIER_NEEDED_BUT_NOT_FOUND
                        }
                        else {
                            // Qualifier not needed, start value reading
                            // printf("   ... Start value reading without qualifier at si: %d\n", si);
                            hasQualifier = false;
                            state = CSV_STATE_VALUE;
                        }
                    }
                    else {
                        si += sl;
                    }
                }
            }
            else if (state == CSV_STATE_DELIMITER) {
                if (symbolCode == CSV_SYMBOL_DELIMITER) {
                    // printf("   ... Delimiter found at si: %d\n", si);
                    si += dl;
                    hasQualifier = false;
                    state = qualifierMode ? CSV_STATE_QUALIFIER : CSV_STATE_VALUE;
                }
                else {
                    if (!GrString::utf8IsWhiteSpace(&s[si])) {
                        // printf("   ... Delimiter needed but not found at si: %d\n", si);
                        Gr::exc(Gr::ERR_SPECIFIC + 2);  // DELIMITER_NEEDED_BUT_NOT_FOUND
                    }
                    si += sl;
                }
            }
            else if (state == CSV_STATE_VALUE) {
                
                valueMode = true;
                
                if (prevSymbolCode == CSV_SYMBOL_ESCAPE) {
                    value.append(&s[si], sl);
                    valueAppended = true;
                    symbolCode = CSV_SYMBOL_UNDEFINED;
                    si += sl;
                }
                else {
                    if (symbolCode == CSV_SYMBOL_DELIMITER) {
                        if (!hasQualifier) {
                            valueReady = true;
                            si += dl;
                            state = qualifierMode ? CSV_STATE_QUALIFIER : CSV_STATE_VALUE;
                        }
                    }
                    else if (symbolCode == CSV_SYMBOL_QUALIFIER) {
                        if (strncmp(&s[si + ql], q, ql) == 0) {
                            // Check if next symbol is a qualifier too
                            value.append(&s[si], sl);
                            valueAppended = true;
                            si += ql * 2;
                        }
                        else {
                            if (hasQualifier) {
                                valueReady = true;
                                si += ql;
                                state = CSV_STATE_DELIMITER;
                            }
                            else {
                                value.append(&s[si], sl);
                                valueAppended = true;
                                si += ql;
                            }
                        }
                    }
                    else {
                        if (symbolCode != CSV_SYMBOL_ESCAPE) {
                            value.append(&s[si], sl);
                            valueAppended = true;
                        }
                        si += sl;
                    }
                }
            }
            else {
                Gr::exc(Gr::ERR_SPECIFIC + 5);
            }

            if (valueAppended) {
                // printf("  value appended: %s\n", value.utf8());
                valueAppended = false;
            }

            if (valueReady) {
                // printf("  value added: %s\n", value.utf8());
                _csvSplit_addValue(value, outList, trim);
                result++;
                hasQualifier = false;
                valueReady = false;
            }

            prevSymbolCode = symbolCode;

        } while (si < mDataLength);

        if (value.length() > 0) {
            _csvSplit_addValue(value, outList, trim);
            result++;
        }
    }
    catch (gr_err_t excValue) {
        printf("GrString::csvSplit err: %d\n", excValue);   // TODO: Messaging!
        result = -1;
    }

    return result;
}



/**
 *  Todo: Documentation
 */
i32_t GrString::subString(i32_t start, GrString &outString) const noexcept {
    
    return subString(start, length() - 1, outString);
}



/**
 *  Todo: Documentation
 */
i32_t GrString::subString(i32_t start, i32_t end, GrString &outString) const noexcept {
    
    if (start < 0 || start >= mLength || end < start) {
        return -1;
    }
    
    if (end >= mLength) {
        end = mLength - 1;
    }

    if (outString.setByBuffer(utf8(), indexToSymbolIndex(start), indexToSymbolIndex(end)) == false) {
        return -1;
    }
    
    return outString.length();
}



/**
 *  Todo: Documentation
 */
i32_t GrString::trimmedSubString(i32_t start, i32_t end, GrString &outString) const noexcept {

    i32_t result = subString(start, end, outString);
    if (result > 1) {
        outString.trim();
    }
    return result;
}



/**
 *  Todo: Documentation
 */
i32_t GrString::trimmedSubString(i32_t start, GrString &outString) const noexcept {
    
    i32_t result = subString(start, outString);
    if (result > 1) {
        outString.trim();
    }
    return result;
}



/**
 *  Todo: Documentation
 */
bool GrString::charAtIndex(i32_t index, char &outChar) const noexcept {

	if (isIndexInRange(index)) {
		i32_t symbolIndex = indexToSymbolIndex(index);
		if (isSymbolIndexRange(symbolIndex)) {
			if (symbolLengthAtSymbolIndex(symbolIndex) == 1) {
				outChar = mData[symbolIndex];
				return true;
			}
		}
	}
	
	return false;
}



/**
 *  Todo: Documentation
 */
char GrString::asciiAtIndex(i32_t index) const noexcept {

    char c;
    return charAtIndex(index, c) ? c : 0;
}



/**
 *  @brief Get a pointer to UTF-8 encoded data starting at a specific character.
 *
 *  @param index The index of the character in the string from which the resulting pointer should start.
 *
 *  @return A pointer to the UTF-8 encoded data, or a pointer to an empty C-string if charIndex is out of range.
 */
const char *GrString::utf8AtIndex(i32_t index) const noexcept {
	
    if (mData != nullptr) {

        i32_t symbolIndex = indexToSymbolIndex(index);
        if (symbolIndex < 0) {
            return GrString::gEmptyData;
        }
        
        return &mData[symbolIndex];
    }
    
    return GrString::gEmptyData;
}



/**
 *  Todo: Documentation
 */
bool GrString::utf8SubStr(i32_t index, i32_t length, i32_t capacity, char *outBuffer) const noexcept {
    
    if (mData != nullptr && outBuffer != nullptr) {
        
        i32_t symbolIndex, symbolLength;
        if (toSymbolRange(index, length, symbolIndex, symbolLength)) {
            
            if (symbolLength < capacity) {
                strncpy(outBuffer, &mData[symbolIndex], symbolLength);
                outBuffer[symbolLength] = 0;
                return true;
            }
        }
    }

    return false;
}



/**
 *  Todo: Documentation
 */
i32_t GrString::utf8SymbolAtSymbolIndex(i32_t symbolIndex, char *outBuffer) const noexcept {
    
    i32_t symbolLength = 0;

    if (mData != nullptr && outBuffer != nullptr) {
        if (isSymbolIndexRange(symbolIndex)) {
            symbolLength = symbolLengthAtSymbolIndex(symbolIndex);
            if (symbolLength > 0) {
                for (i32_t i = 0; i < symbolLength; i++) {
                    outBuffer[i] = mData[symbolIndex + i];
                }
                outBuffer[symbolLength] = 0;
            }
        }
    }

    return symbolLength;
}



/**
 *  @brief Check if UTF-8 data represents a whitespace character.
 *
 *  @param utf8Data Pointer so UTF-8 encoded data.
 *
 *  @return true, if data represents a white space character.
 */
bool GrString::utf8IsWhiteSpace(const char *utf8Data) noexcept {
    
    if (utf8Data == nullptr) {
        return false;
    }

    u8_t c = (u8_t)utf8Data[0];
    i32_t symbolLength = symbolLengthByStartByte(c);

    if (symbolLength == 1 && charIsWhiteSpace(c)) {
        return true;
    }
    
    if (c == 0xc2) {
        u8_t c2 = (u8_t)utf8Data[1];
        // Check:
        //   No-Break, "\u00A0"
        if (c2 == 0xa0)
            return true;
    }

    if (c == 0xe2) {
        u8_t c2 = (u8_t)utf8Data[1];
        if (c2 == 0x80) {
            u8_t c3 = (u8_t)utf8Data[2];
            // Check:
            //   Em Space, "\u2003"
            //   En Space, "\u2002"
            //   Hair Space, "\u200A"
            //   Zero Width Space, "\u200B"
            //   Zero Width Non-Joiner, "\u200C"
            //   Zero Width Joiner, "\u200D"
            //   Line Separator, "\u2028"
            //   Paragraph Separator, "\u2029"
            //   Figure Space, "\u2007"
            if (c3 == 0x83 || c3 == 0x82 || c3 == 0x8a || c3 == 0x8b || c3 == 0x8c || c3 == 0x8d || c3 == 0xa8 || c3 == 0xa9 || c3 == 0x87)
                return true;
        }
    }

    return false;
}



/**
 *  @brief Check if a 8bit char represents a whitespace character.
 *
 *  Recognized as white space are:
 *  - Space (0x20, ' ')
 *  - Horizontal tab (0x09, '\t')
 *  - Carriage return (0x0d, '\r')
 *  - Line feed (0x0a, '\n')
 *  - Form feed (0x0c, '\f')
 *  - Vertical tab (0x0b, '\v')
 *
 *  @param c The char to test.
 *
 *  @return true, if char represents a white space character.
 */
bool GrString::charIsWhiteSpace(char c) noexcept {
    
    if (c == 0x20 || c == 0x09 || c == 0x0d || c == 0x0a || c == 0x0c || c == 0x0b) {
        return true;
    }
    else {
        return false;
    }
}



/**
 *  @brief Checks data for correct UTF-8 coding.
 *
 *  @return Length of UTF-8 sequence in bytes or a value less than 1 if not valid.
 */
i32_t GrString::utf8ValidSymbolLength(const u8_t *data) noexcept {

    if (data == nullptr) {
        return -1;
    }

    if (data[0] < 0x80) {
        // ASCII character (single byte sequence).
        return 1;
    }
    else if ((data[0] & 0xE0) == 0xC0) {
        // 2-byte sequence.
        if ((data[1] & 0xC0) == 0x80) {
            return 2;
        }
    }
    else if ((data[0] & 0xF0) == 0xE0) {
        // 3-byte sequence.
        if ((data[1] & 0xC0) == 0x80 && (data[2] & 0xC0) == 0x80) {
            return 3;
        }
    }
    else if ((data[0] & 0xF8) == 0xF0) {
        // 4-byte sequence.
        if ((data[1] & 0xC0) == 0x80 && (data[2] & 0xC0) == 0x80 && (data[3] & 0xC0) == 0x80) {
            return 4;
        }
    }
 
    // Invalid UTF-8 sequence.
    return 0;
}



/**
 *  Todo: Documentation
 */
void GrString::copyToPasteboard(i32_t index, i32_t length) noexcept {

    if (mData != nullptr) {
        
        i32_t symbolIndex, symbolLength;
        if (toSymbolRange(index, length, symbolIndex, symbolLength)) {

            NSString *nsString = [[NSString alloc] initWithBytes:utf8AtIndex(index) length:symbolLength encoding:NSUTF8StringEncoding];
            [[NSPasteboard generalPasteboard] clearContents];
            [[NSPasteboard generalPasteboard] setString:nsString forType:NSPasteboardTypeString];
            [nsString release];
        }
    }
}



/**
 *  Todo: Documentation
 */
i32_t GrString::pasteFromPasteboard(i32_t index) noexcept {

    i32_t result = 0;

    if (mData != nullptr) {
        
        NSString *nsString = [[NSPasteboard generalPasteboard] stringForType:NSPasteboardTypeString];
        if (nsString != nil) {
            if (insert([nsString UTF8String], index)) {
                result += [nsString length];
            }
        }
    }
    
    return result;
}



/*
 *    Utilities
 *
 ********************************************************************************/



/**
 *  @brief Get a 3d vector from string.
 *
 *  @param delimiter The delimiter to split the x, y and z values. Typically a comma.
 *  @param [out] outVec The vectors data.
 *  @return true if vector could be read, else false.
 */
bool GrString::vec3d(const GrString &delimiter, GrVec3d &outVec) const noexcept {
    
    bool result = false;

    GrStringSplitter splitter(*this, delimiter, Trim::All);

    while (splitter.next() && splitter.partIndex() < 3) {
        switch (splitter.partIndex()) {
            case 0:
                outVec.mX = splitter.partReal64();
                break;
            case 1:
                outVec.mY = splitter.partReal64();
                break;
            case 2:
                outVec.mZ = splitter.partReal64();
                result = true;
                break;
        }
    }

    return result;
}



/**
 *  Todo: Documentation
 */
i32_t GrString::itoa(i64_t value, char *buffer, i32_t radix) noexcept {

    if (buffer == nullptr) {
        return 0;
    }
    
    buffer[0] = 0;

    if (value == 0) {
        buffer[0] = '0';
        buffer[1] = 0;
        return 1;
    }

    if (radix < 2 || radix > 16) {
        return 0;
    }


    bool sign = false;
    if (value < 0) {
        value = -value;
        sign = true;
    }

    char *p = buffer;
    i64_t quotient = value;
    do {
        *p++ = "0123456789abcdef"[abs(quotient % radix)];
        quotient /= radix;
    } while (quotient);

    if (sign) {
        *p++ = '-';
    }
    
    *p = 0; // End of string
    i32_t len = (i32_t)(p - buffer);
    for (i32_t i = 0; i < len / 2; i++) {
        char temp = buffer[i];
        buffer[i] = buffer[len - i - 1];
        buffer[len - i - 1] = temp;
    }


    return len;
}



/*
 *	Utilities (private)
 *
 ********************************************************************************/


/**
 *  Todo: Documentation
 */
bool GrString::checkCapacity(i32_t needed) noexcept {

    if (mData == nullptr || mCapacity < 0) {

        i32_t newCapacity = needed + mExtraGrowBytes;
        mData = (char *)calloc(newCapacity + 1, 1);
        if (!mData)
            return false;

        mCapacity = newCapacity;
    }
    else if (needed >= mCapacity) {     // Array must grow

        i32_t newCapacity = needed + mExtraGrowBytes;
        char *newData = (char *)realloc(mData, newCapacity + 1);
        if (newData == nullptr) {
            return false;
        }

		mGrowCount++;
		mData = newData;
		mCapacity = newCapacity;
	}
	
	return true;
}



/**
 *  Todo: Documentation
 */
bool GrString::_checkExtraCapacity(i32_t needed) noexcept {

    return checkCapacity(mDataLength + needed);
}



/**
 *  Todo: Documentation
 */
void GrString::_removeData(i32_t index, i32_t symbolLength, i32_t length) noexcept {
	
	if (symbolLength > 0 && length >= 0) {

		char *d = &mData[index];
		char *s = &mData[index + symbolLength];
	
		i32_t n = mDataLength - symbolLength - index;
		if (n > 0) {

			while (n--) {
				*d++ = *s++;
			}
		}
		
		mLength -= length;
		mDataLength -= symbolLength;
		mData[mDataLength] = 0;
	}
}



bool GrStringSplitter::next() noexcept {

    if (mString != nullptr && _mOffset < mString->length()) {

        char buffer[mMaxPartLength];

        if (mMode == GrString::SplitMode::SpaceSeparated) {
            
            i32_t l = mString->length();
            i32_t index = _mOffset;
            while (mString->isSpaceAtIndex(index)) {
                index++;
                if (index >= l) {       // No more values in string
                    return false;
                }
            }

            index += 1;
            while (!mString->isSpaceAtIndex(index)) {
                index++;
                if (index >= l) {
                    index = l;
                    break;
                }
            }

            _mOffset = index;
            if (mString->utf8SubStr(_mOffset, index - _mOffset, mMaxPartLength, buffer) == false) {
                return false;
            }

            _mPart.set(buffer);
            _mOffset = index + 1;
            _mPartIndex++;

            return true;
        }
        else {
            
            i32_t index = mString->find(mDelimiter, _mOffset);
            if (index == GrString::FIND_NOTHING_FOUND) {
                index = mString->length();    // End of line which means the last part is found
            }
            
            if (index >= 0) {
                if (!mString->utf8SubStr(_mOffset, index - _mOffset, mMaxPartLength, buffer)) {
                    buffer[0] = 0;
                }

                _mPart.set(buffer);

                if (mTrim == GrString::Trim::All) {
                    _mPart.trim();
                }

                _mOffset = index + mDelimiter.length();
                _mPartIndex++;

                return true;
            }
        }
    }

    return false;
}



/**
 *  @brief Get the file extension from a given file path.
 *
 *  This function extracts and returns the file extension from the provided file path. If no file
 *  extension is found, an empty GrString is returned.
 *
 *  @return The extracted file extension as a GrString or an empty GrString if no extension is found.
 */
GrString GrString::fileExtension() const noexcept {
    
    const char *ext = strrchr(utf8(), '.');
    if (ext != nullptr) {
        return GrString(&ext[1]);
    }
    else {
        return GrString::emptyString();
    }
}



/**
 *  @brief Extract the base name with its extension.
 *
 *  @return The file base name with its extension.
 */
GrString GrString::fileBaseName() const noexcept {
    
    char buffer[strlen(utf8()) + 1];
    strcpy(buffer, utf8());
    char *baseName = basename(buffer);
    if (baseName != nullptr) {
        return GrString(baseName);
    }
    else {
        return GrString::emptyString();
    }
}



/**
 *  @brief Extract the base name without its extension.
 *
 *  @return The file base name without its extension.
 */
GrString GrString::fileBaseNameWithoutExtension() const noexcept {
    
    char buffer[strlen(utf8()) + 1];
    strcpy(buffer, utf8());
    char *baseName = basename(buffer);
    if (baseName != nullptr) {
        // Find the last dot (.) in the base name
        char *dot = strrchr(baseName, '.');
        if (dot != nullptr) {
            *dot = 0;
        }
        return GrString(baseName);
    }
    else {
        return GrString::emptyString();
    }
}



/**
 *  @brief Get the path to the parent directory from a given file path.
 *
 *  This function extracts and returns the path to the parent directory from the provided file path.
 *
 *  @return The extracted directory path as a GrString.
 */
GrString GrString::fileDirPath() const noexcept {

    char buffer[strlen(utf8()) + 1];
    strcpy(buffer, utf8());
    char *dirName = dirname(buffer);
    if (dirName != nullptr) {
        return GrString(dirName);
    }
    else {
        return GrString::emptyString();
    }
}



/**
 *  @brief Get a file path with a new extension.
 *
 *  @return The file path with the new extension.
 */
GrString GrString::filePathWithChangedExtension(const GrString &extension) const noexcept {
    
    GrString filePath = fileDirPath() + "/" + fileBaseNameWithoutExtension() + "." + extension;

    printf("fileDirPath(): %s\n", fileDirPath().utf8());
    printf("fileBaseName(): %s\n", fileBaseName().utf8());
    printf("fileBaseNameNoExt(): %s\n", fileBaseNameWithoutExtension().utf8());
    printf("filePath: %s\n", filePath.utf8());

    return filePath;
}




gr_err_t GrString::loadText(const GrString &filePath) noexcept {
    
    gr_err_t result = Gr::SUCCESS;

    try {
        GrFile file(filePath);
        file.startReadAscii();
        file.checkBeforeReading();
        file.readToString(*this);
        file.close();
    }
    catch (gr_err_t excValue) {
        result = excValue;
        clear();
    }
    
    return result;
}



gr_err_t GrString::saveText(const GrString &filePath) const noexcept {
    
    gr_err_t result = Gr::SUCCESS;

    try {
        GrFile file(filePath);
        file.startWriteAscii();
        file.checkBeforeWriting();
        file.writeString(*this);
        file.close();
    }
    catch (gr_err_t excValue) {
        printf("GrString::saveText excValue: %d\n", excValue);
        result = excValue;
        return false;
    }
    
    return result;
}



bool GrString::unicharIsNumeric(unichar c) noexcept {
            
    static const unichar table[12] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '-', '.' };
            
    for (i32_t i = 0; i < 12; i++) {
        if (c == table[i])
            return true;
    }
            
    return false;
}
        
        

i32_t GrString::strUTF8Len(const char *str) noexcept {
    
    i32_t n = 0;

    if (str) {

        i32_t i = 0;
        while (str[i]) {
            if ((str[i] & 0xC0) != 0x80)
                n++;
            i++;
        }
    }

    return n;
}



bool GrString::strEndsWith(const char *str, const char *ending, bool caseSensitive) noexcept {

    // Find the length of both strings

    size_t strLength = strlen(str);
    size_t endLength = strlen(str);
    
    // If needle is longer than haystack, haystack can't end with needle

    if (endLength > strLength)
        return false;
    
    if (caseSensitive)
        return (strcmp(&str[strLength - endLength], ending)) == 0;
    else
        return (strcasecmp(&str[strLength - endLength], ending)) == 0;
}
        
        
        
void GrString::strFromReal(r64_t value, i32_t fractionalDigits, i32_t maxOutSize, char *outStr) noexcept {
            
    static const char *formatStr[] = {
        "%lld", "%.1f", "%.2f", "%.3f", "%.4f", "%.5f", "%.6f", "%.7f", "%.8f", "%.9f", "%.10f", "%.11f", "%.12f", "%.13f", "%.14f"
    };
            
    if (outStr) {
                
        GR_CLAMP(fractionalDigits, 0, 14);
                
        if (fractionalDigits == 0)
            snprintf(outStr, maxOutSize, formatStr[fractionalDigits], (i64_t)std::round(value));
        else
            snprintf(outStr, maxOutSize, formatStr[fractionalDigits], value);
                
        //    snprintf(outStr, strSize, "%.9g", value);
        //    snprintf(outStr, strSize, "%1.8e", value);
                
        // Remove trailing zeros in fractional part
                
        for (i32_t i = (i32_t)strlen(outStr) - 1; i > 0; i--) {
            if (outStr[i] == '.') {
                outStr[i] = 0;
                break;
            }
            else if (outStr[i] == '0')
                outStr[i] = 0;
            else break;
        }
    }
}



/**
 *  @brief Get a string representing the hex values of a byte stream.
 *
 *  @param data Pointer to the stream of data.
 *  @param length Number of bytes in the stream.
 *  @param outStr A string representing the hex values of the byte stream.
 *
 *  @return true if the string could be generated, else false.
 */
bool GrString::strHexFromData(const u8_t *data, size_t length, char *outStr) noexcept {

    if (data == nullptr || length < 1 || outStr == nullptr) {
        return false;
    }
    else {
        const char *hex = "0123456789abcdef";
        
        const uint8_t *s = data;
        char *d = outStr;
        for (size_t i = 0; i < length; i++) {
            *d++ = hex[(*s >> 4) & 0xF];
            *d++ = hex[*s & 0xF];
            s++;
        }
        *d = '\0';     // EOS
        
        return true;
    }
}



/**
 * @brief Get a string representing a dataType.
 *
 * @param ptr Pointer to the type.
 * @param byteCount Size of the type in bytes.
 * @param prefixed If true, the resulting string will start with "0x" to indicate a hex number.
 * @param outStr A pointer to the buffer where the generated string should be stored.
 *
 * @return length of the resulting string.
 */
i32_t GrString::strHexFromType(void *ptr, i32_t byteCount, bool prefixed, char *outStr) noexcept {

    static const char *hexTable = "0123456789ABCDEF";
    i32_t length = 0;
    
    if (ptr != nullptr && byteCount > 0 && outStr != nullptr) {

        auto _ptr = (u8_t *)ptr;

        char *d = outStr;
        if (prefixed) {
            *d++ = '0';
            *d++ = 'x';
        }
                
        i32_t start, end, step;
        if (BYTE_ORDER == LITTLE_ENDIAN) {
            start = byteCount - 1;
            end = -1;
            step = -1;
        }
        else {
            start = 0;
            end = byteCount;
            step = 1;
        }
                
        for (i32_t i = start; i != end; i += step) {
                    
            i32_t nibble = ((i32_t)_ptr[i] >> 4) & 0xF;
            if (nibble != 0 || length > 0) {
                *d++ = hexTable[nibble];
                length++;
            }
            nibble = (i32_t)_ptr[i] & 0xF;
            if (nibble != 0 || length > 0) {
                *d++ = hexTable[nibble];
                length++;
            }
        }

        if (length < 1) {    // If all nibbles where 0, then the value is 0
            *d++ = '0';
            length++;
        }

        *d = '\0';    // EOS
    }
    
    return prefixed ? length + 2 : length;
}



bool GrString::strToReal32(const char *str, r32_t &outValue) noexcept {
            
    bool result = false;
            
    if (str != nullptr) {
                
        if (str[0] == '0' &&  str[1] == 'x') {    // Hexadicimal

            i32_t len = (i32_t)strlen(str) - 2;
            u32_t *p = (u32_t *)&outValue;
            *p = 0x0;

            i32_t shift = 0;
            for (i32_t j = len - 1; j >= 0; j--) {
                        
                u32_t bits = 0x0;
                switch (str[j + 2]) {
                    case '1': bits = 0x1; break;
                    case '2': bits = 0x2; break;
                    case '3': bits = 0x3; break;
                    case '4': bits = 0x4; break;
                    case '5': bits = 0x5; break;
                    case '6': bits = 0x6; break;
                    case '7': bits = 0x7; break;
                    case '8': bits = 0x8; break;
                    case '9': bits = 0x9; break;
                    case 'A': case 'a': bits = 0xA; break;
                    case 'B': case 'b': bits = 0xB; break;
                    case 'C': case 'c': bits = 0xC; break;
                    case 'D': case 'd': bits = 0xD; break;
                    case 'E': case 'e': bits = 0xE; break;
                    case 'F': case 'f': bits = 0xF; break;
                }
                        
                if (BYTE_ORDER == LITTLE_ENDIAN)
                    *p |= bits << shift;    // Little Endian
                else
                    *p |= bits << ((32 - 4) - shift);    // Big Endian
                shift += 4;
            }
                    
            result = true;
        }
        else {
            outValue = (r32_t)atof(str);
            result = true;
        }
    }
            
    return result;
}
        
        
        
bool GrString::strToReal64(const char *str, r64_t &outValue) noexcept {
            
    bool result = false;
            
    if (str != nullptr) {

        if (str[0] == '0' &&  str[1] == 'x') {    // Hexadicimal

            i32_t len = (i32_t)strlen(str) - 2;
            u64_t *p = (u64_t *)&outValue;
            *p = 0x0L;
                    
            i32_t shift = 0;
            for (i32_t j = len - 1; j >= 0; j--) {
                        
                u64_t bits = 0x0L;
                switch (str[j + 2]) {
                    case '1': bits = 0x1L; break;
                    case '2': bits = 0x2L; break;
                    case '3': bits = 0x3L; break;
                    case '4': bits = 0x4L; break;
                    case '5': bits = 0x5L; break;
                    case '6': bits = 0x6L; break;
                    case '7': bits = 0x7L; break;
                    case '8': bits = 0x8L; break;
                    case '9': bits = 0x9L; break;
                    case 'A': case 'a': bits = 0xAL; break;
                    case 'B': case 'b': bits = 0xBL; break;
                    case 'C': case 'c': bits = 0xCL; break;
                    case 'D': case 'd': bits = 0xDL; break;
                    case 'E': case 'e': bits = 0xEL; break;
                    case 'F': case 'f': bits = 0xFL; break;
                }
                        
                if (BYTE_ORDER == LITTLE_ENDIAN)
                    *p |= bits << shift;    // Little Endian
                else
                    *p |= bits << ((64 - 4) - shift);    // Big Endian
                shift += 4;
            }
                    
            result = true;
        }
        else {
            outValue = (r64_t)atof(str);
            result = true;
        }
    }
            
    return result;
}



char *GrString::timeStrFromSeconds(i64_t seconds, i32_t maxOutSize, char *outStr) noexcept {

    i64_t minutes = (i64_t)(seconds / 60);
    seconds = seconds - minutes * 60;
    i64_t hours = (i64_t)(minutes / 60);
    minutes = minutes - hours * 60;
    snprintf(outStr, maxOutSize, "%02lld:%02lld:%02lld", hours, minutes, seconds);
    return outStr;
}



void GrString::fpsStr(r32_t fps, i32_t maxOutSize, char *outStr) noexcept {

    if (outStr) {
        snprintf(outStr, maxOutSize, "%.3f", fps);
        if (strstr(outStr, ".")) {
            for (i32_t i = (i32_t)strlen(outStr) - 1; i > 0; i--) {
                if (outStr[i] == '.') {
                    outStr[i] = 0;
                    break;
                }
                else if (outStr[i] == '0')
                    outStr[i] = 0;
                else
                    break;
            }
        }
    }
}




char GrString::randomNameChar() noexcept {

    const i32_t n = 10 + 26 + 26;
    static const char charArray[n] = {
        '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
        'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
        'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
        'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm',
        'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z',
    };
    
    return charArray[Gr::randomInt32(n - 1)];
}



gr_err_t GrString::randomName(i32_t length, char *outStr) noexcept {

    if (outStr == nullptr) {
        return Gr::ERR_NULL_DATA;
    }
    
    if (length < 1) {
        return Gr::ERR_BAD_ARGS;
    }

    for (i32_t i = 0; i < length; i++) {
        outStr[i] = randomNameChar();
    }

    outStr[length] = '\0';

    return Gr::SUCCESS;
}



/**
 * @brief Get the length of a of C-string build by a mask and a path.
 *
 * @param mask A mask for the name format.
 * @param path A string for a path with which the generated name should start. If nullptr, the generated name will not have a specific starting path.
 *
 * @return The size in bytes needed to store the C-string including the terminating '\0' character.
 */
i32_t GrString::randomNameLength(const char *mask, const char *path) noexcept {

    if (mask == nullptr) {
        return 0;
    }

    size_t n = strlen(mask);
    if (n < 1) {
        return 0;
    }

    if (path != nullptr) {
        n += strlen(path);
        n += 1;  // One slash.
    }

    return (i32_t)n;
}



/**
 * @brief Generates a random name with the format of a given mask.
 *
 * @param mask A mask containing placeholder characters '#' where a random name should be inserted.
 * @param path A path with which the generated string starts. If nullptr, the generated name will not have a specific starting path.
 * @param maxOutSize The maximum capacity of outStr.
 * @param outStr A pointer to a buffer for the result.
 *
 * @return Gr::SUCCESS if the name could be generated, else an error code.
 */
gr_err_t GrString::randomName(const char *mask, const char *path, i32_t maxOutSize, char *outStr) noexcept {
    
    if (mask == nullptr || outStr == nullptr) {
        return Gr::ERR_NULL_DATA;
    }

    if (maxOutSize < 1) {
        return Gr::ERR_BAD_ARGS;
    }

    size_t maskLength = strlen(mask);
    if (maskLength < 1) {
        return Gr::ERR_BAD_ARGS;
    }

    i32_t length = randomNameLength(mask, path);
    if ((length + 1) > maxOutSize) {    // Incl. space for EOS.
        return Gr::ERR_BUFFER_TO_SMALL;
    }

    char *d = outStr;
    if (path != nullptr) {
        strcpy(d, path);
        d += strlen(path);
        *d++ = '/';
    }
    
    for (size_t i = 0; i < maskLength; i++) {
        *d++ = mask[i] == '#' ? randomNameChar() : mask[i];
    }
    *d = '\0';
    
    return Gr::SUCCESS;
}
