//
//  GrTTFFile.h
//  GrLib
//
//  Created by Roald Christesen on 7.06.22.
//

/**
 *  @brief True Type Font File Utility Class.
 *
 *  TODO:
 *  This class is in experimantal state.
 *  What should happen with it?
 */

#ifndef __GrTTFFile_h__
#define __GrTTFFile_h__

#include "GrFile.h"
#include "GrArray.h"
#include "GrString.h"



struct GrTTFTable {
    fourcc_t mTag;
    u32_t mChecksum;
    u32_t mOffset;
    u32_t mLength;
    bool mChecksumError;
    
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrTTFTable();
        }
    }
};



struct GrTTFHead {
    u32_t mVersion;
    r32_t mFontRevision;
    u32_t mChecksumAdjustment;
    u32_t mMagicNumber;
    u16_t mFlags;
    u16_t mUnitsPerEm;
    u64_t mCreatedDate;
    u64_t mModifiedDate;
    i16_t mMinX;
    i16_t mMinY;
    i16_t mMaxX;
    i16_t mMaxY;
    u16_t mMacStyle;
    u16_t mLowestRecPPEM;
    i16_t mFontDirectionHint;
    i16_t mIndexToLocFormat;
    i16_t mGlyphDataFormat;
};



struct GrTTFGlyphPoint {
    u8_t mFlags;
    i16_t mX;
    i16_t mY;
};

struct GrTTFGlyph {
    u32_t mCharCode;
    i16_t mNumberOfContours;
    i16_t mNumberOfPoints;
    i16_t mMinX, mMinY, mMaxX, mMaxY;
    GrTTFGlyphPoint *mPoints = nullptr;
};


struct GrTTFMaxp {
    u32_t mVersion;
    u16_t mNumGlyphs;
    u16_t mMaxPoints;
    u16_t mMaxContours;
    u16_t mMaxCompositePoints;
    u16_t mMaxCompositeContours;
    u16_t mMaxZones;
    u16_t mMaxTwilightPoints;
    u16_t mMaxStorage;
    u16_t mMaxFunctionDefs;
    u16_t mMaxInstructionDefs;
    u16_t mMaxStackElements;
    u16_t mMaxSizeOfInstructions;
    u16_t mMaxComponentElements;
    u16_t mMaxComponentDepth;
};



struct GrTTFCmapSubtable {
    i16_t mPlatformID;
    i16_t mPlatformSpecificID;
    u32_t mOffset;
};



struct GrTTFMapItem {
    u32_t mCharCode;
    u32_t mGlyphID;
};



class GrTTFFile : public GrFile {

public:
    enum {
        POINT_FLAG_ON_CURVE = 0x1,
        POINT_FLAG_X_SHORT_VECTOR = 0x2,
        POINT_FLAG_Y_SHORT_VECTOR = 0x4,
        POINT_FLAG_REPEAT = 0x8,
        POINT_FLAG_X_IS_SAME_OR_POSITIVE_X_SHORT_VECTOR = 0x10,
        POINT_FLAG_Y_IS_SAME_OR_POSITIVE_Y_SHORT_VECTOR = 0x20,
        POINT_FLAG_OVERLAP_SIMPLE = 0x40,
        POINT_FLAG_RESEVED = 0x80,

        POINT_FLAG_LAST_POINT = 0x80
    };
	
private:
    u32_t mScalarType;
    u16_t mNumTables;
    u16_t mSearchRange;
    u16_t mEntrySelector;
    u16_t mRangeShift;

    GrTTFHead mHead;
    GrTTFMaxp mMaxp;

    
    // Tables

    GrArray<GrTTFTable> *mTables = nullptr;
    GrTTFTable *mMaxpTable = nullptr;
    GrTTFTable *mGlyfTable = nullptr;
    GrTTFTable *mCmapTable = nullptr;
    GrTTFTable *mLocaTable = nullptr;

    
    // cmap

    u16_t mCmapVersion = 0;
    u16_t mCmapNumSubTables = 0;
    GrTTFCmapSubtable *mCmapSubtables = nullptr;
    
    GrTTFMapItem *mGlyphMap = nullptr;
    u32_t *mGlyphOffsets = nullptr;

    
public:
    GrTTFFile(const GrString &filePath);
	~GrTTFFile() noexcept;
    
    virtual const char *className() const noexcept override { return "GrTTFFile"; }

    virtual void print(FILE *stream = stdout) const override;

    virtual void start(i32_t flags) override;

    
    GrTTFTable *table(fourcc_t tag);
    
    u32_t calculateTableChecksum(u32_t offset, u32_t length);
    i32_t charCodeAtIndex(i32_t index) {
        if (mGlyphMap) {
            if (index >= 0 && index < mMaxp.mNumGlyphs) {
                return mGlyphMap[index].mCharCode;
            }
        }
        return -1;
    }
    
    
    bool readGlyph(u32_t charCode, GrTTFGlyph &outGlyph);
    bool readSimpleContour(GrTTFGlyph &outGlyph);

    i32_t mapCode(i32_t code);

private:
    void _readTables();
    void _readCmap();
    void _readMaxp();
    void _readCmapTable(GrTTFCmapSubtable *subtable);
    bool _buildGlyphMap();
};


#endif  /* __GrTTFFile_h__ */
