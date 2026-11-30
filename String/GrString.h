//
//  GrString.h
//  GrLib
//
//  Created by Roald Christesen on 13.02.16.
//

#ifndef __GrString_h__
#define __GrString_h__

#include "Gr.h"
#include "GrFix.h"
#include "GrVec2.h"
#include "GrVec3.h"
#include "GrOb.h"
#include "GrRefList.h"



class GrByteData;
class GrStringList;



/**
 *  @class GrString
 *  @brief String representation in UTF-8 format, with dynamic memory handling.
 *
 *  A character refers to one variable length encoded UTF-8 character.

 *  A character index refers to a position within the string in terms of characters, not memory addresses.
 *  This is important because, in UTF-8 encoding, not all characters occupy the same number of bytes,
 *  so character indices are used to locate specific characters regardless of their byte length.

 *  A symbol index refers to a position within the string in terms of memory addresses, specifically
 *  pointing to the starting byte of a symbol. This is important for tasks that involve memory
 *  manipulation or encoding/decoding of the string.
 */
class GrString : public GrRefOb {

public:
    enum {
        // A UTF-8 symbol (code point) can be represented using one to four bytes, depending on the range of the code point.
        MAX_UTF8_SYMBOL_LENGTH = 5
    };

    enum {
        ERR_CSV_UNALLOWED_CHARS_AT_HEAD = Gr::ERR_SPECIFIC,
        ERR_CSV_QUALIFIER_NOT_FOUND,


        // Return codes for find methods.

        FIND_MEM_ERROR = -1,
        FIND_STR_ERROR = -2,
        FIND_INDEX_OUT_OF_RANGE = -3,
        FIND_SYMBOL_INDEX_OUT_OF_RANGE = -4,
        FIND_CONVERSION_INDEX_FAILED = -5,
        FIND_NOTHING_FOUND = -6,
        

        // Constants for splitting CSV (comma separated values).

        CSV_STATE_QUALIFIER = 0,
        CSV_STATE_DELIMITER = 1,
        CSV_STATE_VALUE = 2,
        CSV_STATE_ESCAPE = 3,
        
        CSV_SYMBOL_UNDEFINED = 0,
        CSV_SYMBOL_CHARACTER = 1,
        CSV_SYMBOL_ESCAPE = 2,
        CSV_SYMBOL_DELIMITER = 3,
        CSV_SYMBOL_QUALIFIER = 4
    };

    enum class SplitMode { SpaceSeparated, CommaSeparated, Delimiter };
    enum class Trim { None, All };

protected:
	
	char *mData = nullptr;              //!< symbols data, coded in UTF-8 format.
    i32_t mLength = 0;                  //!< Number of characters in string.
    i32_t mDataLength = 0;              //!< Number of used bytes.
    i32_t mCapacity = 32;			    //!< Number of possible bytes with the currently allocated memory.
	i32_t mExtraGrowBytes = 32;		    //!< When buffer must grow, than grow with this amount of extra bytes.
	i32_t mGrowCount = 0;			    //!< How often the memory buffer has grown.
    
	static const char *gEmptyData;      //!< Empty string with zero length
    static const GrString gEmptyString;


public:
    GrString() noexcept;
    GrString(i32_t capacity) noexcept;
    GrString(const char *str) noexcept;
    GrString(const char *str, i32_t maxLength) noexcept;
    GrString(const GrString &string) noexcept;
    GrString(const GrString &string, i32_t index, i32_t length) noexcept;
    GrString(const CFStringRef cfString) { set(cfString); }
    virtual ~GrString() noexcept;
    
    virtual const char *className() const noexcept override { return "GrString"; }
    
    // Overloading the << operator.
    friend std::ostream& operator << (std::ostream &os, const GrString &string) {
        os << string.utf8();
        return os;
    }

    // Overloading the << operator.
    friend std::ostream& operator << (std::ostream &os, const GrString *string) {
        if (string != nullptr) {
            os << string->utf8();
        }
        else {
            os << "nullptr";
        }
        return os;
    }

    
    virtual void print(FILE *stream = stdout) const override;

    
    static const GrString& emptyString() noexcept { return gEmptyString; }

