//
//  GrFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 08.02.16.
//

#include "Gr.h"
#include "GrFile.h"
#include "GrVec2.h"
#include "GrVec3.h"
#include "GrFixVec2.h"
#include "GrFixVec3.h"
#include "GrMat3.h"
#include "GrRGB.h"
#include "GrFlags.h"
#include "GrString.h"

#include <unistd.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>
#include <cstdio>

#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>



GrFile::GrFile(const GrString &filePath) : GrRefOb() {

	mFilePath = filePath;

    mReadFlag = false;
    mWriteFlag = false;
    mAppendFlag = false;
    mCanOverwrite = false;

    mFileSize = 0;

    mErrCode = Gr::SUCCESS;
}



GrFile::~GrFile() noexcept {
	
	try {
        if (mVerboseFile) {
            mVerboseFile->mFileStream.flush();
            mVerboseFile->close();
            delete mVerboseFile;
        }
        
        mFileStream.close();  // Close the file explicitly.
        free(_mPosStack);
	}
	catch (...) {
		// Todo:!!!!!
	}
}




void GrFile::start(i32_t flags) {

    gr_err_t result = Gr::SUCCESS;

    try {

        mReadFlag = flags & Read;
        mWriteFlag = flags & Write;
        mAppendFlag = flags & Append;
        mBinaryFlag = flags & Binary;
        mCanOverwrite = flags & Overwrite;

        mFileExists = GrFile::fileExists(mFilePath);

        Gr::exc(mWriteFlag == true && mFileExists == true && mCanOverwrite == false, Gr::ERR_FILE_OVERWRITE_NOT_ALLOWED);

        std::ios_base::openmode streamMode = 0x0;

        if (mReadFlag) {
            streamMode |= std::ios::in;      // Open the file for reading.
        }
        
        if (mWriteFlag) {
            streamMode |= std::ios::out;     // Open the file for writing.
        }
        
        if (mAppendFlag) {
            streamMode |= std::ios::app;     // Append to the end of the file.
        }
         
        if (mBinaryFlag) {
            streamMode |= std::ios::binary;  // Open the file in binary mode.
        }

        if (mCanOverwrite) {
            streamMode |= std::ios::trunc;   // Truncate the file if it already exists.
        }

        // Todo: std::ios::ate: Move to the end of the file immediately after opening.
            
        mFileStream.open(mFilePath.utf8(), streamMode);

        Gr::exc(mFileStream.is_open() == false, Gr::ERR_FILE_CANT_OPEN);

        _updateFileSize();
    }
    catch (gr_err_t excValue) {
        mReadFlag = false;
        mWriteFlag = false;
        result = excValue;
    }
    
    Gr::exc(result != Gr::SUCCESS, result);
}



i64_t GrFile::_updateFileSize() noexcept {

    mFileStream.seekg(0, std::ios::end);        // Move the file pointer to the end.
    mFileSize = (i64_t)mFileStream.tellg();     // Get the position, which is the file size.
    mFileStream.seekg(0, std::ios::beg);        // Move the file pointer to the beginning.
    
    return mFileSize;
}



void GrFile::checkBeforeReading() const {

    Gr::exc(!mFileStream, Gr::ERR_FILE_INVALID_STREAM);
    Gr::exc(!mReadFlag, Gr::ERR_FILE_CANT_READ);
    Gr::exc(mFileSize < 1, Gr::ERR_FILE_IS_EMPTY);
}



void GrFile::checkBeforeWriting() const {
	
    Gr::exc(!mFileStream, Gr::ERR_FILE_INVALID_STREAM);
    Gr::exc(!mWriteFlag, Gr::ERR_FILE_CANT_WRITE);
}



gr_err_t GrFile::close() {

    i32_t errCode = Gr::SUCCESS;
    
    if (mFileStream) {
        mFileStream.close();
    }

    return errCode;
}



/**
 *  @brief Get file position.
 *
 *  @return The current file position.
 */
i64_t GrFile::pos() {
	
    Gr::exc(!mFileStream, Gr::ERR_FILE_INVALID_STREAM);
    const std::streampos pos = mFileStream.tellg();

    // Check for an error in determining the position.
    Gr::exc(pos == std::ios::pos_type(-1), Gr::ERR_FILE_CANT_GET_POS);
	
	return pos;
}



void GrFile::setPos(i64_t pos) {
    
    Gr::exc(!mFileStream, Gr::ERR_FILE_INVALID_STREAM);
    mFileStream.seekg(pos, std::ios::beg);
    Gr::exc(mFileStream.fail(), Gr::ERR_FILE_CANT_SET_POS);
}



void GrFile::skip(i64_t size) {

	if (size > 0) {
        auto currentPos = this->pos();
        auto newPos = currentPos + size;
        Gr::exc(newPos >= mFileSize, Gr::ERR_FILE_CANT_GET_POS);
        setPos(newPos);
	}
}



bool GrFile::mustSwap() const noexcept {

#if BYTE_ORDER == LITTLE_ENDIAN
	return mBigEndian;
#else
	return !mBigEndian;
#endif

}



void GrFile::read(size_t size, u8_t *outData) {

    if (outData) {
        mFileStream.read((char *)outData, size);
        auto n = mFileStream.gcount();
        if (n != size) {
            Gr::exc(Gr::ERR_FILE_READ_ERROR);
        }
        if (mFileStream.eof()) {
            Gr::exc(Gr::ERR_FILE_EOF);
        }
    }
    else {
        skip(size);
    }
}



/**
 *  @brief Read one line from a text file and store it in the provided string.
 *
 *  This function reads a single line of text from the text file, up to a specified maximum size,
 *  and stores it in the provided `outLine`. It can be used to read and retrieve text lines from
 *  the file.
 *
 *  @param size The maximum size of the line to be read.
 *  @param outLine A reference to a GrString where the read line will be stored.
 */
void GrFile::readLine(size_t size, GrString &outLine) {

    Gr::exc(size > INT32_MAX, Gr::ERR_BAD_ARGS);
    Gr::exc(!outLine.checkCapacity((i32_t)size), Gr::ERR_MEM_CANT_GROW);

    std::string line;
    std::getline(mFileStream, line);
    if (mFileStream.eof()) {
        Gr::exc(Gr::ERR_FILE_EOF);
    }
    else if (mFileStream.fail()) {
        Gr::exc(Gr::ERR_FILE_READ_ERROR);
    }
    outLine.set(line.c_str());
    return;
}



/**
 *  @brief Read binary data from a file while performing byte-swapping into a data buffer.
 *
 *  This internal function reads binary data from the file and performs byte-swapping as
 *  necessary based on the platform's endianness. The read data is stored in the provided
 *  `outData` buffer. It is designed for low-level data reading and should not be directly
 *  invoked by external code.
 *
 *  @param size The number of bytes to read from the file.
 *  @param outData A pointer to the destination data buffer where the read and swapped data
 *  will be stored.
 */
void GrFile::_readSwapped(size_t size, u8_t *outData) {
	
	if (outData) {
        Gr::exc(size > 64, Gr::ERR_FATAL);
		u8_t buffer[64];
		read(size, buffer);
		u8_t *d = outData;
		i32_t si = (i32_t)size;
        while (si--) {
            *d++ = buffer[si];
        }
	}
    else {
        skip(size);
    }
}



/**
 *  @brief Read binary data of a specified data type size from a file into a data buffer.
 *
 *  This internal function is responsible for reading binary data of a specified data type size
 *  from the file and storing it in the provided `outData` buffer. It is intended for low-level data
 *  reading and should not be directly called by external code.
 *
 *  @param typeSize The size (in bytes) of the data type to be read from the file.
 *  @param outData A pointer to the destination data buffer where the read data will be stored.
 */
void GrFile::_readDataType(size_t typeSize, u8_t *outData) {

	if (mustSwap())
		_readSwapped(typeSize, outData);
	else
		read(typeSize, outData);
}



/**
 *  @brief Read a single character from the file.
 *
 *  This function reads and returns a single character from the file. It is designed for reading
 *  individual characters and should be used when character-level input is required.
 *
 *  @return The character read from the file.
 */
char GrFile::readChar() {
    char c;
    read(1, (u8_t *)&c);
    return c;
}



/**
 *  @brief Read a string of a specified length from the file.
 *
 *  This function reads a string of the specified length from the file and stores it in
 *  the provided `outStr` character array. It is useful for reading fixed-length strings
 *  from the file.
 *
 *  @param maxLength The maximum length of the string to be read.
 *  @param outStr A pointer to the destination character array where the read string will be stored.
 */
void GrFile::readStr(i32_t maxLength, char *outStr) {
    
    Gr::exc(maxLength < 1 || outStr == nullptr, Gr::ERR_BAD_ARGS);

    if (outStr) {
        mFileStream.read((char *)outStr, maxLength);
        auto n = mFileStream.gcount();
        if (n > 0 && n <= maxLength) {
            outStr[n] = 0;
        }
        if (n != maxLength) {
            Gr::exc(Gr::ERR_FILE_READ_ERROR);
        }
        
        if (mFileStream.eof()) {
            Gr::exc(Gr::ERR_FILE_EOF);
        }
    }
}



