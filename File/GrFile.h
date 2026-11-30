//
//  GrFile.h
//  GrLib
//
//  Created by Roald Christesen on 08.02.16.
//

/**
 *  @brief File Utility Class.
 *
 *  GrFile is a utility class that represents a file capable of read and write operations.
 *  It supports reading and writing basic data types such as integers and floating-point numbers, taking care of their endianness. Additionally, it provides convenient utility methods for various file-related operations.
 *
 *  Supported operations include opening and closing files, seeking to specific positions, and managing file pointers. The class abstracts the complexities of working with file I/O, allowing developers to focus on their application logic.
 *
 *  Working with files should always be done within a try-catch block, as most functions throw exceptions of type gr_err_t when something goes wrong.
 *
 *  @note The term "endianness" refers to the byte order of multi-byte data types, ensuring compatibility between different architectures.
 */

#ifndef __GrFile_h__
#define __GrFile_h__

#include "Gr.h"
#include "GrRefOb.h"
#include "GrString.h"
#include "GrFix.h"
#include "GrVec2.h"
#include "grVec3.h"
#include "GrMat3.h"
#include "GrArray.h"
#include "GrString.h"
#include "GrRangeRect.h"
#include "GrMessage.h"

#include <fstream>



class GrRGB;
class GrFixVec2;
class GrFixVec3;
class GrFlags;
class GrFile;
class GrFileReader;
class GrStringList;



class GrFileReaderPart : public GrRefOb {
    
    friend class GrFile;
    friend class GrFileReader;

public:
    enum { UNKNOWN, OBJECT, OBJECT_END, ARRAY, ARRAY_END, PARAM, VALUE };

protected:
    i32_t mType = UNKNOWN;
    i64_t mFilePos = -1;
    i32_t mParamCount = 0;
    i32_t mValueCount = 0;
    GrString mParam;
    GrString mValue;
    bool mStringFlag = false;
    bool mArrayFlag = false;
    GrFileReaderPart *mParent = nullptr;
    
public:
    GrFileReaderPart() {
        mType = UNKNOWN;
        mFilePos = -1;
        mParamCount = 0;
        mValueCount = 0;
        mStringFlag = false;
        mArrayFlag = false;
        mParent = nullptr;
    }

    ~GrFileReaderPart() {}
    
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrFileReaderPart();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }
    
    i32_t type() { return mType; }
    i64_t filePos() { return mFilePos; }
    GrString param() { return mParam; }
    GrString value() { return mValue; }
    
    GrFileReaderPart *parent() const noexcept { return mParent; }

    void increaseValueCount() {
        auto p = mParent;
        while (p != nullptr) {
            if (p->mType == OBJECT || p->mType == ARRAY) { p->mValueCount++; return; }
            else { p = p->mParent; }
        }
    }

    void increaseParamCount() {
        auto p = mParent;
        while (p != nullptr) {
            if (p->mType == OBJECT) { p->mParamCount++; return; }
            else { p = p->mParent; }
        }
    }

    i32_t valueCountOfObject() {
        auto p = mParent;
        while (p != nullptr) {
            if (p->mType == OBJECT) {
                return p->mValueCount;
            }
            p = p->mParent;
        }
        return -1;
    }

    i32_t valueCountOfArray() {
        auto p = mParent;
        while (p != nullptr) {
            if (p->mType == ARRAY) {
                return p->mValueCount;
            }
            p = p->mParent;
        }
        return -1;
    }

    i32_t paramCount() {
        auto p = mParent;
        while (p != nullptr) {
            if (p->mType == OBJECT) {
                return p->mParamCount;
            }
            p = p->mParent;
        }
        return -1;
    }

    const char *typeName() {
        static const char *names[] = { "Unknown", "Object", "Object end", "Array", "Array end", "Parameter", "Value" };
        return mType >= UNKNOWN && mType <= VALUE ? names[mType] : names[0];
    }
    
    const char *arrayRelationalName() {
        if (mType == OBJECT) {
            return mValue.utf8();
        }
        else if (mType == PARAM) {
            return mParam.utf8();
        }
        else if (mType == ARRAY) {
            return mParam.utf8();
        }
        return "";
    }
};



class GrFileReader {