    void _init() noexcept {
        mData = nullptr;
        mDataLength = 0;
        mLength = 0;
        mCapacity = 0;
        mExtraGrowBytes = 32;
        mGrowCount = 0;
    }
    
    void _free() {
        free(mData);
    }

    
    // Operators
	
    GrString& operator = (const char *str) { this->set(str); return *this; }
	GrString& operator = (const CFStringRef cfString) { this->set(cfString); return *this; }
    GrString& operator = (const NSString *nsString) { this->set(nsString); return *this; }
	GrString& operator = (const GrString &string) { this->set(string); return *this; }
	GrString& operator = (const GrString *string) { this->set(string); return *this; }

    GrString& operator += (const char *str) { this->append(str); return *this; }
    GrString& operator += (const GrString &string) { this->append(string); return *this; }
    GrString& operator += (i8_t value) { this->appendInt64(value); return *this; }
    GrString& operator += (i16_t value) { this->appendInt64(value); return *this; }
    GrString& operator += (i32_t value) { this->appendInt64(value); return *this; }
    GrString& operator += (i64_t value) { this->appendInt64(value); return *this; }
    GrString& operator += (u8_t value) { this->appendUInt64(value); return *this; }
    GrString& operator += (u16_t value) { this->appendUInt64(value); return *this; }
    GrString& operator += (u32_t value) { this->appendUInt64(value); return *this; }
    GrString& operator += (u64_t value) { this->appendUInt64(value); return *this; }
    GrString& operator += (r64_t value) { this->appendReal64(value); return *this; }

    GrString operator + (const char *str) const { GrString result(*this); result.append(str); return result; }
    GrString operator + (const GrString &string) const { GrString result(*this); result.append(string); return result; }
    GrString operator + (const GrString *string) const { GrString result(*this); result.append(*string); return result; }
    GrString operator + (i8_t value) const { GrString result(*this); result.appendInt64(value); return result; }
    GrString operator + (i16_t value) const { GrString result(*this); result.appendInt64(value); return result; }
    GrString operator + (i32_t value) const { GrString result(*this); result.appendInt64(value); return result; }
    GrString operator + (i64_t value) const { GrString result(*this); result.appendInt64(value); return result; }
    GrString operator + (u8_t value) const { GrString result(*this); result.appendUInt64(value); return result; }
    GrString operator + (u16_t value) const { GrString result(*this); result.appendUInt64(value); return result; }
    GrString operator + (u32_t value) const { GrString result(*this); result.appendUInt64(value); return result; }
    GrString operator + (u64_t value) const { GrString result(*this); result.appendUInt64(value); return result; }
    GrString operator + (r64_t value) const { GrString result(*this); result.appendReal64(value); return result; }

    bool operator == (const GrString &string) const { return this->compare(string) == 0; }
    bool operator == (const char *str) const { return this->compare(str) == 0; }

    
    bool isValid(i32_t *outSymbolIndex = nullptr) const noexcept;
    bool isEmpty() const noexcept { return mLength < 1; }
    bool isNotEmpty() const noexcept { return mLength > 0; }
    bool isAscii() const noexcept;
    bool isUTF8() const noexcept { return !isAscii(); }

    bool isValidNumber() const noexcept;
    bool isQuoted() const noexcept;

    bool isIndexInRange(i32_t index) const noexcept;
    bool isSymbolIndexRange(i32_t symbolIndex) const noexcept;

	i32_t indexToSymbolIndex(i32_t index) const noexcept;
	i32_t indexFromSymbolIndex(i32_t symbolIndex) const noexcept;
	i32_t symbolLengthAtSymbolIndex(i32_t symbolIndex) const noexcept;

    static i32_t symbolLengthByStartByte(u8_t startByte) noexcept;
	static i32_t stringLengthOfStr(const char *str) noexcept;

    bool isSpaceAtIndex(i32_t index) const noexcept;
	bool clampRange(i32_t &index, i32_t &length) const noexcept;
	bool toSymbolRange(i32_t index, i32_t length, i32_t &outSymbolIndex, i32_t &outSymbolLength) const noexcept;