/**
 *  @brief Read a UTF-8 encoded symbol from the file and store it in a character array.
 *
 *  This function reads a single UTF-8 encoded symbol from the file and stores it in the provided
 *  `outData` character array. It is designed for reading individual symbols encoded in UTF-8.
 *
 *  @param outData A pointer to the destination character array where the read UTF-8 symbol will be stored.
 *
 *  @return The number of bytes read for the UTF-8 symbol.
 *
 *  @throws `gr_err_t` if the end of the file (EOF) or an error is encountered.
 */
i32_t GrFile::readUTF8Symbol(char *outData) {
    
    int c = readChar();
    if (c == EOF) {
        Gr::exc(Gr::ERR_FILE_EOF);
    }

    _mUTF8SymbolLength = GrString::symbolLengthByStartByte(c);
    Gr::exc(_mUTF8SymbolLength < 1, Gr::ERR_FILE_UTF8_ERROR);

    i32_t index = 0;
    _mUTF8Buffer[index++] = c;
    while (index < _mUTF8SymbolLength) {
        c = readChar();
        if (c == EOF) {
            Gr::exc(Gr::ERR_FILE_EOF);
        }
        _mUTF8Buffer[index++] = c;
    }

    _mUTF8Buffer[index] = 0;
    if (outData) {
        for (i32_t i = 0; i < _mUTF8SymbolLength; i++)
            outData[i] = _mUTF8Buffer[i];
        outData[index] = 0;
    }
    
    return _mUTF8SymbolLength;
}



/**
 *  @brief Skip white space characters in the file.
 *
 *  This function reads and advances the file position, skipping over white space characters
 *  such as spaces, tabs, and newlines, until a non-white space character is encountered.
 *
 *  @return The number of white space characters skipped.
 */
size_t GrFile::skipWhiteSpace() {

    size_t n = 0;
    do {
        readUTF8Symbol();
        n++;
    } while (lastUTF8SymbolIsWhiteSpace());

    backward(1);
    
    return n - 1;
}



/**
 *  @brief Read a Four-Character Code (FourCC) from the file.
 *
 *  This function reads a FourCC from the file, which is a sequence of four characters used to
 *  represent an identifier or code. FourCCs are often used to identify file formats and data chunks.
 *
 *  @return The FourCC read from the file as a four-byte value.
 */
fourcc_t GrFile::readFourCC() {
    
    fourcc_t result = 0;

    result = (fourcc_t)readUInt8(); result <<= 8;
    result |= (fourcc_t)readUInt8(); result <<= 8;
    result |= (fourcc_t)readUInt8(); result <<= 8;
    result |= (fourcc_t)readUInt8();

    return result;
}



/**
 *  @brief Read data from the file and store it in a string.
 *
 *  This function reads data from the file and appends it to the provided `outString`.
 *  It is designed to read content from the file and store it in a string data type.
 *
 *  @param [out] outString The string where the read data will be appended.
 *
 *  @return A `gr_err_t` value indicating the result of the operation.
 */
gr_err_t GrFile::readToString(GrString &outString) {

    gr_err_t result = Gr::SUCCESS;

    try {
        i64_t size = this->size();
        Gr::exc(size > GR_MAX_I32, Gr::ERR_UNSUPPORTED_SIZE);

        if (!outString.checkCapacity((i32_t)size + 1))
            Gr::exc(Gr::ERR_MEM_CANT_ALLOCATE);

        char *p = outString.dataPtr();

        // setPos(0);
        readStr((i32_t)size, p);

        outString._updateInternalLengthInfo();
    }
    catch (gr_err_t excValue) {
        if (excValue != Gr::ERR_FILE_EOF) {
            result = excValue;
        }
    }

    return result;
}



/**
 *  @brief Read data from the file and store it in a string.
 *
 *  This function reads a specific amount of chars from the file and stores it in the provided
 *  `outString`. It can be used to read and retrieve strings, in example strings for identification
 *  in data files.
 *
 *  @param size The number of chars to read.
 *  @param outString A reference to a GrString where the read chars will be stored.
 */
void GrFile::readToString(size_t size, GrString &outString) {

    Gr::exc(size > INT32_MAX, Gr::ERR_FILE_CANT_READ);

    if (!outString.checkCapacity((i32_t)size + 1))
        Gr::exc(Gr::ERR_FILE_CANT_READ);

    readStr((i32_t)size, outString.dataPtr());

    outString._updateInternalLengthInfo();
}



i8_t GrFile::readInt8() { i8_t value; read(1, (u8_t *)&value); return value; }
u8_t GrFile::readUInt8() { u8_t value; read(1, &value); return value; }
i16_t GrFile::readInt16() { i16_t value; _readDataType(2, (u8_t *)&value); return value; }
u16_t GrFile::readUInt16() { u16_t value; _readDataType(2, (u8_t *)&value); return value; }
i32_t GrFile::readInt32() { i32_t value; _readDataType(4, (u8_t *)&value); return value; }
u32_t GrFile::readUInt32() { u32_t value; _readDataType(4, (u8_t *)&value); return value; }
i64_t GrFile::readInt64() { i64_t value; _readDataType(8, (u8_t *)&value); return value; }
u64_t GrFile::readUInt64() { u64_t value; _readDataType(8, (u8_t *)&value); return value; }
r32_t GrFile::readReal32() { r32_t value; _readDataType(4, (u8_t *)&value); return value; }
r64_t GrFile::readReal64() { r64_t value; _readDataType(8, (u8_t *)&value); return value; }

r64_t GrFile::readFixPoint8_8() { i16_t v = readInt16(); return (r64_t)v / 256; }
r64_t GrFile::readFixPoint16_16() { i32_t v = readInt32(); return (r64_t)v / 65536; }
r64_t GrFile::readFixPointU16_16() { u32_t v = readUInt32(); return (r64_t)v / 65536; }
r64_t GrFile::readFixPoint2_30() { i32_t v = readInt32(); return (r64_t)v / 1073741824; }


void GrFile::readVec2d(GrVec2d *outVec) {
    
    GrVec2d result;

    result.mX = readReal64();
    result.mY = readReal64();

    if (outVec) {
        *outVec = result;
    }
}


/**
 *  @brief Read an array of 8-bit unsigned integers from the file.
 *
 *  This function reads an array of 8-bit unsigned integers from the file and stores it in
 *  the provided `outArray`. It is designed for reading a sequence of 8-bit values.
 *
 *  @param length The number of 8-bit unsigned integers to read from the file.
 *  @param outArray A pointer to the destination array where the read values will be stored.
 */
void GrFile::readUInt8Array(size_t length, u8_t *outArray) {
    
    if (outArray) {
        for (size_t i = 0; i < length; i++)
            outArray[i] = readUInt8();
    }
    else
        skip(length);
}



/**
 *  @brief Read an array of 16-bit unsigned integers from the file.
 *
 *  This function reads an array of 16-bit unsigned integers from the file and stores them in
 *  the provided `outArray`. It is designed for reading a sequence of 16-bit values.
 *
 *  @param length The number of 16-bit unsigned integers to read from the file.
 *  @param outArray A pointer to the destination array where the read values will be stored.
 */
void GrFile::readUInt16Array(size_t length, u16_t *outArray) {
	
	if (outArray) {
		for (size_t i = 0; i < length; i++)
			outArray[i] = readUInt16();
	}
	else
		skip(length * sizeof(u16_t));
}



/**
 *  @brief Read a 3x3 matrix related to a QuickTime movie from the file.
 *
 *  This function reads a 3x3 matrix associated with a QuickTime movie from the file
 *  and stores it in the provided `outMatrix`. It is designed for reading movie-related
 *  transformation matrices.
 *
 *  @param [out] outMatrix The 3x3 matrix representing a transformation related to a QuickTime movie.
 */
void GrFile::readQTMovieMat3(GrMat3f &outMatrix) {
	
	r32_t v[9];
	v[0] = readFixPoint16_16();
	v[1] = readFixPoint16_16();
	v[2] = readFixPoint2_30();
	v[3] = readFixPoint16_16();
	v[4] = readFixPoint16_16();
	v[5] = readFixPoint2_30();
	v[6] = readFixPoint16_16();
	v[7] = readFixPoint16_16();
	v[8] = readFixPoint2_30();
	outMatrix.set(v);
}



/**
 *  @brief Read QuickTime movie atom size and type information from the file.
 *
 *  This function reads QuickTime movie atom size and type information from the file
 *  and stores them in the provided `outAtomSize` and `outAtomType` variables.
 *  It is designed for extracting information about QuickTime movie atom structures.
 *
 *  @param [out] outAtomSize A pointer to store the size of the movie atom.
 *  @param [out] outAtomType A pointer to store the type of the movie atom (FourCC).
 *
 *  @return `true` if more atoms can be read, `false` if this was the last readable atom.
 */
bool GrFile::readQTMovieAtomType(u64_t *outAtomSize, fourcc_t *outAtomType) {

	u32_t atomSize32;
	u64_t atomSize;
	fourcc_t atomType;
	bool lastAtom = false;

	atomSize32 = readUInt32();
	atomType = readFourCC();
	
	if (atomSize32 == 1) {			// Extended size
		atomSize = readUInt64();
	}
	else if (atomSize32 == 0) {		// Last atom
		lastAtom = true;
		atomSize = mFileSize - pos() + 8;
	}
	else
		atomSize = atomSize32;
	
	if (outAtomSize)
		*outAtomSize = atomSize;

	if (outAtomType)
		*outAtomType = atomType;
	
	return !lastAtom;
}