    friend class GrFile;
    
    enum {
        READ_AHEAD_BUFFER_SIZE = 100
    };

protected:
    GrFile *mFile = nullptr;
    GrString mLine;
    i64_t mPos;
    i32_t mLineIndex = 0;
    GrString mFileTypeName;
    GrRefObList mPartStack;
    char mReadAheadBuffer[READ_AHEAD_BUFFER_SIZE];
    i32_t mReadAheadCount = 0;
    GrArray<GrOb *> *mReceiverStack = nullptr;

public:
    GrFileReader(GrFile *file, GrOb *receiver);
    ~GrFileReader();

    
    GrString fileDirPath() noexcept;

    GrFileReaderPart *pushPart(GrFileReaderPart *parent) {
        auto part = new GrFileReaderPart();
        if (part != nullptr) {
            part->mParent = parent;
            if (mPartStack.addRef(part) != Gr::SUCCESS) {
                delete part;
                Gr::exc(Gr::ERR_MEM_CANT_ALLOCATE);
            }
        }
        else {
            Gr::exc(Gr::ERR_MEM_CANT_ALLOCATE);
        }
        return part;
    }
    void popPart() { mPartStack.removeLastRef(); }
    i32_t partStackSize() { return (i32_t)mPartStack.length(); }
    GrFileReaderPart *partFromStack(i32_t offs) {
        return (GrFileReaderPart *)mPartStack.refAtIndex(mPartStack.lastIndex() - offs);
    }
    GrFileReaderPart *lastPartFromStack() {
        return (GrFileReaderPart *)mPartStack.lastRef();
    }
    GrFileReaderPart *prevPart() { return partFromStack(1); }
    bool prevPartIsArray() {
        if (auto prevPart = this->prevPart()) {
            if (prevPart->mType == GrFileReaderPart::ARRAY)
                return true;
        }
        return false;
    }

    GrOb *pushReceiver(GrOb *ob) { mReceiverStack->push(ob); return ob; }
    GrOb *popReceiver() { return mReceiverStack->pop(); }
    GrOb *rootReceiver() { return *mReceiverStack->firstElementPtr(); }
    GrOb *receiver() { return *mReceiverStack->lastElementPtr(); }
    GrOb *setLastReceiver(GrOb *ob) {
        if (auto d = mReceiverStack->lastElementPtr()) {
            *d = ob;
            return ob;
        }
        return nullptr;
    }


    bool read();
    
    void printStack() {
        printf("GrFileDataReader stack length: %lld\n", mPartStack.length());    // TODO:!!!!
        
        GrRefListIterator iterator(mPartStack);
        while (auto part = (GrFileReaderPart *)iterator.next()) {
            printf("    %lld: %s: param: %s, value: %s, paramCount: %d, valueCount: %d\n", iterator.index(), part->typeName(), part->mParam.utf8(), part->mValue.utf8(), part->mParamCount, part->mValueCount);   // TODO:!!!!
        }
    }
    
    void action();
};



class GrFile : GrRefOb {
    
    friend class GrFileReader;

public:
    enum {
        WRITE_BUFFER_SIZE = 10000,  // TODO: Check this. Should it be implemented dynamic?
        FILE_ACTION_MAX_RECURSION_DEPTH = INT32_MAX
    };
    

    enum {
        Read = 0x1,
        Write = 0x1 << 1,
        Append = 0x1 << 2,
        Binary = 0x1 << 3,
        Overwrite = 0x1 << 4
    };
    
    enum class Signature {
        
        Unknown = -1,
        TIFF,
        DNG,
        AIFF,
        AIFC,
        WAVE,
        QuickTimeMovie,
        MPEG4,
        MXF,
        MP3,
        MIDI
    };
    
    enum class WriteCommand {
        Undefined = 0,
        Key,
        Value,
        Line,
        ClassBegin,
        ClassEnd
    };
    
protected:
    GrString mFilePath;

    std::fstream mFileStream;

    i64_t mFileSize = 0;

    bool mBigEndian = true;
    bool mReadFlag = false;
    bool mWriteFlag = false;
    bool mAppendFlag = false;
    bool mBinaryFlag = false;
    bool mFileExists = false;
    bool mCanOverwrite = false;