    i32_t length() const noexcept { return mLength; }
    i32_t byteLength() const noexcept { return mDataLength; }

    i32_t whiteSpaceHead() const noexcept;
    i32_t whiteSpaceTail() const noexcept;
    
	void clear() noexcept;
    bool trim() noexcept;

    bool set(const char *str) noexcept;
	bool set(const CFStringRef cfString) noexcept;
    bool set(const NSString *nsString) noexcept;
	bool set(const GrString &string, i32_t index, i32_t length) noexcept;
	bool set(const GrString &string) noexcept;
	bool set(const GrString *string) noexcept;
    bool setByBuffer(const char *buffer, i32_t start, i32_t end) noexcept;
    bool setByBuffer(const char *buffer, i32_t length) noexcept;
    bool setByByteData(const GrByteData *byteData, i32_t length) noexcept;
    bool setFormatted(i32_t maxLength, const char *format, ...) noexcept;

    bool appendFormatted(i32_t maxLength, const char *format, ...) noexcept;
    bool appendChar(char c) noexcept;
    bool appendChars(char c, i32_t n) noexcept;
	bool append(const char *str) noexcept;
    bool append(const char *str, i32_t length) noexcept;
	bool append(const GrString &string) noexcept;
    bool append(const GrString &string, i32_t start, i32_t end) noexcept;   // TODO: Param names
    bool append(const GrString *string) noexcept;
    i32_t appendSymbol(const GrString &string, i32_t &symbolIndex) noexcept;

    bool appendInt64(i64_t value) noexcept;
    bool appendUInt64(u64_t value) noexcept;
    bool appendReal64(r64_t value, i32_t precision = 2) noexcept;
    
    bool insert(const char *str, i32_t index) noexcept;
	bool insert(const GrString &string, i32_t index) noexcept;
	bool remove(i32_t index, i32_t length) noexcept;
    bool truncate(i32_t index) noexcept;

    bool replaceChar(i32_t index, const char *c) noexcept;
	bool replaceChar(i32_t index, const GrString &srcString, i32_t srcIndex) noexcept;
	i32_t replace(const GrString &searchString, const GrString& replacementString) noexcept;
    i32_t replace(const char *searchStr, const char *replacementStr) noexcept;

    gr_err_t removeScientificNotation() noexcept;
    void removeStringDoubleQuotes() noexcept;
    
    
    gr_err_t randomName(i32_t length) noexcept;
    gr_err_t randomName(const char *mask, const char *path = nullptr) noexcept;

    
	i32_t find(const char *str, i32_t index = 0) const noexcept;
	i32_t find(const GrString &string, i32_t index = 0) const noexcept;
    i32_t findOneOf(const GrString &string, i32_t index = 0) const noexcept;

    i32_t count(const char *str, i32_t index = 0) const noexcept;
    i32_t count(const GrString &string, i32_t index = 0) const noexcept;

    bool compareCharAtIndex(char c, i32_t index) const noexcept;
    i32_t compare(const char *str) const noexcept;
	i32_t compare(const GrString &string) const noexcept;
	i32_t compareCaseInsensitive(const char *str) const noexcept;
	i32_t compareCaseInsensitive(const GrString &string) const noexcept;

    
    i32_t split(const GrString &delimiter, GrStringList &outArray, Trim trim) const noexcept;
    i32_t csvSplit(const GrString &delimiter, const GrString &qualifier, GrStringList &outArray, bool qualifierRequired, Trim trim) const noexcept;
    i32_t subString(i32_t start, i32_t end, GrString &outString) const noexcept;
    i32_t subString(i32_t start, GrString &outString) const noexcept;
    i32_t trimmedSubString(i32_t start, i32_t end, GrString &outString) const noexcept;
    i32_t trimmedSubString(i32_t start, GrString &outString) const noexcept;
    
	bool charAtIndex(i32_t index, char &outChar) const noexcept;
    char asciiAtIndex(i32_t index) const noexcept;