/**
 *  @brief Read a value from a TIFF file based on the specified field type.
 *
 *  This function reads a value from a TIFF file, interpreting it based on the provided field type.
 *  It is designed for extracting values from TIFF files using specific field types.
 *
 *  @param fieldType The type of field indicating how to interpret the value.
 *
 *  @return The value read from the TIFF file, interpreted according to the field type.
 */
u32_t GrFile::readTIFFValue(u16_t fieldType) {
    
    u32_t result = 0;
    i32_t skipN = 4;
    
    switch (fieldType) {
        case 1: result = readUInt8(); skipN = 3; break; // Byte
        case 2: skipN = 3; break; // ASCII, TODO: Check!
        case 3: result = readUInt16(); skipN = 2; break; // 16-bit unsigned hort
        case 4: result = readUInt32(); skipN = 0; break; // 32-bit unsigned long
    }
    
    skip(skipN);
    
    return result;
}



/**
 *  @brief Check if the last UTF-8 encoded symbol in the file is a white space character.
 *
 *  This function examines the last UTF-8 encoded symbol in the file and determines whether it
 *  represents a white space character,
 *  such as a space, tab, or newline.
 *
 *  @return `true` if the last symbol is a white space character, `false` otherwise.
 */
bool GrFile::lastUTF8SymbolIsWhiteSpace() noexcept {
    
    char c = _mUTF8Buffer[0];
    return _mUTF8SymbolLength == 1 && (c == 0x20 || c == 0x09 || c == 0x0d || c == 0x0a || c == 0x0c || c == 0x0b);
}



/**
 *  @brief Compare the last UTF-8 encoded symbol in the file with a given symbol.
 *
 *  This function compares the last UTF-8 encoded symbol in the file with the specified UTF-8
 *  encoded symbol provided as an argument and returns whether they are equal.
 *
 *  @param symbol A pointer to the UTF-8 encoded symbol for comparison.
 *
 *  @return `true` if the last symbol matches the provided symbol, `false` otherwise.
 */
bool GrFile::compareLastUTF8Symbol(const char *symbol) noexcept {
    
    return strcmp(_mUTF8Buffer, symbol) == 0;
}



/**
 *  @brief Write binary data to the file.
 *
 *  This function writes the specified binary data to the file. It is designed for writing raw binary data.
 *
 *  @param data A pointer to the binary data to be written.
 *  @param length The number of bytes to write to the file.
 *
 *  @throws `gr_err_t` if something went wrong.
 */
void GrFile::write8BitData(const u8_t *data, size_t length) {
	
    if (mVerboseFlag) {
        mVerboseFile->writeTextInt64(pos());
        mVerboseFile->writeColon();
        mVerboseFile->writeTextInt64(length);
        mVerboseFile->writeColon();
        if (length == 2 || length == 4) {
            for (size_t i = 0; i < length; i++) {
                mVerboseFile->writeTextUInt32(data[i]);
                mVerboseFile->writeSpace();
            }
            mVerboseFile->writeStr("| ");
            mVerboseFile->writeSpace();
            for (size_t i = 0; i < length; i++) {
                mVerboseFile->writeTextUInt32Hex(data[i]);
                mVerboseFile->writeSpace();
            }
            mVerboseFile->writeStr("| ");
            if (length == 2) {
                u16_t value = *(u16_t *)data;
                mVerboseFile->writeTextUInt32(value);
                mVerboseFile->writeSpace();
                value = Gr::swapBytesInt16(value);
                mVerboseFile->writeTextUInt32(value);
                mVerboseFile->writeSpace();
            }
            else if (length == 4) {
                u32_t value = *(i32_t *)data;
                mVerboseFile->writeTextUInt32(value);
                mVerboseFile->writeSpace();
                value = Gr::swapBytesInt32(value);
                mVerboseFile->writeTextUInt32(value);
            }
        }
        else {
            size_t n = GR_MIN(length, 256);
            for (size_t i = 0; i < n; i++) {
                mVerboseFile->writeTextUInt32(data[i]);
                mVerboseFile->writeSpace();
            }
            if (n < length) {
                mVerboseFile->writeStr(" ... and ");
                mVerboseFile->writeTextInt64((i64_t)(length - n));
                mVerboseFile->writeStr(" more bytes");
            }
        }
        mVerboseFile->writeNewLine();
    }

    Gr::exc(!data, Gr::ERR_NULL_DATA);
    mFileStream.write((const char *)data, length);
    Gr::exc(mFileStream.fail(), Gr::ERR_FILE_CANT_WRITE);
}



void GrFile::write16BitData(const u16_t *data, size_t length) {
    
    Gr::exc(!data, Gr::ERR_NULL_DATA);
    auto p = data;
    for (size_t i = 0; i < length; i++) {
        writeUInt16(*p++);
    }
}



void GrFile::write32BitData(const u32_t *data, size_t length) {
    
    Gr::exc(!data, Gr::ERR_NULL_DATA);
    auto p = data;
    for (size_t i = 0; i < length; i++) {
        writeUInt32(*p++);
    }
}



void GrFile::write64BitData(const u64_t *data, size_t length) {
    
    Gr::exc(!data, Gr::ERR_NULL_DATA);
    auto p = data;
    for (size_t i = 0; i < length; i++) {
        writeUInt64(*p++);
    }
}



void GrFile::writeData(i32_t typeSize, const void *data, size_t length) {
    
    switch (typeSize) {
        case 1:
            write8BitData((u8_t *)data, length);
            break;
            
        case 2:
            write16BitData((u16_t *)data, length);
            break;
            
        case 4:
            write32BitData((u32_t *)data, length);
            break;
            
        case 8:
            write64BitData((u64_t *)data, length);
            break;
            
        default:
            Gr::exc(Gr::ERR_UNSUPPORTED_DATA_TYPE);
    }
}



/**
 *  @brief Write binary data to the file in a swapped (byte order reversed) format.
 *
 *  This function writes the specified binary data to the file in a swapped format, where the byte
 *  order is reversed. It is intended for internal use to write binary data in a specific byte order.
 *
 *  @param data A pointer to the binary data to be written in swapped format.
 *  @param size The number of bytes to write to the file.
 */
void GrFile::_writeSwapped(const u8_t *data, size_t size) {

    Gr::exc(!data, Gr::ERR_NULL_DATA);
    Gr::exc(size > 64, Gr::ERR_FATAL);
	
	u8_t buffer[64];
	u8_t *d = buffer;
	i32_t si = (i32_t)size;
	while (si--)
		*d++ = data[si];
	write8BitData(buffer, size);
}


/**
 *  @brief Write data byte by byte in the endianness of the operating system.
 *
 *  This function writes data byte by byte, respecting the endianness (byte order) used by the
 *  operating system. It is designed to work with basic data types, such as i16_t, i32_t, r32_t, etc.
 *
 *  @param data Pointer to the data to be written.
 *  @param size The size of the data type in bytes.
 */
void GrFile::_writeDataType(const u8_t *data, size_t size) {

	if (mustSwap())
		_writeSwapped(data, size);
	else
		write8BitData(data, size);
}



void GrFile::writeFixLengthString(const GrString &string, i32_t length) {

    if (length > 0) {
        char buffer[length];
        string.fillBuffer(length, buffer);
        write8BitData((u8_t *)buffer, length);
    }
}



/**
 *  @brief Write a FOURCC (Four Character Code) information.
 *
 *  This function is used to write a FOURCC value, which is a four-character code
 *  commonly used to represent various data formats or identifiers. It is often
 *  used in multimedia applications and file formats.
 *
 *  @param value The FOURCC value to write.
 */
void GrFile::writeFourCC(fourcc_t value) {

	char buffer[5];
	Gr::fourCCToStr(value, buffer);
	write8BitData((u8_t *)buffer, 4);
}



void GrFile::writeBool(bool value) { writeInt8(value == 0 ? 0 : 1); }
void GrFile::writeInt8(i8_t value) { write8BitData((u8_t *)&value, 1); }
void GrFile::writeUInt8(u8_t value) { write8BitData(&value, 1); }
void GrFile::writeInt16(i16_t value) { _writeDataType((u8_t *)&value, 2); }
void GrFile::writeUInt16(u16_t value) { _writeDataType((u8_t *)&value, 2); }
void GrFile::writeInt32(i32_t value) { _writeDataType((u8_t *)&value, 4); }
void GrFile::writeUInt32(u32_t value) { _writeDataType((u8_t *)&value, 4); }
void GrFile::writeInt64(i64_t value) { _writeDataType((u8_t *)&value, 8); }
void GrFile::writeUInt64(u64_t value) { _writeDataType((u8_t *)&value, 8); }
void GrFile::writeReal32(r32_t value) { _writeDataType((u8_t *)&value, 4); }
void GrFile::writeReal64(r64_t value) { _writeDataType((u8_t *)&value, 8); }
void GrFile::writeFix(const GrFix &value) { _writeDataType((u8_t *)value._valuePtr(), 8); }