    WriteCommand mLastWriteCommand = WriteCommand::Undefined;
    
    gr_err_t mErrCode = Gr::SUCCESS;
    
    i32_t mIndent = 0;
    bool mOpenLineMode = false;	// TODO: Check neccessarity!
    i32_t mOpenLineCounter = 0;
    i32_t mOpenLineSkip = 0;
    
    i32_t _mUTF8SymbolLength = 0;
    char _mUTF8Buffer[5] = { 0 };
    
    char _mWriteBuffer[WRITE_BUFFER_SIZE];		// Used for writing formatted strings
    
    GrArray<i64_t> *_mPosStack = nullptr;   // Todo: Replace with std::vector
    i32_t mPosStackIndex = -1;

    GrMessageList mMessageList;
    
    bool mVerboseFlag = false;
    GrFile *mVerboseFile = nullptr;


public:
    GrFile(const GrString &filePath);
    ~GrFile() noexcept;
    
    virtual const char *className() const noexcept override { return "GrFile"; }
    

    virtual void start(i32_t flags);

    void startRead() { return start(Read | Binary); }
    void startReadAscii() { return start(Read); }
    void startWrite() { return start(Write | Binary); }
    void startWriteOverwrite() { return start(Write | Binary | Overwrite); }
    void startWriteAscii() { return start(Write); }
    void startWriteAsciiOverwrite() { return start(Write | Overwrite); }
    void startWriteAppend() { return start(Write | Binary | Append); }
    void startWriteAsciiAppend() { return start(Write | Append); }
    void startReadWrite() { return start(Read | Write | Binary); }
    void startReadWriteOverwrite() { return start(Read | Write | Binary | Overwrite); }

    i64_t _updateFileSize() noexcept;
        
    bool isBigEndian() const noexcept { return mBigEndian; }
    bool isLittleEndian() const noexcept { return !mBigEndian; }
    
    void setLittleEndian() noexcept { mBigEndian = false; }
    void setBigEndian(bool bigEndian = true) noexcept { mBigEndian = bigEndian; }
    
    bool canRead() const noexcept {
        return mReadFlag && mFileStream && mFileSize > 0;
    }

    bool canWrite() const noexcept {
        if (mWriteFlag && mFileStream) {
            return !mFileExists || mCanOverwrite;
        }
        else {
            return false;
        }
    }
    
    static void checkBeforeReading(GrFile *file) {
        Gr::exc(file == nullptr, Gr::ERR_NULL_DATA);
        file->checkBeforeReading();
    }

    static void checkBeforeWriting(GrFile *file) {
        Gr::exc(file == nullptr, Gr::ERR_NULL_DATA);
        file->checkBeforeWriting();
    }

    void checkBeforeReading() const;
    void checkBeforeWriting() const;
    
    GrString filePath() { return mFilePath; }
    GrString dirPath() { return mFilePath.fileDirPath(); }
    i64_t size() const { return mFileSize; }
    bool isPosAtEnd() { return pos() >= mFileSize; }
    i64_t bytesLeft() { return mFileSize - pos() - 1; }
    
    virtual gr_err_t close();
    
    void savePos() {
        if (!_mPosStack) {
            _mPosStack = new GrArray<i64_t>(32, nullptr);
        }
        if (_mPosStack) {
            _mPosStack->push(pos());
        }
    }
    
    void restorePos() {
        if (_mPosStack) {
            setPos(_mPosStack->pop());
        }
    }
    
    
    i64_t pos();
    
    void rewind() {
        mFileStream.clear();
        setPos(0);
    }
    
    void setPos(i64_t pos);
    void skip(i64_t size);
    void backward(i64_t size) { setPos(pos() - size); }
    size_t skipWhiteSpace();
    void setOpenLineSkip(i32_t openLineSkip) noexcept { mOpenLineSkip = openLineSkip; }
    
    void beginOpenLineMode() {
        mOpenLineMode = true;
        mOpenLineCounter = 0;
        mOpenLineSkip = 0;
        writeIndent();
    }

    void _openLineSpace() {
        if (mOpenLineSkip > 0) {
            mOpenLineSkip--;
        }
        else if (mOpenLineMode && mOpenLineCounter > 0) {
            writeSpace();
        }
        mOpenLineCounter++;
    }