    char *dataPtr() noexcept { return mData; }
    const char *utf8() const noexcept { return mData ? mData : GrString::gEmptyData; }
	const char *utf8AtIndex(i32_t charIndex) const noexcept;
    bool utf8SubStr(i32_t index, i32_t length, i32_t capacity, char *outBuffer) const noexcept;

    i32_t utf8SymbolAtSymbolIndex(i32_t symbolIndex, char *outBuffer) const noexcept;
    static bool utf8IsWhiteSpace(const char *utf8Data) noexcept;
    static bool charIsWhiteSpace(char c) noexcept;


    static i32_t utf8ValidSymbolLength(const u8_t *data) noexcept;


    void fillBuffer(i32_t length, char *outBuffer) const noexcept {
        if (outBuffer) {
            i32_t n = GR_MIN(mDataLength, length);
            for (i32_t i = 0; i < n; i++) { outBuffer[i] = mData[i]; }
            for (i32_t i = n; i < length; i++) { outBuffer[i] = 0; }
        }
    }
    
    NSString *nsString() const noexcept { return [NSString stringWithUTF8String:utf8()]; }
    
    bool boolean() const noexcept { return mData ? (i32_t)atoi(mData) != 0 : 0; }
	i32_t int32() const noexcept { return mData ? (i32_t)atoi(mData) : 0; }
	i64_t int64() const noexcept { return mData ? (i64_t)atol(mData) : 0L; }
	r32_t real32() const noexcept { return mData ? (r32_t)atof(mData) : 0; }
	r64_t real64() const noexcept { return mData ? (r64_t)atof(mData) : 0; }
    GrFix fix() const noexcept { return GrFix(mData); }
    void fix(GrFix &outFix) const noexcept { outFix.setStr(mData); }
    bool vec3d(const GrString &delimiter, GrVec3d &outVec) const noexcept;

    static i32_t itoa(i64_t value, char *buffer, i32_t radix) noexcept;
    
    static bool isDigit(char c) { return (c >= '0' && c <= '9'); }
    static bool isExponentChar(char c) { return (c == 'e' || c == 'E'); }
    static bool isSignChar(char c) { return (c == '+' || c == '-'); }

    
    void copyToPasteboard(i32_t charIndex, i32_t length) noexcept;
    i32_t pasteFromPasteboard(i32_t charIndex) noexcept;
    
    

    bool checkCapacity(i32_t needed) noexcept;

    void _updateInternalLengthInfo() noexcept {
        if (mData) {
            mDataLength = (i32_t)strlen(mData);
            mLength = stringLengthOfStr(mData);
        }
    }


    GrString fileExtension() const noexcept;
    GrString fileBaseName() const noexcept;
    GrString fileBaseNameWithoutExtension() const noexcept;
    GrString fileDirPath() const noexcept;
    GrString filePathWithChangedExtension(const GrString &extension) const noexcept;


    gr_err_t loadText(const GrString &filePath) noexcept;
    gr_err_t saveText(const GrString &filePath) const noexcept;


    // Utitily methods for C-string

    static bool unicharIsNumeric(unichar c) noexcept;

    static i32_t strUTF8Len(const char *str) noexcept;
    static bool strEndsWith(const char *str, const char *ending, bool caseSensitive) noexcept;
    static void strFromReal(r64_t value, i32_t fractionalDigits, i32_t maxOutSize, char *outStr) noexcept;


    static bool strHexFromData(const u8_t *data, size_t length, char *hexStr) noexcept;
    static i32_t strHexFromType(void *ptr, i32_t byteCount, bool prefixed, char *outStr) noexcept;

    static void strHexFromReal32(r32_t value, bool prefixed, char *outStr) noexcept {
        strHexFromType((char *)&value, 4, prefixed, outStr);
    }
    
    static void strHexFromReal64(r64_t value, bool prefixed, char *outStr) noexcept {
        strHexFromType((char *)&value, 8, prefixed, outStr);
    }

    static bool strToReal32(const char *str, r32_t &outValue) noexcept;
    static bool strToReal64(const char *str, r64_t &outValue) noexcept;


    //
    
    static char *timeStrFromSeconds(i64_t seconds, i32_t maxOutSize, char *outStr) noexcept;
    static void fpsStr(r32_t fps, i32_t maxOutSize, char *outStr) noexcept;


