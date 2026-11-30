//
//  GrDBaseFile.hpp
//  GrLib
//
//  Created by Roald Christesen on 26.10.23.
//

/**
 *  @brief File Reader for dBase files.
 *
 *  @section limitations Limitations
 *
 *  The class does not handle Memo field and files.
 */

// TODO: Implement functionality to create and write into dbase files.

#ifndef __GrDBaseFile_h__
#define __GrDBaseFile_h__

#include "Gr.h"
#include "GrFile.h"
#include "GrByteData.h"



enum GrDBaseFieldType : u8_t {
    Undefined = 0,
    String = 'C',       // A string of characters, padded with spaces if shorter than the field length
    Integer = 'I',      // 32 bit integer, stored as little endian
    ShortInt = 'O',     // 16 bit integer, stored as little endian
    Float = 'F',        // Floating point number, stored as string, padded with spaces if shorter than the field length
    Numeric = 'N',      // Floating point number, stored as string, padded with spaces if shorter than the field length
    Date = 'D',         // Date stored as string in YYYYMMDD format
    DateTime = 'T',     // A date and time, stored as a number
    Currency = 'Y',     // Floating point number, stored as binary in (usually) 8 bytes.
    Logical = 'L',      // A boolean value, stored as one of YyNnTtFf. May be set to ? if not initialized
    General = 'G',
    Memo = 'M',
    Blob = 'P'
};



/**
 *  @brief Standard dBASE Header.
 *
 *  Offsets of this header are the same in all versions of dBASE except dBASE 7.0.
 *
 *  @warning It is recommend not to access GrDBaseHeader directly.
 */
struct GrDBaseHeader {
    
    u8_t mVersion;          //!< Byte: 0, dBase version.
    u8_t mLastUpdate[3];    //!< Byte: 1-3, date of last update.
    u32_t mRowCount;        //!< Byte: 4-7, number of rows in table.
    u16_t mHeaderLength;    //!< Byte: 8-9, number of bytes in the header.
    u16_t mRowLength;       //!< Byte: 10-11, number of bytes in each row..
    u8_t mReserved1[2];     //!< Byte: 12-13, reserved, see specification of dBase databases.
    u8_t mTransaction;      //!< Byte: 14, Flag indicating incomplete transaction.
    u8_t mEncryption;       //!< Byte: 15, Encryption Flag.
    u8_t mReserved2[12];    //!< Byte: 16-27, reserved for dBASE in a multiuser environment.
    u8_t mMdx;              //!< Byte: 28, Production MDX file flag.
    u8_t mLanguage;         //!< Byte: 29, Language driver ID, for Visual FoxPro.
    u8_t mReserved3[2];     //!< Byte: 30-31, reserved, filled with zero.
};



/**
 *  @brief Field Descriptor Array.
 *
 *  Offsets of this header are the same in all versions of dBASE.
 *
 *  @warning It is recommend not to access GrDBaseFiel directly.
 */
struct GrDBaseField {
    
    char mName[11];             //!< Byte: 0-10; field name in ASCII.
    GrDBaseFieldType mType;     //!< Byte: 11; field type in ASCII (C, D, L, M or N).
    u32_t mAddress;             //!< Byte: 12-15; field data address.
    u8_t mLength;               //!< Byte: 16; field length in binary.
    u8_t mDecimals;             //!< Byte: 17; field decimal count in binary.
    u8_t mReserved1[2];         //!< Byte: 18-30; reserved.
    u32_t mOffset;
    u8_t mReserved2[7];
    u8_t mMdx;                  //!< Byte: 31; Production MDX field flag.
};



/**
 *  @brief Memo File Structure (.FPT)
 */


/**
 *  @brief Memo Header Record.
 */
struct GrDBaseMemoHeader {

    u32_t mBlockAddress;    //!< 0-3 Location of next free block [1]
    u8_t mReserved1[2];     //!< 4-5 Unused
    u16_t mBlockSize;       //!< 6-7 Block size (bytes per block) [1]
    u16_t mReserved2[504];  //!< 8-511 Unused
 };