	bool mustSwap() const noexcept;
    bool lastUTF8SymbolIsWhiteSpace() noexcept;
    bool compareLastUTF8Symbol(const char *symbol) noexcept;

    i32_t indent() const noexcept { return mIndent; }
    void setIndent(i32_t value) noexcept {
        mIndent += value;
        if (mIndent < 0)
            mIndent = 0;
    }
    void moveIndentRight() noexcept { setIndent(1); }
    void moveIndentLeft() noexcept { setIndent(-1); }

	
	void read(size_t size, u8_t *outData);
    void readLine(size_t size, GrString &outLine);
    void readLine(GrString &outLine) { readLine(1000000, outLine); }  // Todo: Is 1000000 a good default value?
    void readTrimmedLine(GrString &outLine) {
        readLine(1000000, outLine);
        outLine.trim();
    }

	void _readSwapped(size_t size, u8_t *outData);
	void _readDataType(size_t typeSize, u8_t *outData);
    char readChar();
	void readStr(i32_t maxLength, char *outStr);
    i32_t readUTF8Symbol(char *outData = nullptr);
    fourcc_t readFourCC();
    gr_err_t readToString(GrString &outString);
    void readToString(size_t size, GrString &outString);

	i8_t readInt8();
	u8_t readUInt8();
	i16_t readInt16();
	u16_t readUInt16();
	i32_t readInt32();
	u32_t readUInt32();
	i64_t readInt64();
	u64_t readUInt64();
	r32_t readReal32();
	r64_t readReal64();

	r64_t readFixPoint8_8();			// Used in QuickTime files
	r64_t readFixPoint16_16();
	r64_t readFixPointU16_16();
	r64_t readFixPoint2_30() ;
    
    void readVec2d(GrVec2d *outVec);
    void readVec2d(GrVec2d &outVec) { readVec2d(&outVec); }

    void readUInt8Array(size_t length, u8_t *outArray);
	void readUInt16Array(size_t length, u16_t *outArray);

	void readQTMovieMat3(GrMat3f &outMatrix);
	bool readQTMovieAtomType(u64_t *outAtomSize, fourcc_t *outAtomType);

    u32_t readTIFFValue(u16_t fieldType);

    
	void write8BitData(const u8_t *data, size_t length);
    void write16BitData(const u16_t *data, size_t length);
    void write32BitData(const u32_t *data, size_t length);
    void write64BitData(const u64_t *data, size_t length);
    void writeData(i32_t typeSize, const void *data, size_t length);
    void _writeSwapped(const u8_t *data, size_t size);
	void _writeDataType(const u8_t *data, size_t size);
    
	void writeChar(char c) { write8BitData((u8_t *)&c, 1); }
    void writeFixLengthString(const GrString &string, i32_t length);

	void writeFourCC(fourcc_t value);
	void writeBool(bool value);
	void writeInt8(i8_t value);
	void writeUInt8(u8_t value);
	void writeInt16(i16_t value);
	void writeUInt16(u16_t value);
	void writeInt32(i32_t value);
	void writeUInt32(u32_t value);
	void writeInt64(i64_t value);
	void writeUInt64(u64_t value);
	void writeReal32(r32_t value);
	void writeReal64(r64_t value);
    void writeFix(const GrFix &value);
    void writeVec2d(const GrVec2d &vec);
    void writeVec3d(const GrVec3d &vec);
	void writeStr(const char *str);
    void writeString(const GrString &string);
    
    void writeQuotedStr(const char *str) {
        writeQuote();
        writeStr(str);
        writeQuote();
    }
 
    void writeQuotedString(const GrString &string) {
        writeQuote();
        writeString(string);
        writeQuote();
    }

    i32_t writePascalStr(const char *str);

    virtual void writeNewLine() {
        writeChar('\n');
        mOpenLineMode = false;
    }
    