    static char randomNameChar() noexcept;
    static gr_err_t randomName(i32_t length, char *outStr) noexcept;
    static i32_t randomNameLength(const char *mask, const char *path) noexcept;
    static gr_err_t randomName(const char *mask, const char *path, i32_t maxOutSize, char *outStr) noexcept;

    
    
private:
	bool _checkExtraCapacity(i32_t needed) noexcept;
	void _removeData(i32_t index, i32_t symbolLength, i32_t length) noexcept;
    void _csvSplit_addValue(GrString &value, GrStringList &outArray, Trim trim) const noexcept;
};



/**
 *  @class GrStringSplitter
 *  @brief A utility class for splitting a string into parts based on user-defined delimiters.
 *
 *  This class provides functionality to break a given string into segments using custom delimiters
 *  specified by the user. Users can set the delimiters and then use the class to obtain a collection
 *  of substrings from the input string.
 *
 *  Example Usage:
 *  @code
 *      StringSplitter splitter(string, ";");
 *      while (splitter.next()) {
 *          std::cout << splitter.part() << std::endl;
 *      }
 *  @endcode
 */
class GrStringSplitter {

protected:
    const GrString *mString = nullptr;                  //!< Pointer to the source string.
    GrString::SplitMode mMode = GrString::SplitMode::CommaSeparated;    //!< Split mode, where to split.
    GrString::Trim mTrim = GrString::Trim::None;        //!< Trim mode for trimming the parts.
    GrString mDelimiter;                                //!< Where to split in SplitMode::Delimitter.
    i32_t mMaxPartLength = 10000;                       //!< Max length og parts.

    i32_t _mOffset = 0;                                  //!< Current offset for the algorithm.
    i32_t _mPartIndex = -1;                              //!< Current part index.
    GrString _mPart;                                     //!< Current part string.

public:
    GrStringSplitter(const GrString &string, const GrString &delimiter, GrString::Trim trim) noexcept {
        mString = &string;
        mMode = GrString::SplitMode::Delimiter;
        mDelimiter = delimiter;
        mTrim = trim;
        _mOffset = 0;
        _mPartIndex = -1;
    }

    GrStringSplitter(const GrString &string, GrString::SplitMode mode, GrString::Trim trim) noexcept {
        mString = &string;
        switch (mode) {
            case GrString::SplitMode::CommaSeparated:
            case GrString::SplitMode::Delimiter:
                mMode = GrString::SplitMode::Delimiter;
                mDelimiter = ",";
                break;

            case GrString::SplitMode::SpaceSeparated:
                mMode = mode;
                break;
        }
        mTrim = trim;
        _mOffset = 0;
        _mPartIndex = -1;
    }

    GrString part() noexcept { return _mPart; }
    const char *partUTF8() noexcept { return _mPart.utf8(); }
    bool partBoolean() noexcept { return _mPart.boolean(); }
    i32_t partInt32() noexcept { return _mPart.int32(); }
    i64_t partInt64() noexcept { return _mPart.int64(); }
    r32_t partReal32() noexcept { return _mPart.real32(); }
    r64_t partReal64() noexcept { return _mPart.real64(); }
    GrFix partFix() noexcept { return _mPart.fix(); }
    
    i32_t partIndex() const noexcept { return _mPartIndex; }

    bool next() noexcept;
};



/**
 *  @class GrStringList
 *  @brief Dynamic list of strings with memory management.
 *
 *  The GrStringList class provides a dynamic list to store strings, managing the memory
 *  allocation and deallocation for the stored strings. It offers various utility methods
 *  for manipulating and working with the list of strings.
 *
 *  ## Usage Example:
 *  @code
 *      GrStringList stringList;
 *
 *      // Adding strings to the list.
 *      stringList.add("Apple");
 *      stringList.add("Banana");
 *      stringList.add("Orange");
 *
 *      // Sorting the strings.
 *      stringList.sort();
 *
 *      // Removing a string
 *      stringList.remove("Banana");
 *
 *      // Counting the number of strings
 *      i32_t count = stringList.length();
 *  @endcode
 *
 *  The class ensures proper memory management for the stored strings, including allocation
 *  and deallocation, providing a convenient interface for working with dynamic lists of strings.
 */