void GrFile::writeVec2d(const GrVec2d &vec) {
    writeReal64(vec.mX);
    writeReal64(vec.mY);
}

void GrFile::writeVec3d(const GrVec3d &vec) {
    writeReal64(vec.mX);
    writeReal64(vec.mY);
    writeReal64(vec.mZ);
}


/**
 *  @brief Write a null-terminated C-string to the file.
 *
 *  This function writes the provided null-terminated C-string to the file. It is designed to
 *  append a string to the file's content.
 *
 *  @param str A pointer to the null-terminated C-string to be written.
 */
void GrFile::writeStr(const char *str) {

    size_t length = str ? strlen(str) : 0;
    if (length > 0) {
        while (*str) {
            if (*str == '"')
                writeChar('\\');
            writeChar(*str);
            str++;
        }
    }
}



/**
 *  @brief Write a GrString to the file.
 *
 *  This function writes the contents of the provided GrString to the file. It is designed to
 *  append the string to the file's content.
 *
 *  @param string The GrString to be written to the file.
 */
void GrFile::writeString(const GrString &string) {

    writeStr(string.utf8());
}



/**
 *  @brief Write a Pascal-style string to the file.
 *
 *  This function writes a Pascal-style string to the file, consisting of a single byte
 *  representing the string length followed by the string content. It is designed for
 *  storing Pascal-style strings in the file.
 *
 *  @param str A pointer to the null-terminated C-string to be written as a Pascal-style string.
 *
 *  @return The number of bytes written, including the length byte and string content.
 */
i32_t GrFile::writePascalStr(const char *str) {

	size_t length = str ? strlen(str) : 0;
	if (length > 0) {
		if (length > 255)
			length = 255;
		writeUInt8((u8_t)length);
		write8BitData((u8_t *)str, length);
	}

	return (i32_t)length;
}



/**
 *  @brief Write an indentation to the file.
 *
 *  This function writes an indentation, typically consisting of whitespace characters,
 *  to the file. It is designed to help format and structure the content in the file.
 */
void GrFile::writeIndent() {

	if (mIndent > 0) {
		for (i32_t i = 0; i < mIndent; i++) {
			writeChar('\t');
		}
	}
}



/**
 *  @brief Write a key to the file.
 *
 *  This function writes a key, typically used for configuration settings or data identifiers,
 *  to the file. It is designed to add key information to the file's content.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 */
void GrFile::writeKey(const char *key) {
	
	writeIndent();
    writeStr(key);
    writeColon();
}



/**
 *  @brief Write a key-value pair as a line to the file.
 *
 *  This function writes a key-value pair as a line to the file. It is designed for adding structured
 *  data, such as configuration settings or data pairs, to the file's content.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 *  @param value A pointer to the null-terminated C-string representing the corresponding value.
 */
void GrFile::writeLine(const char *key, const char *value) {
	
	writeKey(key);
    writeStr(value);
    writeNewLine();
}



/**
 *  @brief Write a key-boolean value pair as a line to the file.
 *
 *  This function writes a key-boolean value pair as a line to the file. It is designed for adding
 *  structured data, such as configuration settings or data pairs, where the value is a boolean,
 *  to the file's content.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 *  @param value The boolean value associated with the key.
 */
void GrFile::writeLineBool(const char *key, bool value) {
	
	writeKey(key);
	writeTextBool(value);
	writeNewLine();
}



/**
 *  @brief Write a key-32-bit integer value pair as a line to the file.
 *
 *  This function writes a key-32-bit integer value pair as a line to the file. It is designed for
 *  adding structured data, such as configuration settings or data pairs, where the value is a
 *  32-bit integer, to the file's content.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 *  @param value The 32-bit integer value associated with the key.
 */
void GrFile::writeLineInt32(const char *key, i32_t value) {

	writeKey(key);
	writeTextInt32(value);
	writeNewLine();
}



/**
 *  @brief Write a key-32-bit real value pair as a line to the file.
 *
 *  This function writes a key-32-bit real value pair as a line to the file. It is designed for
 *  adding structured data, such as configuration settings or data pairs, where the value is a
 *  32-bit real number with a specified number of fractional digits, to the file's content.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 *  @param value The 32-bit real value associated with the key.
 *  @param fractionalDigits (Optional, default: 4) The number of fractional digits to include in the value.
*/
void GrFile::writeLineReal32(const char *key, i32_t value, i32_t fractionalDigits) {
	
	writeKey(key);
	writeTextReal32(value, fractionalDigits);
	writeNewLine();
}



/**
 *  @brief Write a key-GrFix value pair as a line to the file.
 *
 *  This function writes a key-GrFix value pair as a line to the file. It is designed for adding
 *  structured data, such as configuration settings or data pairs, where the value is a GrFix
 *  fixed-point number, to the file's content.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 *  @param value The GrFix fixed-point value associated with the key.
 */
void GrFile::writeLineFix(const char *key, const GrFix &value) {
    
    writeKey(key);
    writeTextFix(value);
    writeNewLine();
}



/**
 *  @brief Write a formatted key-value pair as a line to the file.
 *
 *  This function writes a formatted key-value pair as a line to the file. It is designed for adding
 *  structured data, such as configuration settings or data pairs, where the value is generated
 *  based on a format string and optional arguments.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 *  @param format A format string (similar to printf) used to format the value.
 *  @param ... Optional arguments to be formatted and included as the value.
 */
void GrFile::writeLineFormatted(const char *key, const char *format, ...) {
	
    writeKey(key);
	
	va_list args;
	va_start(args, format);
	
	vsnprintf(_mWriteBuffer, WRITE_BUFFER_SIZE, format, args);
	va_end(args);

    write8BitData((u8_t *)_mWriteBuffer, strlen(_mWriteBuffer));
    writeNewLine();
}



/**
 *  @brief Write a key-C-string value pair as a line to the file.
 *
 *  This function writes a key-C-string value pair as a line to the file. It is designed for adding
 *  structured data, such as configuration settings or data pairs, where the value is a
 *  null-terminated C-string, to the file's content.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 *  @param str A pointer to the null-terminated C-string representing the value.
 */
void GrFile::writeLineStr(const char *key, const char *str) {
	
	writeKey(key);
    writeQuote();
	writeStr(str);
    writeQuote();
	writeNewLine();
}



/**
 *  @brief Write a key-GrString value pair as a line to the file.
 *
 *  This function writes a key-GrString value pair as a line to the file. It is designed for adding
 *  structured data, such as configuration settings or data pairs, where the value is a GrString
 *  object, to the file's content.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 *  @param string The GrString object representing the value.
 */
void GrFile::writeLineString(const char *key, const GrString &string) {
    
    writeLineStr(key, string.utf8());
}



/**
 *  @brief Write a key-GrVec2d value pair as a line to the file.
 *
 *  This function writes a key-GrVec2d value pair as a line to the file. It is designed for adding
 *  structured data, such as configuration settings or data pairs, where the value is a GrVec2d 2D
 *  vector with a specified number of fractional digits, to the file's content.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 *  @param vec The GrVec2d 2D vector representing the value.
 *  @param fractionalDigits (Optional, default: 4) The number of fractional digits to include in the vector's components.
 */
void GrFile::writeLineVec2(const char *key, const GrVec2d &vec, i32_t fractionalDigits) {
    
    writeKey(key);
    writeTextVec2(vec, fractionalDigits);
    writeNewLine();
}



/**
 *  @brief Write a key-GrVec3d value pair as a line to the file.
 *
 *  This function writes a key-GrVec3d value pair as a line to the file. It is designed for adding
 *  structured data, such as configuration settings or data pairs, where the value is a GrVec3d 3D
 *  vector with a specified number of fractional digits, to the file's content.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 *  @param vec The GrVec3d 3D vector representing the value.
 *  @param fractionalDigits (Optional, default: 4) The number of fractional digits to include in the vector's components.
 */
void GrFile::writeLineVec3(const char *key, const GrVec3d &vec, i32_t fractionalDigits) {
    
    writeKey(key);
    writeTextVec3(vec, fractionalDigits);
    writeNewLine();
}



/**
 *  @brief Write a key-GrRGB value pair as a line to the file.
 *
 *  This function writes a key-GrRGB value pair as a line to the file. It is designed for adding
 *  structured data, such as configuration settings or data pairs, where the value is a GrRGB RGB
 *  color with a specified number of fractional digits for its components, to the file's content.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 *  @param rgb The GrRGB RGB color representing the value.
 *  @param fractionalDigits (Optional, default: 4) The number of fractional digits to include in the color's components.
 */
void GrFile::writeLineRGB(const char *key, const GrRGB &rgb, i32_t fractionalDigits) {
    
    writeKey(key);
    writeTextRGB(rgb, fractionalDigits);
    writeNewLine();
}



/**
 *  @brief Write a key-GrRangeRectd value pair as a line to the file in hexadecimal format.
 *
 *  This function writes a key-GrRangeRectd value pair as a line to the file, representing a
 *  rectangular range. It is designed for adding structured data, such as configuration settings
 *  or data pairs, where the value is a GrRangeRectd rectangular range, and it's written in
 *  hexadecimal format.
 *
 *  @param key A pointer to the null-terminated C-string representing the key.
 *  @param rect The GrRangeRectd representing the value to be written in hexadecimal format.
 */