    void writeSpace() { writeChar(' '); }
	void writeTab() { writeChar('\t'); }
	void writeComma() { writeChar(','); }
    void writeColon() { writeChar(':'); }
    void writeQuote() { writeChar('"'); }
	void writeIndent();
	void writeKey(const char *key);
	void writeLine(const char *key, const char *value);
	void writeLineBool(const char *key, bool value);
	void writeLineInt32(const char *key, i32_t value);
	void writeLineReal32(const char *key, i32_t value, i32_t fractionalDigits = 4);
    void writeLineFix(const char *key, const GrFix &value);
	void writeLineFormatted(const char *key, const char *format, ...);
	void writeLineStr(const char *key, const char *str);
    void writeLineString(const char *key, const GrString &string);
    void writeLineVec2(const char *key, const GrVec2d &vec, i32_t fractionalDigits = 4);
    void writeLineVec3(const char *key, const GrVec3d &vec, i32_t fractionalDigits = 4);
    void writeLineRGB(const char *key, const GrRGB &rgb, i32_t fractionalDigits = 4);
    void writeLineRangeRectHex(const char *key, const GrRangeRectd &rect);

    // Write without automatic indentation for hierarchical data structures like classes and arrays

    void writeQoutedText(const GrString &string);
    void writeTextBool(bool value);
	void writeTextInt32(i32_t value);
	void writeTextUInt32(u32_t value);
	void writeTextUInt32Hex(u32_t value);
	void writeTextInt64(i64_t value);
	void writeTextReal32(r32_t value, i32_t fractionalDigits = 4);
	void writeTextReal32Hex(r32_t value);
	void writeTextReal32AsInt(r32_t value, i32_t f = 1000);
	void writeTextReal64(r64_t value, i32_t fractionalDigits = 8);
	void writeTextReal64Hex(r64_t value);
	void writeTextReal64AsInt(r64_t value, i32_t f = 1000);
    void writeTextFix(const GrFix &value);
	void writeTextVec2(const GrVec2d &vec, i32_t fractionalDigits = 4);
    void writeTextVec3(const GrVec3d &vec, i32_t fractionalDigits = 4);
	void writeTextFixVec2(const GrFixVec2 &vec);
    void writeTextFixVec3(const GrFixVec3 &vec);

    void writeTextVec3Hex(const GrVec3d &vec);
    void writeTextRangeRectHex(const GrRangeRectd &rect);

    void writeTextRGB(const GrRGB &rgb, i32_t fractionalDigits = 4);
	void writeTextFlags(GrFlags flags);

    void writeClass(const GrString &className);
    void writeClassEnd();

		
	bool hasTiffSignature();
	bool hasDNGSignature();
	bool hasAIFFSignature();
	bool hasAIFCSignature();
	bool hasWAVESignature();
	bool hasQuickTimeSignature();
	bool hasMPEG4Signature();
	bool hasMXFSignature();
	bool hasMP3Signature();
	bool hasMIDISignature();


    gr_err_t readFile(GrOb *receiver) noexcept;

    
    GrFile *createVerboseFile(const GrString &filePath);
    void verboseOff();
    void verboseOn();
    void verboseText(const char *text);

	static bool fileExists(const GrString &filePath);
    static bool fileExists(const char *filePath);
	static GrFile::Signature fileSignature(const GrString &filePath);

    static bool isDir(const GrString &path) noexcept;
    static bool containsDir(const GrString &path, const GrString &dirName) noexcept;

    static i32_t dirList(const GrString &path, GrStringList &outList) noexcept;
    static i32_t fileList(const GrString &path, GrStringList &outList) noexcept;
    static i32_t countDir(const GrString &path) noexcept;
    static i32_t countFiles(const GrString &path) noexcept;

    static GrString buildFilePath(const GrString &path, const GrString &fileName) noexcept;
    static bool findFilePath(const GrString &filePath, const GrString &altRootDir, GrString &outFilePath) noexcept;
    
    static gr_err_t fileUTI(const GrString &filePath, GrString &outUTI) noexcept;

    
    static gr_err_t removeFile(const GrString &filePath) noexcept;
    
	static i32_t execFileAction(const GrString &dirPath, GrFileAction action, void *infoPtr = nullptr, i32_t maxDepth = FILE_ACTION_MAX_RECURSION_DEPTH, i32_t currDepth = 0);
    
    
    static gr_err_t writeCFPlistXML(const CFPropertyListRef plist) noexcept;
};



#endif  /* __GrFile_h__ */