class GrStringList : public GrRefObList {
        
public:
    GrStringList(i32_t capacity = 1) : GrRefObList(capacity) {
    }
    
    GrStringList(const GrString &string, const GrString &delimiter) : GrRefObList(64) {
        string.split(delimiter, *this, GrString::Trim::All);
    }

    ~GrStringList() {
    }
    
    virtual const char *className() const noexcept override { return "GrStringList"; }
    
    // Overloading the << operator.
    friend std::ostream& operator << (std::ostream &os, const GrStringList &stringList) {
        os << "GrStringList length: " << stringList.length() << std::endl;
        return os;
    }

    friend std::ostream& operator << (std::ostream &os, const GrStringList *stringList) {
        if (stringList != nullptr) {
            os << "GrStringList length: " << stringList->length() << std::endl;
        }
        else {
            os << "nullptr" << std::endl;
        }
        return os;
    }

    void clear() noexcept override { GrRefObList::clear(); }
    
//    i64_t length() const noexcept { return mLength; }
    
    GrString *stringAtIndex(i32_t index) noexcept {
        if (hasIndex(index)) {
            return (GrString *)refAtIndex(index);
        }
        else {
            return nullptr;
        }
    }
    
    i32_t countOccurrencies(const GrString &string) const noexcept {
        
        i32_t result = 0;
        
        for (i32_t i = 0; i < mLength; i++) {
            auto s = (GrString *)refAtIndex(i);
            if (s != nullptr) {
                if (s->compare(string) == 0) {
                    result++;
                }
            }
        }
        
        return result;
    }
    

    /**
     *  @brief Add string to end of list.
     */
    gr_err_t add(const GrString &string) noexcept {
        gr_err_t errCode = Gr::SUCCESS;
        auto s = new GrString(string);
        if (s == nullptr) {
            errCode = Gr::ERR_MEM_CANT_ALLOCATE;
        }
        else {
            errCode = addRefOb(s);
            GR_RELEASE(s);    // The created string will be managed by the array, so release it here!
        }
        return errCode;
    }
    

    /**
     *  @brief Add string to end of list only if it is not allready in the list.
     */
    gr_err_t addUnique(GrString &string) noexcept {
        if (countOccurrencies(string) < 1) {
            return add(string);
        }
        else {
            return Gr::SUCCESS;
        }
    }

    gr_err_t removeAtIndex(GrString &string) noexcept {
        if (countOccurrencies(string) < 1) {
            return add(string);
        }
        else {
            return Gr::SUCCESS;
        }
    }

    
    gr_err_t push(GrString &string) noexcept {
        return add(string);
    }

    gr_err_t push(const char *str) noexcept {
        return add(str);
    }
    
    gr_err_t push(GrString *string) noexcept {
        if (string != nullptr) {
            return add(*string);
        }
        return Gr::ERR_NULL_DATA;
    }

    GrString *pop() noexcept {
        return (GrString *)GrRefObList::pop();
    }
    
    GrString *top() noexcept {
        return (GrString *)GrRefObList::top();
    }
    
    bool compareTop(const GrString &string) noexcept {
        auto s = top();
        if (s != nullptr) {
            return s->compare(string);
        }
        else {
            return false;
        }
    }

    bool compareTop(const char *str) noexcept {
        auto s = top();
        if (s != nullptr) {
            return s->compare(str);
        }
        else {
            return false;
        }
    }
};



/**
 *  @brief Iterator for GrStringList objects.
 */
class GrStringListIterator : protected GrRefObListIterator {
    
    friend class GrStringList;
    
public:
    GrStringListIterator(const GrStringList &strings, bool reverseFlag = false) noexcept : GrRefObListIterator(&strings, reverseFlag) {}
    
    GrString *next() noexcept { return (GrString *)GrRefObListIterator::next(); }
    i64_t index() const noexcept { return GrRefObListIterator::index(); }
};



#endif  /* __GrString_h__ */