void GrFile::writeLineRangeRectHex(const char *key, const GrRangeRectd &rect) {
    
    writeKey(key);
    writeTextRangeRectHex(rect);
    writeNewLine();
}



/**
 *  @brief Write a GrString as quoted text to the file.
 *
 *  This function writes a GrString as quoted text to the file. It is designed for adding textual
 *  data to the file's content.
 *
 *  @param string The GrString to be written to the file as text.
 */
void GrFile::writeQoutedText(const GrString &string) {

    _openLineSpace();
    writeQuote();
    writeString(string);
    writeQuote();
}



void GrFile::writeTextBool(bool value) {

    _openLineSpace();
    writeStr(value == 0 ? "0" : "1");
}


void GrFile::writeTextInt32(i32_t value) {
	
	char buffer[20];
	snprintf(buffer, 20, "%d", value);
    _openLineSpace();
	writeStr(buffer);
}



void GrFile::writeTextUInt32(u32_t value) {
	
	char buffer[20];
	snprintf(buffer, 20, "%d", value);
    _openLineSpace();
	writeStr(buffer);
}



void GrFile::writeTextUInt32Hex(u32_t value) {
	
	char buffer[20];
	snprintf(buffer, 20, "0x%X", value);
    _openLineSpace();
	writeStr(buffer);
}



void GrFile::writeTextInt64(i64_t value) {

	char buffer[20];
	snprintf(buffer, 20, "%lld", value);
    _openLineSpace();
	writeStr(buffer);
}



void GrFile::writeTextReal32(r32_t value, i32_t fractionalDigits) {

	char buffer[60];
	GrString::strFromReal(value, fractionalDigits, 60, buffer);
    _openLineSpace();
	writeStr(buffer);
}



void GrFile::writeTextReal32Hex(r32_t value) {

	char buffer[11];	// 10 characters + EOS
    GrString::strHexFromReal32(value, true, buffer);
    _openLineSpace();
	writeStr(buffer);
}



void GrFile::writeTextReal32AsInt(r32_t value, i32_t f) {

	char buffer[100];
    snprintf(buffer, 100, "%lld", (i64_t)std::round((r64_t)value * (r64_t)f));
    _openLineSpace();
	writeStr(buffer);
}



void GrFile::writeTextReal64(r64_t value, i32_t fractionalDigits) {

	char buffer[100];
    GrString::strFromReal(value, fractionalDigits, 100, buffer);
    _openLineSpace();
	writeStr(buffer);
}



void GrFile::writeTextReal64Hex(r64_t value) {
	
	char buffer[19];	// 18 characters + EOS
    GrString::strHexFromReal64(value, true, buffer);
    _openLineSpace();
	writeStr(buffer);
}



void GrFile::writeTextReal64AsInt(r64_t value, i32_t f) {
	
	char buffer[100];
    snprintf(buffer, 100, "%lld", (i64_t)std::round(value * (r64_t)f));
    _openLineSpace();
	writeStr(buffer);
}



void GrFile::writeTextFix(const GrFix &value) {
    
    char buffer[GrFix::STR_BUFFER_SIZE];
    value.toStr(buffer, GrFix::STR_BUFFER_SIZE, GR_FIX_DECIMAL_PRECISION);
    _openLineSpace();
    writeStr(buffer);
}



void GrFile::writeTextVec2(const GrVec2d &vec, i32_t fractionalDigits) {

    _openLineSpace();
    mOpenLineSkip = 2;
    writeChar('[');
    writeTextReal32(vec.mX, fractionalDigits); writeSpace();
    writeTextReal32(vec.mY, fractionalDigits);
    writeChar(']');
}



void GrFile::writeTextVec3(const GrVec3d &vec, i32_t fractionalDigits) {

    _openLineSpace();
    mOpenLineSkip = 3;
    writeChar('[');
    writeTextReal32(vec.mX, fractionalDigits); writeSpace();
    writeTextReal32(vec.mY, fractionalDigits); writeSpace();
    writeTextReal32(vec.mZ, fractionalDigits);
    writeChar(']');
}



void GrFile::writeTextFixVec2(const GrFixVec2 &vec) {

    _openLineSpace();
    mOpenLineSkip = 2;
    writeChar('[');
    writeTextFix(vec.mX); writeSpace();
    writeTextFix(vec.mY);
    writeChar(']');
}



void GrFile::writeTextFixVec3(const GrFixVec3 &vec) {

    _openLineSpace();
    mOpenLineSkip = 3;
    writeChar('[');
    writeTextFix(vec.mX); writeSpace();
    writeTextFix(vec.mY); writeSpace();
    writeTextFix(vec.mZ);
    writeChar(']');
}



void GrFile::writeTextVec3Hex(const GrVec3d &vec) {

    _openLineSpace();
    mOpenLineSkip = 3;
    writeChar('[');
    writeTextReal64Hex(vec.mX); writeSpace();
    writeTextReal64Hex(vec.mY); writeSpace();
    writeTextReal64Hex(vec.mZ); writeSpace();
    writeChar(']');

}



void GrFile::writeTextRangeRectHex(const GrRangeRectd &rect) {
    
    _openLineSpace();
    mOpenLineSkip = 4;
    writeChar('[');
    writeTextReal64Hex(rect.mMinX); writeSpace();
    writeTextReal64Hex(rect.mMinY); writeSpace();
    writeTextReal64Hex(rect.mMaxX); writeSpace();
    writeTextReal64Hex(rect.mMaxY);
    writeChar(']');
}



void GrFile::writeTextRGB(const GrRGB &rgb, i32_t fractionalDigits) {

    _openLineSpace();
    mOpenLineCounter = -2;
    writeChar('[');
    writeTextReal32(rgb.mData[0], fractionalDigits); writeSpace();
    writeTextReal32(rgb.mData[1], fractionalDigits); writeSpace();
	writeTextReal32(rgb.mData[2], fractionalDigits);
    writeChar(']');
}



void GrFile::writeTextFlags(GrFlags flags) {
	
	writeTextUInt32Hex(flags.value());
}



void GrFile::writeClass(const GrString &className) {

    if (!mOpenLineMode)
        writeIndent();
    
    writeString(className);
    
    if (mOpenLineMode) {
        writeStr(" { ");
    }
    else {
        writeStr(" {");
        writeNewLine();
    }
    
    mLastWriteCommand = WriteCommand::ClassBegin;

    mIndent++;
}



void GrFile::writeClassEnd() {

    mIndent--;
    if (mOpenLineMode) {
        writeStr(" }");
    }
    else {
        writeIndent();
        writeStr("}");
    }

    writeNewLine();

    mLastWriteCommand = WriteCommand::ClassEnd;
}



/**
 *  @brief Check if the file has a TIFF signature.
 *
 *  This function checks whether the file has a TIFF signature, which indicates that the file may
 *  be a TIFF image.
 *
 *  @return `true` if the file has a TIFF signature, indicating it may be a TIFF image; otherwise, `false`.
 */
bool GrFile::hasTiffSignature() {

	bool result = false;

	try {
        i64_t rememberedPos = pos();
		setPos(0);
		fourcc_t signature = readFourCC();
		fourcc_t mm = Gr::buildFourCC(0x4D, 0x4D, 0x00, 0x2A);	// MM
		fourcc_t ii = Gr::buildFourCC(0x49, 0x49, 0x2A, 0x00);	// II

		setPos(rememberedPos);
		result = signature == mm || signature == ii;
	}
	catch (...) {
	}

	return result;
}



/**
 *  @brief Check if the file has a Digital Negative (DNG) signature.
 *
 *  This function checks whether the file has a Digital Negative (DNG) signature, indicating that
 *  the file may be a DNG image.
 *
 *  @return `true` if the file has a DNG signature, indicating it may be a DNG image; otherwise, `false`.
 */
bool GrFile::hasDNGSignature() {

	return hasTiffSignature();
}



/**
 *  @brief Check if the file has an Audio Interchange File Format (AIFF) signature.
 *
 *  This function checks whether the file has an Audio Interchange File Format (AIFF) signature,
 *  indicating that the file may be in AIFF audio format.
 *
 *  @return `true` if the file has an AIFF signature, indicating it may be in AIFF audio format; otherwise, `false`.
 */
bool GrFile::hasAIFFSignature() {

	bool result = false;

	try {
		i64_t rememberedPos = pos();
	
		setPos(0);
		fourcc_t formChunkID = readFourCC();
		if (formChunkID == 'FORM') {
			skip(4);
			fourcc_t formTypeID = readFourCC();
			if (formTypeID == 'AIFF')
				result = true;
		}

		setPos(rememberedPos);
	}
	catch (...) {
	}
	
	return result;
}



/**
 *  @brief Check if the file has an Audio Interchange File Format for Compression (AIFC) signature.
 *
 *  This function checks whether the file has an Audio Interchange File Format for Compression (AIFC)
 *  signature, indicating that the file may be in AIFC audio format.
 *
 *  @return `true` if the file has an AIFC signature, indicating it may be in AIFC audio format; otherwise, `false`.
 */