/**
 *  @brief Memo Block Header and Memo Text.
 */
struct GrDBaseMemoBlockTop {

    u32_t mSignature;       //!< 0-3 Idicates the type of data in the block, 0 = picture, 1 = text
    u32_t mBlockLength;     //!< 4-7 Length [1] of memo (in bytes)
    // 8-n Memo text (n = length)
};



class GrDBaseFile : public GrFile {
    
protected:
    
    u32_t mRealFilesize;        //!< the pysical size of the file, as stated from filesystem.
    u32_t mCalcFilesize;        //!< the calculated filesize.
    GrDBaseHeader *mHeader;     //!< header of .dbf file.
    GrDBaseField *mColums;      //!< array of field specification.
    u32_t mColumnCount;         //!< number of columns.
    u8_t mIntegrity[7];         //!< integrity could be: valid, invalid.
    i32_t mCurrRowIndex;        //!< Current Row index.
    char errmsg[254];           //!< errorhandler, maximum of 254 characters. TODO: Replace

    bool mHasVariableLengthFields = false;
    GrByteData *_mTempBuffer = nullptr;

public:
    GrDBaseFile(const GrString &filePath);
    ~GrDBaseFile() noexcept;
    
    virtual const char *className() const noexcept override { return "GrDBaseFile"; }
    
    virtual void print(FILE *stream = stdout) const override;

    virtual gr_err_t close() override;
    
    virtual void start(i32_t flags) override;

    
    void readAll();
    
    bool hasVariableLengthFields() const noexcept { return mHasVariableLengthFields; }
    
    void dbVersionString(i32_t version, GrString &outString) const noexcept;
    void readHeaderInfo();
    void writeHeaderInfo();
    void readColumnsInfo();
    void writeColumnsInfo();

    u32_t rowCount() const noexcept {
        if (mHeader->mRowCount > 0) {
            return mHeader->mRowCount;
        }
        else {   // TODO: Error message!
            return -1;
        }
        return 0;
    }

    u32_t columnCount() const noexcept {
        if (mHeader->mHeaderLength > 0) {
            return ((mHeader->mHeaderLength - sizeof(GrDBaseHeader) - 1) / sizeof(GrDBaseField));
        }
        else {   // TODO: Error message!
            return -1;
        }
        return 0;
    }



    bool hasColumn(i32_t columnIndex) const noexcept {
        return columnIndex >= 0 && columnIndex < mColumnCount;
    }

    bool hasRow(i32_t rowIndex) const noexcept {
        return rowIndex >= 0 && rowIndex < mHeader->mRowCount;
    }

    bool hasField(i32_t rowIndex, i32_t columnIndex) const noexcept {
        return hasColumn(columnIndex) & hasRow(rowIndex);
    }

    bool columnName(i32_t columnIndex, GrString &outName) const noexcept {
        if (hasColumn(columnIndex)) {
            return outName.setByBuffer(mColums[columnIndex].mName, 10);
        }
        else {
            outName = "invalid";
            return false;
        }
    }
    
    i32_t columnLength(i32_t columnIndex) const noexcept {
        return hasColumn(columnIndex) ? mColums[columnIndex].mLength : -1;
    }

    u32_t columnOffset(i32_t columnIndex) const noexcept {
        return hasColumn(columnIndex) ? mColums[columnIndex].mOffset : -1;
    }

    GrDBaseFieldType columnType(i32_t columnIndex) const noexcept {
        return hasColumn(columnIndex) ? mColums[columnIndex].mType : GrDBaseFieldType::Undefined;
    }
    
    
    u8_t columnDecimals(i32_t columnIndex) const noexcept {
        return hasColumn(columnIndex) ? mColums[columnIndex].mDecimals : -1;
    }
    
    u32_t columnAddress(i32_t columnIndex) const noexcept {
        return hasColumn(columnIndex) ? mColums[columnIndex].mAddress : -1;
    }

    /* TODO: Check!
    void setField(GrDBaseField *field, GrDBaseFieldType type, const char *name, u8_t len, u8_t dec) noexcept {
        memset(field, 0, sizeof(GrDBaseField));
        field->mType = type;
        strncpy(field->mName, name, 11);
        field->mLength = len;
        field->mDecimals = dec;
    }
     */
    
