//
//  GrDataFile.h
//  GrLib
//
//  Created by Roald Christesen on 24.10.23.
//

#ifndef __GrDataFile_h__
#define __GrDataFile_h__

#include "Gr.h"
#include "GrFile.h"



class GrParamGroup;



struct GrDataFileElementInfo {

    i64_t mPos;
    i32_t mType;
    i32_t mUid;
    i32_t mParentUid;
    
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrDataFileElementInfo();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }
};



class GrDataFile : public GrFile {
    
public:
    enum PropertyType : i16_t {
        End = -1,
        Byte = 1,
        Short,
        Int,
        Long,
        Float,
        Double,
        Fix,
        String,
        Date,
        Time,
        DateTime
    };
    
    enum {
        LENGTH_IDENTIFIER = 10,
        LENGTH_TYPESTRING = 16,
        LENGTH_DATETIME = 16,

        POS_TYPESTRING = 10,
        POS_VERSION = POS_TYPESTRING + LENGTH_TYPESTRING,
        POS_CHECKSUM = POS_VERSION + 4,
        POS_ELEMENT_COUNT = POS_CHECKSUM + 4,
        POS_DATETIME = POS_ELEMENT_COUNT + 4,
        POS_ELEMENTLIST_POS = POS_DATETIME + 16,
        POS_ELEMENTS_START = POS_ELEMENTLIST_POS + 8
    };
    
    static const char *_gFileIdentifier;
    static const char *_gFileElementIdentifier;

protected:

    GrString mReadFileIdentifier;
    GrString mReadFileTypeString;
    i32_t mReadFileVersion = 0;
    i32_t mReadFileChecksum = 0;
    i32_t mReadElementsCount = 0;
    GrString mReadDateTimeString;
    i64_t mReadElementListPos = 0;

    bool _mMustFinalize = false;
    i32_t _mCurrentElementUid = 0;
    i64_t _mChecksumPos = 0;
    i64_t _mElementCountPos = 0;
    
    bool _mPrintWriteInfo = false;
    bool _mPrintReadInfo = false;
    
    GrArray<i64_t> *_mElementPointers = nullptr;
    GrArray<GrDataFileElementInfo> *_mElementInfos = nullptr;
    
public:
    GrDataFile(const GrString &filePath);
	~GrDataFile() noexcept;
    
	virtual const char *className() const noexcept override { return "GrDataFile"; }

    virtual void print(FILE *stream = stdout) const override;
    
    virtual gr_err_t close() override;
    void finalize();
    
    
    i32_t currentUid() const noexcept { return _mCurrentElementUid; }
    i32_t elementCount() const noexcept { return _mElementPointers->length(); }
    
    void writeHeader(const GrString &typeString);
    i32_t writeElement(i32_t type, i32_t parentUid = -1);
    void writePropertyString(i32_t key, const GrString &string);
    void writePropertyInt8(i32_t key, i8_t value);
    void writePropertyInt16(i32_t key, i16_t value);
    void writePropertyInt32(i32_t key, i32_t value);
    void writePropertyInt64(i32_t key, i64_t value);
    void writePropertyReal32(i32_t key, r32_t value);
    void writePropertyReal64(i32_t key, r64_t value);
    void writePropertyFix(i32_t key, const GrFix &value);

    void writePropertyEnd();

    void writeParamGroup(GrParamGroup *paramGroup);
    
    void readHeader();
    bool readStartElementAtIndex(i32_t index);
};



#endif  /* __GrDataFile_h__ */