bool GrFile::hasAIFCSignature() {
	
	bool result = false;
	
	try {
		i64_t rememberedPos = pos();
		setPos(0);
	
		fourcc_t formChunkID = readFourCC();
		if (formChunkID == 'FORM') {
			skip(4);
			fourcc_t formTypeID = readFourCC();
			if (formTypeID == 'AIFC')
				result = true;
		}
	
		setPos(rememberedPos);
	}
	catch (...) {
	}
		
	return result;
}



/**
 *  @brief Check if the file has a Waveform Audio File Format (WAV) signature.
 *
 *  This function checks whether the file has a Waveform Audio File Format (WAV) signature,
 *  indicating that the file may be in WAV audio format.
 *
 *  @return `true` if the file has a WAV signature, indicating it may be in WAV audio format; otherwise, `false`.
 */
bool GrFile::hasWAVESignature() {
	
	bool result = false;
	
	try {
		i64_t rememberedPos = pos();
	
		setPos(0);
		fourcc_t formChunkID = readFourCC();
		if (formChunkID == 'RIFF') {
			skip(4);
			fourcc_t formTypeID = readFourCC();
			if (formTypeID == 'WAVE')
				result = true;
		}
	
		setPos(rememberedPos);
	}
	catch (...) {
	}
	
	return result;
}



/**
 *  @brief Check if the file has a QuickTime signature.
 *
 *  This function checks whether the file has a QuickTime signature, indicating that the file may
 *  be in QuickTime format.
 *
 *  @return `true` if the file has a QuickTime signature, indicating it may be in QuickTime format; otherwise, `false`.
 */
bool GrFile::hasQuickTimeSignature() {
	
	bool result = false;
	
	try {
		i64_t rememberedPos = pos();
	
		u64_t atomSize = 0;
		fourcc_t atomType;
		bool mdatFound = false;
		bool moovFound = false;
	
		setPos(0);
		i64_t filePos = 0;
		while (readQTMovieAtomType(&atomSize, &atomType)) {

			i32_t brandIndex = 0;

			if (atomType == 'ftyp') {
			
				i32_t brandsCount = Gr::clampInt32((i32_t)((atomSize - 16) / sizeof(fourcc_t)), 0, 16) + 1;	// Max 16 + 1 brands
			
				for (i32_t i = 0; i < brandsCount; i++) {
				
					if (brandIndex == 1)
						skip(4);	// Skip Minor-Version
				
					fourcc_t brand = readFourCC();
					if (brand == 'qt  ') {
						result = true;
					}
				
					brandIndex++;
				}

				break;
			}
			else {
				switch (atomType) {
					case 'mdat': mdatFound = true; break;
					case 'moov': moovFound = true; break;
					default:
						break;
				}

				if (mdatFound && moovFound) {
					result = true;
					break;
				}

				filePos += atomSize;
				setPos(filePos);
			}
		}
	
		setPos(rememberedPos);
	}
	catch (...) {
	}
	
	
	return result;
}



/**
 *  @brief Check if the file has an MPEG-4 signature.
 *
 *  This function checks whether the file has an MPEG-4 signature, indicating that the file may be
 *  in MPEG-4 format.
 *
 *  @return `true` if the file has an MPEG-4 signature, indicating it may be in MPEG-4 format; otherwise, `false`.
 */
bool GrFile::hasMPEG4Signature() {

    // TODO: Brands: XAVC, XAVC, mp42, iso2
	
	bool result = false;
	
	try {
		i64_t rememberedPos = pos();
	
		u32_t atomSize = 0;
		fourcc_t atomType;
	
		setPos(0);
		atomSize = readUInt32();
		atomType = readFourCC();
	
		i32_t brandIndex = 0;

		if (atomType == 'ftyp') {

			i32_t brandsCount = Gr::clampInt32((i32_t)((atomSize - 16) / sizeof(fourcc_t)), 0, 16) + 1;	// Max 16 + 1 brands

			for (i32_t i = 0; i < brandsCount; i++) {

				if (brandIndex == 1)
					skip(4);	// Skip Minor-Version
				
				fourcc_t brand = readFourCC();
				if (brand == 'mp41' || brand == 'mp42') {
					result = true;
				}

				brandIndex++;
			}
		}
	
		setPos(rememberedPos);
	}
	catch (...) {
	}
		
		
	return result;
}



/**
 *  @brief Check if the file has a Material Exchange Format (MXF) signature.
 *
 *  This function checks whether the file has a Material Exchange Format (MXF) signature, indicating
 *  that the file may be in MXF format.
 *
 *  @return `true` if the file has an MXF signature, indicating it may be in MXF format; otherwise, `false`.
 */
bool GrFile::hasMXFSignature() {

	static u8_t reference[4] = { 0x06, 0x0E, 0x2B, 0x34 };

	bool result = false;
	
	try {
		i64_t rememberedPos = pos();

		u8_t buffer[4];
		setPos(0);
		read(4, buffer);
		
		i32_t v = 0;
		for (i32_t i = 0; i < 4; i++) {
			if (buffer[i] == reference[i])
				v++;
		}

	
		if (v == 4) {
			u8_t categoryDesignator;		// Must be 02
			u8_t registryDesignator;		// Must be 05
			u8_t structureDesignator;	// Must be 01
			u8_t versionNumber;			// Must be 01
			u8_t itemDesignator;			// Must be 0D
			u16_t majorVersion;			// Must be, hex: 01 00

			categoryDesignator = readUInt8();
			registryDesignator = readUInt8();
			structureDesignator = readUInt8();
			versionNumber = readUInt8();
			itemDesignator = readUInt8();

			skip(11);
			majorVersion = readUInt16();
		}
	
		setPos(rememberedPos);
		result = v == 4;
	}
	catch (...) {
	}
	
	
	return result;
}



/**
 *  @brief Check if the file has an MP3 audio file signature.
 *
 *  This function checks whether the file has an MP3 audio file signature, indicating that the file
 *  may be in MP3 audio format.
 *
 *  @return `true` if the file has an MP3 audio file signature, indicating it may be in MP3 audio format; otherwise, `false`.
 */
bool GrFile::hasMP3Signature() {
	
	bool result = false;
	
	try {
		i64_t rememberedPos = pos();
	
		setPos(0);
		u8_t buffer[3];
		read(3, buffer);
		if (buffer[0] == 49 && buffer[1] == 44 && buffer[2] == 33)	// MP3 file with an ID3v2 container
			result = true;

		setPos(rememberedPos);
	}
	catch (...) {
	}
	
	
	return result;
}



/**
 *  @brief Check if the file has a Musical Instrument Digital Interface (MIDI) file signature.
 *
 *  This function checks whether the file has a Musical Instrument Digital Interface (MIDI) file
 *  signature, indicating that the file may be in MIDI format.
 *
 *  @return `true` if the file has a MIDI file signature, indicating it may be in MIDI format; otherwise, `false`.
 */
bool GrFile::hasMIDISignature() {
	
	bool result = false;
	
	try {
		i64_t rememberedPos = pos();
	
		setPos(0);
		fourcc_t chunkType = readFourCC();
		if (chunkType == 'MThd')
			result = true;
	
		setPos(rememberedPos);
	}
	catch (...) {
	}
	
	
	return result;
}



/**
 *  @brief Read the contents of the file and pass it to a receiver.
 *
 *  This function reads the contents of the file and passes it to the provided receiver object.
 *  The receiver must be capable of handling the file's data appropriately. If an error occurs
 *  during the reading process, a `gr_err_t` error code is returned.
 *
 *  @param receiver A pointer to the GrOb object that will receive the file's contents.
 *  @return A `gr_err_t` error code indicating the result of the file reading operation.
 */
gr_err_t GrFile::readFile(GrOb *receiver) noexcept {
    
    GrFileReader reader(this, receiver);

    
    gr_err_t errCode = Gr::SUCCESS;

    try {
        Gr::exc(!receiver, Gr::ERR_FILE_READ_NEEDS_RECEIVER);

        while (reader.read());
    }
    catch (gr_err_t excValue) {
        errCode = excValue;

        // Todo: Handle messages!
    }

    return errCode;
}


GrFile *GrFile::createVerboseFile(const GrString &filePath) {

    mVerboseFile = new GrFile(filePath);

    if (mVerboseFile != nullptr) {
        mVerboseFile->start(Write | Overwrite);
        mVerboseFlag = true;
    }
    else {
        mVerboseFlag = false;
    }

    return mVerboseFile;
}



void GrFile::verboseOff() {

    if (mVerboseFlag && mVerboseFile != nullptr) {
        mVerboseFile->mFileStream.flush();
    }

    mVerboseFlag = false;
}



void GrFile::verboseOn() {
    
    if (mVerboseFile != nullptr) {
        mVerboseFlag = true;
        mVerboseFile->writeStr("verbose on\n");
    }
    else {
        mVerboseFlag = false;
    }
}



void GrFile::verboseText(const char *text) {

    if (mVerboseFlag) {
        mVerboseFile->writeTextInt64(pos());
        mVerboseFile->writeColon();
        if (text == nullptr) {
            mVerboseFile->writeStr("(NULL)");
            mVerboseFile->writeNewLine();
        }
        else {
            mVerboseFile->writeStr(text);
            mVerboseFile->writeNewLine();
        }
    }
}