    const char *dateStr() const noexcept {
        static char date[10];
        if (mHeader->mLastUpdate[0]) {
            snprintf(date, 10, "%d-%02d-%02d",
                     1900 + mHeader->mLastUpdate[0],
                     mHeader->mLastUpdate[1],
                     mHeader->mLastUpdate[2]);
            return date;
        }
        else {
            return "";
        }
    }
    
    i32_t headerSize() const noexcept {
        if (mHeader->mHeaderLength > 0) {
            return mHeader->mHeaderLength;
        }
        else {
            // TODO: Error message!
            return -1;
        }
    }
    
    i32_t rowLength() const noexcept {
        if (mHeader->mRowLength > 0) {
            return mHeader->mRowLength;
        }
        else {
            // TODO: Error message!
            return -1;
        }
    }
    
    i32_t version() {
        if (mHeader->mVersion == 0 ) {
            // TODO: Error message!
            return -1;
        }
        else {
            return mHeader->mVersion;
        }
    }
    
    i32_t isMemo() {
        if (mHeader->mVersion == 0 ) {
            // TODO: Error message!
            return -1;
        }
        else {
            return (mHeader->mVersion & 128) == 128 ? 1 : 0;
        }
    }
    
    
    i32_t setRowIndex(i32_t rowIndex) {
        if (rowIndex >= (i32_t)mHeader->mRowCount) {
            return -1;
        }
        else if (rowIndex < 0) {
            if (mHeader->mRowCount + rowIndex < 0) {
                return -2;
            }
            else {
                mCurrRowIndex = (i32_t)mHeader->mRowCount + rowIndex;
            }
        }
        else {
            mCurrRowIndex = rowIndex;
        }
        return mCurrRowIndex;
    }


    i32_t readField(i32_t rowIndex, i32_t columnIndex, void *outData) {

        if (rowIndex < 0 || rowIndex >= mHeader->mRowCount)
            return -1;

        if (columnIndex < 0 || columnIndex >= columnCount())
            return -2;

        setPos(_rowFilePos(rowIndex));
        read(mHeader->mRowLength, (u8_t *)outData);

        return rowIndex;
    }

    
    i32_t readRecord(i32_t rowIndex, void *outData) {
    
        if (rowIndex < 0 || rowIndex >= mHeader->mRowCount)
            return -1;
        
        setPos(_rowFilePos(rowIndex));
        read(mHeader->mRowLength, (u8_t *)outData);
        
        return rowIndex;
    }


    i32_t readNextRecord(void *outData) {
        
        if (mCurrRowIndex >= mHeader->mRowCount)
            return -1;
        
        setPos(_rowFilePos(mCurrRowIndex));
        read(mHeader->mRowLength, (u8_t *)outData);
        mCurrRowIndex++;
        
        return mCurrRowIndex - 1;
    }
    
    
    i32_t readString(i32_t rowIndex, i32_t columnIndex, GrString &outString) {

        if (hasField(rowIndex, columnIndex)) {
            auto pos = _fieldFilePos(rowIndex, columnIndex);
            auto length = columnLength(columnIndex);
            setPos(pos);
            Gr::exc(_mTempBuffer->checkCapacity(length) == nullptr, Gr::ERR_MEM_CANT_ALLOCATE);
            read(length, _mTempBuffer->data());
            outString.setByByteData(_mTempBuffer, length);
            return outString.length();
        }

        return 0;
    }


    /* TODO: Implement!
    i32_t appendRecord(char *record, i32_t len) {
    }
     */

    
    i64_t _rowFilePos(i32_t rowIndex) {
        return (i64_t)rowIndex * mHeader->mRowLength + mHeader->mHeaderLength;
    }

    i64_t _fieldFilePos(i32_t rowIndex, i32_t columnIndex) {
        return _rowFilePos(rowIndex) + mColums[columnIndex].mOffset;
    }
};



#endif  /* __GrDBaseFile_h__ */