/**
 *  @brief Check if a file exists at the specified file path.
 *
 *  This function checks whether a file exists at the specified file path. It returns `true` if the
 *  file is found, indicating its existence, and `false` if the file does not exist.
 *
 *  @param filePath The GrString representing the file path to check.
 *  @return `true` if the file exists at the specified path; otherwise, `false`.
 */
bool GrFile::fileExists(const GrString &filePath) {
    
    return fileExists(filePath.utf8());
}



/**
 *  @brief Check if a file exists at the specified file path.
 *
 *  This function checks whether a file exists at the specified file path. It returns `true` if the
 *  file is found, indicating its existence, and `false` if the file does not exist.
 *
 *  @param filePath A pointer to the null-terminated C-string representing the file path to check.
 *  @return `true` if the file exists at the specified path; otherwise, `false`.
 */
bool GrFile::fileExists(const char *filePath) {
    
    return filePath ? access(filePath, F_OK) != -1 : false;
}



/**
 *  @brief Get the signature of a file at the specified file path.
 *
 *  This function retrieves the signature of a file at the specified file path. The signature can
 *  be used to identify the file's format or type. The returned signature is of type GrFile::Signature.
 *
 *  @param filePath The GrString representing the file path for which the signature is retrieved.
 *  @return The signature of the file as a GrFile::Signature enumeration.
 */
GrFile::Signature GrFile::fileSignature(const GrString &filePath) {

	Signature signature = Signature::Unknown;
	GrFile *file = nullptr;

	try {
		file = new GrFile(filePath);
        Gr::exc(file == nullptr, Gr::ERR_CLASS_INSTANTIATION_FAILED);

        file->startRead();
        
        GrString extension = filePath.fileExtension();

		if (file->hasTiffSignature()) {
			if (extension.compareCaseInsensitive("DNG") == 0)
				signature = Signature::DNG;
			else
				signature = Signature::TIFF;
		}
		else if (file->hasAIFFSignature()) {
			signature = Signature::AIFF;
		}
		else if (file->hasAIFCSignature()) {
			signature = Signature::AIFC;
		}
		else if (file->hasWAVESignature()) {
			signature = Signature::WAVE;
		}
		else if (file->hasMP3Signature()) {
			signature = Signature::MP3;
		}
		else if (file->hasMIDISignature()) {
			signature = Signature::MIDI;
		}
		else if (file->hasMXFSignature()) {
			signature = Signature::MXF;
		}
		else if (file->hasQuickTimeSignature()) {
			signature = Signature::QuickTimeMovie;
		}
		else if (file->hasMPEG4Signature()) {
			signature = Signature::MPEG4;
		}
	}
	catch (gr_err_t excValue) {
	}
	catch (...) {
	}


	if (file) {
		file->close();
		delete file;
	}
	
	return signature;
}



/**
 *  @brief Execute a specified action on files within a directory and its subdirectories.
 *
 *  This function performs the specified action on files within a directory and its subdirectories.
 *  Additional information can be provided through the infoPtr parameter. The maxDepth parameter
 *  limits the depth of subdirectories to process, and currDepth indicates the current depth during
 *  traversal.
 *
 *  @param dirPath The GrString representing the directory path where the action is performed.
 *  @param action A pointer to the action function of type GrFileAction.
 *  @param infoPtr A pointer to additional information or data for the action.
 *  @param maxDepth The maximum depth of subdirectories to process.
 *  @param currDepth The current depth during traversal (typically used for recursion).
 */
i32_t GrFile::execFileAction(const GrString &dirPath, GrFileAction action, void *infoPtr, i32_t maxDepth, i32_t currDepth) {

    i32_t errCount = 0;

    if (currDepth < 0 || currDepth >= maxDepth || action == nullptr)
		return 0;

    GrStringList dirList;
    auto dirCount = GrFile::dirList(dirPath, dirList);

	for (i32_t i = 0; i < dirCount; i++) {
        GrString path = dirPath;
        GrString *dirName = dirList.stringAtIndex(i);
        if (dirName) {
            path.append("/");
            path.append(dirName);
            if (action(path, GrFileActionType::Directory, infoPtr)) {
                errCount += execFileAction(path, action, infoPtr, maxDepth, currDepth + 1);
            }
        }
        else {
            errCount++;
            // TODO: Add error message!
        }
	}

    GrStringList fileList;
    i32_t fileCount = GrFile::fileList(dirPath, fileList);

	for (i32_t i = 0; i < fileCount; i++) {
        GrString path = dirPath;
        GrString *fileName = fileList.stringAtIndex(i);
        if (fileName) {
            path.append("/");
            path.append(fileName);
            action(path, GrFileActionType::File, infoPtr);
        }
        else {
            errCount++;
            // TODO: Add error message!
        }
	}
    
    return errCount++;
}



/**
 *  @brief Checks if a given path points to a directory.
 *
 *  @param path The file path to be checked for being a directory.
 *
 *  @return true if the path is a directory, false if it is not a directory.
 */
bool GrFile::isDir(const GrString &path) noexcept {
    
    struct stat fileStat;

    if (stat(path.utf8(), &fileStat) == 0) {
        return S_ISDIR(fileStat.st_mode);
    }

    return false;
}



/**
 *  @brief Checks if a directory with the given name exists within the specified path.
 *
 *  @param path The base path to search for the directory.
 *  @param dirName The name of the directory to check for within the base path.
 *
 *  @return true if the directory with the given name is found within the specified path; false otherwise.
 */

bool GrFile::containsDir(const GrString &path, const GrString &dirName) noexcept {

    DIR *dir = opendir(path.utf8());
    if (dir) {
        struct dirent *entry = readdir(dir);
        while (entry) {
            if (entry->d_type == DT_DIR) {
                if (strcmp(entry->d_name, dirName.utf8()) == 0) {
                    closedir(dir);
                    return true;
                }
            }
            
            entry = readdir(dir);
        }
    }
    
    closedir(dir);
    return false;
}



/**
 *  @brief Get the Uniform Type Identifier (UTI) of a file at the specified file path.
 *
 *  This function retrieves and returns the Uniform Type Identifier (UTI) of the file located at the
 *  provided file path. A UTI is a string that uniquely identifies a file's type or format.
 *
 *  @param filePath File path for which to retrieve the UTI.
 *
 *  @return The UTI of the file as a GrString or an empty GrString if the UTI is not available or an error occurs.
 */
gr_err_t GrFile::fileUTI(const GrString &filePath, GrString &outUTI) noexcept {
    
    // TODO: Should be replaced by newer implementation, but code based on `UTType`wouldn´t link

    gr_err_t result;

    NSString *file = [NSString stringWithUTF8String:filePath.utf8()];
    NSString *fileExtension = [file pathExtension];
    
    CFURLRef fileURL = CFURLCreateWithFileSystemPath(kCFAllocatorDefault, (__bridge CFStringRef)file, kCFURLPOSIXPathStyle, false);
    if (fileURL) {
        CFStringRef fileUTI = UTTypeCreatePreferredIdentifierForTag(kUTTagClassFilenameExtension, (__bridge CFStringRef)fileExtension, kUTTypeData);
        if (fileUTI) {
            NSString *utiString = (__bridge NSString*)fileUTI;
            outUTI.set(utiString);
            CFRelease(fileUTI);
        }
        else {
            result = Gr::ERR_SPECIFIC;
        }
        CFRelease(fileURL);
    }
    else {
        result = Gr::ERR_FILE_NOT_FOUND;
    }

    return result;
}



/**
 *  @brief
 */
gr_err_t GrFile::removeFile(const GrString &filePath) noexcept {

    if (std::remove(filePath.utf8()) != 0) {
        return Gr::ERR_FILE_CANT_REMOVE;
    }
    else {
        return Gr::SUCCESS;
    }
}



/**
 *  @brief Get a list of all directories at a given path.
 *
 *  @param path The GrString representing the file path for which to retrieve the UTI.
 *
 *  @return The UTI of the file as a GrString or an empty GrString if the UTI is not available or an error occurs.
 */
i32_t GrFile::dirList(const GrString &path, GrStringList &outList) noexcept {

    i32_t dirCount = 0;

    DIR *dir = opendir(path.utf8());
    if (dir) {
        struct dirent *entry = readdir(dir);
        while (entry) {
            if (entry->d_type == DT_DIR && strncmp(entry->d_name, ".", 1) != 0) {
                gr_err_t result = outList.add(entry->d_name);
                if (result != Gr::SUCCESS) {
                    closedir(dir);
                    return -3;
                }
                dirCount++;
            }
            entry = readdir(dir);
        }
        closedir(dir);
    }
    
    return dirCount;
}


// TODO: Continue documentation from here...

i32_t GrFile::fileList(const GrString &path, GrStringList &outList) noexcept {
    
    i32_t fileCount = 0;

    DIR *dir = opendir(path.utf8());
    if (dir) {
        struct dirent *entry = readdir(dir);
        while (entry) {
            if (entry->d_type == DT_REG && strncmp(entry->d_name, ".", 1) != 0) {
                gr_err_t result = outList.add(entry->d_name);
                if (result != Gr::SUCCESS) {
                    closedir(dir);
                    return -3;
                }
                fileCount++;
            }
            entry = readdir(dir);
        }

        closedir(dir);
    }
    
    return fileCount;
}



i32_t GrFile::countDir(const GrString &path) noexcept {

    i32_t count = 0;
    DIR *dir = opendir(path.utf8());
    if (dir) {
        struct dirent *entry = readdir(dir);
        while (entry) {
            if (entry->d_type == DT_DIR && strncmp(entry->d_name, ".", 1) != 0)
                count++;
            entry = readdir(dir);
        }
        closedir(dir);
    }
    
    return count;
}



i32_t GrFile::countFiles(const GrString &path) noexcept {
    
    i32_t count = 0;
    DIR *dir = opendir(path.utf8());
    if (dir) {
        struct dirent *entry = readdir(dir);
        while (entry) {
            if (entry->d_type == DT_REG && strncmp(entry->d_name, ".", 1) != 0)
                count++;
            entry = readdir(dir);
        }
        closedir(dir);
    }
    
    return count;
}



GrString GrFile::buildFilePath(const GrString &path, const GrString &fileName) noexcept {
    
    GrString filePath = path;
    filePath.append("/");
    filePath.append(fileName);
    return filePath;
}



bool GrFile::findFilePath(const GrString &filePath, const GrString &altRootDir, GrString &outFilePath) noexcept {
    
    try {

        if (fileExists(filePath)) {
            outFilePath = filePath;
            return true;
        }

        GrString altFilePath = buildFilePath(altRootDir, filePath.fileBaseName());
        if (fileExists(altFilePath)) {
            outFilePath = altFilePath;
            return true;
        }
    }
    catch (gr_err_t excValue) {
        
    }
    
    return false;
}




GrFileReader::GrFileReader(GrFile *file, GrOb *receiver) {

    mFile = file;
    mPos = 0;
    mLineIndex = 0;
    mPartStack.setCapacity(64);
    mReceiverStack = new GrArray<GrOb *>(32, nullptr);
    
    pushReceiver(receiver);
}



GrFileReader::~GrFileReader() {

    delete mReceiverStack;
}



GrString GrFileReader::fileDirPath() noexcept {

    if (mFile) {
        return mFile->filePath().fileDirPath();
    }
    else {
        return GrString::emptyString();
    }
}



bool GrFileReader::read() {
    
    Gr::exc(!mFile, Gr::ERR_FILE_READER_WITHOUT_FILE);


    char buffer[2560];  // TODO: Buffer size configuration?
    char *d = buffer;
    char c;
    
    i64_t filePos = 0;
    bool prepareLoopFlag = true;
    bool paramModeFlag = false;
    bool stringFlag = false;
    bool stringEscapeFlag = false;
    i32_t charIndex = 0;   // Index of char in buffer


    do {

        if (prepareLoopFlag) {
            mFile->skipWhiteSpace();
            d = buffer;
            filePos = mFile->pos();
            prepareLoopFlag = false;
            stringFlag = false;
            stringEscapeFlag = false;
            charIndex = 0;
        }

        *d = c = mFile->readChar();

        if (charIndex == 0) {
            if (c == '}') {
                d[1] = 0; // EOS
                popReceiver();
                popPart();
                if (mReceiverStack->length() == 0)
                    return false;
                prepareLoopFlag = true;
                continue;
            }
            else if (c == '[') {
                d[1] = 0; // EOS

                auto currentPart = lastPartFromStack();
                Gr::exc(!currentPart, Gr::ERR_FATAL);    // TODO: Specify Error
                if (currentPart->type() != GrFileReaderPart::OBJECT && currentPart->type() != GrFileReaderPart::PARAM)
                    Gr::exc(Gr::ERR_FATAL);    // TODO: Specify Error
                auto part = pushPart(currentPart);
                part->mType = GrFileReaderPart::ARRAY;
                part->mFilePos = filePos;
                part->mParam = currentPart->param();
                part->mArrayFlag = true;
                part->mValue.clear();
                part->increaseValueCount();
                action();
                prepareLoopFlag = true;
                continue;
            }
            else if (c == ']') {
                if ((d - buffer) == 0) {
                    // The ']' is separated by white space
                    d[1] = 0; // EOS
                    popPart();
                    prepareLoopFlag = true;
                    continue;
                }
            }
        }
        
        
        if (stringFlag) {
            if (stringEscapeFlag) {
                d++;
                stringEscapeFlag = false;
            }
            else if (c == '\\') {
                stringEscapeFlag = true;
            }
            else if (c == '"') {
                *d = 0; // EOS
                auto currentPart = lastPartFromStack();
                auto part = currentPart;
                if (currentPart->type() != GrFileReaderPart::PARAM)  // Previous buffer was not(!) a parameter name
                    part = pushPart(currentPart);                    // Then a new part is needed to store information
                part->mType = GrFileReaderPart::VALUE;
                part->mStringFlag = true;
                part->mFilePos = filePos;
                part->mValue = buffer;
                part->increaseValueCount();
                action();
                popPart();
                prepareLoopFlag = true;
                paramModeFlag = false;
            }
            else {
                d++;
            }
        }
        else if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {

            if (c == '\n')
                mLineIndex++;

            *d = 0; // EOS

            // Check, if there is a following '{'

            bool objectFlag = false;
            mFile->savePos();
            i64_t n = mFile->bytesLeft();
            if (n > READ_AHEAD_BUFFER_SIZE)
                n = READ_AHEAD_BUFFER_SIZE;
            for (i64_t i = 0; i < n; i++) {
                char c = mFile->readChar();
                if (c == '{') {
                    objectFlag = true;
                    break;
                }
                if (c != ' ' && c != '\t' && c != '\n' && c != '\r') {
                    mFile->backward(1);
                    break;
                }
            }

            if (objectFlag) {
                // There is a new object
                auto part = pushPart(lastPartFromStack());
                part->mType = GrFileReaderPart::OBJECT;
                part->mFilePos = filePos;
                part->mValue = buffer;
                action();
                prepareLoopFlag = true;
            }
            else {
                // This is a value
                auto currentPart = lastPartFromStack();
                auto part = currentPart;
                bool insideArray = currentPart->type() == GrFileReaderPart::ARRAY; // Value is part of an array
                bool mustCloseArray = false;
                if (insideArray) {
                    if (d[-1] == ']') {
                        d[-1] = 0;  // EOS
                        mustCloseArray = true;
                    }
                }
                if (currentPart->type() != GrFileReaderPart::PARAM)    // Previous buffer was not(!) a parameter name
                    part = pushPart(currentPart);                      // Then a new part is needed to store information
                part->mType = GrFileReaderPart::VALUE;
                part->mFilePos = filePos;
                part->mValue = buffer;
                part->increaseValueCount();
                action();
                popPart();
                if (mustCloseArray) {
                    popPart();
                    if (paramModeFlag) {
                        popPart();
                        paramModeFlag = false;
                    }
                }
                prepareLoopFlag = true;
            }
        }
        else if (c == ':') {
            *d = 0; // EOS
            auto part = pushPart(lastPartFromStack());
            part->mType = GrFileReaderPart::PARAM;
            part->mFilePos = filePos;
            part->mParam = buffer;
            part->increaseParamCount();
            action();
            paramModeFlag = true;
            prepareLoopFlag = true;
        }
        else {
            if (charIndex == 0 && *d == '"') {
                stringFlag = true;
                d--;
            }

            d++;
        }
        
        charIndex++;

    } while (c != '\n');
    
    return true;
}


void GrFileReader::action() {

    // printStack();

    if (auto receiver = this->receiver()) {
        
        // printf("GrFileReader::action receiver: %s\n", receiver->className());
        
        if (auto part = lastPartFromStack()) {

            switch (part->type()) {
                case GrFileReaderPart::OBJECT:
                    receiver->fileReaderNewObject(this);
                    return;
            }
        }
        
        receiver->fileReaderAction(this);
    }
}



gr_err_t GrFile::writeCFPlistXML(const CFPropertyListRef plist) noexcept {

    gr_err_t result = Gr::SUCCESS;


    // Create an output stream for writing the XML data.

    CFURLRef xmlURL = CFURLCreateWithFileSystemPath(
        NULL, // Allocator (use the default allocator)
        CFSTR("/Users/roaldchristesen/Desktop/path_to_output.xml"), // Output file path
        kCFURLPOSIXPathStyle, // URL style (POSIX path)
        false // Whether to resolve symlinks
    );

    // Check if the URL was created successfully.

    if (xmlURL) {
        CFWriteStreamRef stream = CFWriteStreamCreateWithFile(NULL, xmlURL);

        // Check if the stream was created successfully
        if (stream) {
            if (CFWriteStreamOpen(stream)) {
                CFPropertyListWrite(plist, stream, kCFPropertyListXMLFormat_v1_0, 0, NULL);
                CFWriteStreamClose(stream);
            }
            else {
                result = Gr::ERR_FILE_CANT_OPEN;
            }

            CFRelease(stream);
        }
        else {
            result = Gr::ERR_FILE_CANT_CREATE;
        }

        CFRelease(xmlURL);
    }
    else {
        result = Gr::ERR_SPECIFIC;
    }
    
    return result;
}
