//
//  GrTTFFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 07.06.22.
//

#include "GrTTFFile.h"



GrTTFFile::GrTTFFile(const GrString &filePath) : GrFile(filePath) {
    
}



void GrTTFFile::start(i32_t flags) {

    gr_err_t result = Gr::SUCCESS;

    try {
        GrFile::start(flags);
        _readTables();
    }
    catch (gr_err_t excValue) {
        mReadFlag = false;
        mWriteFlag = false;
        result = excValue;
    }
}



GrTTFFile::~GrTTFFile() noexcept {

    free(mCmapSubtables);
    free(mGlyphMap);
    free(mGlyphOffsets);
}



void GrTTFFile::print(FILE *stream) const {

    fprintf(stream, "%s\n",  className());
    fprintf(stream, "  mMaxp.mNumGlyphs = %d\n", mMaxp.mNumGlyphs);

    fprintf(stream, "  Glyph map\n");
    for (i32_t i = 0; i < mMaxp.mNumGlyphs; i++) {
        fprintf(stream, "    %d: charCode = %d, glyphID = %d\n", i, mGlyphMap[i].mCharCode, mGlyphMap[i].mGlyphID);
    }
}



GrTTFTable *GrTTFFile::table(fourcc_t tag) {
/* Todo:!
    GrArrayIterator iterator(mTables);
    while (auto *table = (GrTTFTable *)iterator.next()) {
        if (table->mTag == tag)
            return table;
    }
*/
    return nullptr;
}




u32_t GrTTFFile::calculateTableChecksum(u32_t offset, u32_t length) {

    savePos();
    setPos(offset);
    u32_t sum = 0;
    u32_t nLongs = (length + 3) / 4;
    while (nLongs-- > 0) {
        sum += readUInt32();
    }

    restorePos();
    return sum;
}



bool GrTTFFile::readGlyph(u32_t charCode, GrTTFGlyph &outGlyph) {

    outGlyph.mCharCode = charCode;
    outGlyph.mNumberOfPoints = 0;
    outGlyph.mNumberOfContours = 0;

    for (i32_t i = 0; i < mMaxp.mNumGlyphs; i++) {

        if (mGlyphMap[i].mCharCode == charCode) {

            u32_t glyphID = mGlyphMap[i].mGlyphID;
            if (glyphID >= mMaxp.mNumGlyphs)
                return false;

            u32_t glyphOffset = mGlyphOffsets[glyphID];

            savePos();
            setPos(glyphOffset);
            outGlyph.mNumberOfContours = readInt16();
            outGlyph.mMinX = readInt16();
            outGlyph.mMinY = readInt16();
            outGlyph.mMaxX = readInt16();
            outGlyph.mMaxY = readInt16();

            if (outGlyph.mNumberOfContours == -1) {
                printf("readCompoundGlyph charCode = %d\n", charCode);
    //            this.readCompoundGlyph(file, glyph);
/*
                u16_t flags = readUInt16();
                u16_t componentGlyphIndex = readUInt16();
                if (flags & 0x1) {
                    i32_t x =
                }
                u16_t componentGlyphIndex = readUInt16();
*/
            }
            else {
                // Simple Glyph

                readSimpleContour(outGlyph);
            }

            restorePos();

            return true;
        }
    }
    
    return false;
}



bool GrTTFFile::readSimpleContour(GrTTFGlyph &outGlyph) {

    u16_t endPtsOfContour[512];     // TODO: Max number of contours in one glyph is 512
    
    if (outGlyph.mNumberOfContours == 0)
        return true;
    
    for (i32_t contourIndex = 0; contourIndex < outGlyph.mNumberOfContours; contourIndex++) {
        endPtsOfContour[contourIndex] = readUInt16();
//        printf("contourIndex = %d, endPtsOfContour = %d\n", contourIndex, endPtsOfContour[contourIndex] );
    }

    i32_t pointCount = endPtsOfContour[outGlyph.mNumberOfContours - 1] + 1;
    u16_t instructionLength = readInt16();
//    printf("pointCount = %d\n", pointCount);
//    printf("instructionLength = %d\n", instructionLength);
    skip(instructionLength);

    outGlyph.mNumberOfPoints = pointCount;
    outGlyph.mPoints = (GrTTFGlyphPoint *)calloc(pointCount, sizeof(GrTTFGlyphPoint));
    

    u8_t flags = 0x0;
    for (i32_t pointIndex = 0; pointIndex < pointCount; pointIndex++) {
    
        outGlyph.mPoints[pointIndex].mFlags = flags = readUInt8();
 //       printf("pointIndex = %d, flags = 0x%x\n", pointIndex, flags);
        if (flags & POINT_FLAG_REPEAT) {
            u8_t repeatCount = readUInt8();
 //           printf("repeatCount = %d\n", repeatCount);

            while (repeatCount-- > 0) {
                pointIndex++;
                outGlyph.mPoints[pointIndex].mFlags = outGlyph.mPoints[pointIndex - 1].mFlags;
            }
        }
    }


    i32_t contourIndex = 0;
    i32_t lastContourPointIndex = endPtsOfContour[0];
    for (i32_t pointIndex = 0; pointIndex < pointCount; pointIndex++) {
        if (pointIndex == lastContourPointIndex) {
            contourIndex++;
            lastContourPointIndex = endPtsOfContour[contourIndex];
            outGlyph.mPoints[pointIndex].mFlags |= POINT_FLAG_LAST_POINT;
        }
    }


    i16_t prevValue = 0;
    i16_t currentValue = 0;
    for (i32_t pointIndex = 0; pointIndex < pointCount; pointIndex++) {
//        printf("pointIndex = %d\n", pointIndex);

        u8_t flags = outGlyph.mPoints[pointIndex].mFlags;
        
        if (flags & POINT_FLAG_X_SHORT_VECTOR) {
            currentValue = readUInt8();
//            printf("   short: %d\n", currentValue);
            if (!(flags & POINT_FLAG_X_IS_SAME_OR_POSITIVE_X_SHORT_VECTOR)) {
//                printf("   negative\n");
                currentValue = -currentValue;
            }
        }
        else {
            if (flags & POINT_FLAG_X_IS_SAME_OR_POSITIVE_X_SHORT_VECTOR) {
//                printf("   same\n");
                currentValue = 0;
            }
            else
                currentValue = readInt16();
//            printf("   long: %d\n", currentValue);
        }
        
        outGlyph.mPoints[pointIndex].mX = currentValue + prevValue;
        prevValue = outGlyph.mPoints[pointIndex].mX;
    }


    prevValue = 0;
    currentValue = 0;
    for (i32_t pointIndex = 0; pointIndex < pointCount; pointIndex++) {

        u8_t flags = outGlyph.mPoints[pointIndex].mFlags;

        if (flags & POINT_FLAG_Y_SHORT_VECTOR) {
            currentValue = readUInt8();
            if (!(flags & POINT_FLAG_Y_IS_SAME_OR_POSITIVE_Y_SHORT_VECTOR))
                currentValue = -currentValue;
        }
        else {
            if (flags & POINT_FLAG_Y_IS_SAME_OR_POSITIVE_Y_SHORT_VECTOR)
                currentValue = 0;
            else
                currentValue = readInt16();
        }

        outGlyph.mPoints[pointIndex].mY = currentValue + prevValue;
        prevValue = outGlyph.mPoints[pointIndex].mY;
    }

/*
    for (i32_t pointIndex = 0; pointIndex < pointCount; pointIndex++) {
        printf("pointIndex = %d, flags = %x, x, y = %d, %d\n", pointIndex, outGlyph.mPoints[pointIndex].mFlags, outGlyph.mPoints[pointIndex].mX, outGlyph.mPoints[pointIndex].mY);
    }
*/
    
    return true;
}



i32_t GrTTFFile::mapCode(i32_t code) {
/*
    i32_t index = 0;
    for (var i = 0; i < this.cmaps.length; i++) {
        var cmap = this.cmaps[i];
        index = cmap.map(charCode);
        if (index) {
            break;
        }
    }
    return index;
 */
    return 0;
}



void GrTTFFile::_readTables() {
    
    mScalarType = readUInt32();
    mNumTables = readUInt16();
    mSearchRange = readUInt16();
    mEntrySelector = readUInt16();
    mRangeShift = readUInt16();
    
    mTables = new GrArray<GrTTFTable>(mNumTables, GrTTFTable::_memFunc);

    for (i32_t i = 0 ; i < mNumTables; i++) {
        
        auto table = mTables->addElement();
        if (table) {
            table->mTag = readFourCC();
            table->mChecksum = readUInt32();
            table->mOffset = readUInt32();
            table->mLength = readUInt32();

            char fourCCStr[GR_FOURCC_STRING_LENGTH];
            Gr::fourCCToStr(table->mTag, fourCCStr);
            printf("_readTables mTag = %s\n", fourCCStr);
            
            if (table->mTag == 'head') {
                savePos();
                setPos(table->mOffset);
                
                mHead.mVersion = readUInt32();
                mHead.mFontRevision = readFixPoint16_16();
                mHead.mChecksumAdjustment = readUInt32();
                mHead.mMagicNumber = readUInt32();
                mHead.mFlags = readUInt16();
                mHead.mUnitsPerEm = readUInt16();
                skip(16);
//                mCreatedDate; // TODO:
//                mModifiedDate;
                mHead.mMinX = readInt16();
                mHead.mMinY = readInt16();
                mHead.mMaxX = readInt16();
                mHead.mMaxY = readInt16();
                mHead.mMacStyle = readUInt16();
                mHead.mLowestRecPPEM = readUInt16();
                mHead.mFontDirectionHint = readInt16();
                mHead.mIndexToLocFormat = readInt16();
                mHead.mGlyphDataFormat = readInt16();
                
                // printf("mVersion = %f\n", mVersion);
                // printf("mFontRevision = %f\n", mFontRevision);
                // printf("mChecksumAdjustment = %d\n", mChecksumAdjustment);
                // printf("mMagicNumber = %d\n", mMagicNumber);
                // printf("mFlags = %d\n", mFlags);
                // printf("mUnitsPerEm = %d\n", mUnitsPerEm);
                // printf("mMinX = %d\n", mMinX);
                // printf("mMinY = %d\n", mMinY);
                // printf("mMaxX = %d\n", mMaxX);
                // printf("mMaxY = %d\n", mMaxY);
                // printf("mMacStyle = %d\n", mMacStyle);
                // printf("mLowestRecPPEM = %d\n", mLowestRecPPEM);
                // printf("mFontDirectionHint = %d\n", mFontDirectionHint);
                // printf("mIndexToLocFormat = %d\n", mIndexToLocFormat);
                // printf("mGlyphDataFormat = %d\n", mGlyphDataFormat);

                restorePos();
            }
            else {
                u32_t sum = calculateTableChecksum(table->mOffset, table->mLength);
                if (sum != table->mChecksum) {
                    char str[GR_FOURCC_STRING_LENGTH];
                    Gr::fourCCToStr(table->mTag, str);
                    table->mChecksumError = true;
                    printf("Checksum error in table %s, sum in table = %d, calculated sum = %d\n", str, table->mChecksum, sum);
                }
            }
            
            switch (table->mTag) {
                case 'maxp': mMaxpTable = table; break;
                case 'glyf': mGlyfTable = table; break;
                case 'cmap': mCmapTable = table; break;
                case 'loca': mLocaTable = table; break;
            }
        }
    }
    
    _readMaxp();
    _buildGlyphMap();
    
    _readCmap();
}



void GrTTFFile::_readMaxp() {

    if (mMaxpTable) {
        savePos();
        setPos(mMaxpTable->mOffset);

        mMaxp.mVersion = readUInt32();

        if (mMaxp.mVersion == 0x00005000) {
            mMaxp.mNumGlyphs = readUInt16();
        }
        else {
            mMaxp.mNumGlyphs = readUInt16();
            mMaxp.mMaxPoints = readUInt16();
            mMaxp.mMaxContours = readUInt16();
            mMaxp.mMaxCompositePoints = readUInt16();
            mMaxp.mMaxCompositeContours = readUInt16();
            mMaxp.mMaxZones = readUInt16();
            mMaxp.mMaxTwilightPoints = readUInt16();
            mMaxp.mMaxStorage = readUInt16();
            mMaxp.mMaxFunctionDefs = readUInt16();
            mMaxp.mMaxInstructionDefs = readUInt16();
            mMaxp.mMaxStackElements = readUInt16();
            mMaxp.mMaxSizeOfInstructions = readUInt16();
            mMaxp.mMaxComponentElements = readUInt16();
            mMaxp.mMaxComponentDepth = readUInt16();
        }

        printf("mMaxp.mVersion = %d, 0x%x\n", mMaxp.mVersion, mMaxp.mVersion);
        printf("mMaxp.mNumGlyphs = %d\n", mMaxp.mNumGlyphs);
        
        restorePos();
    }
}



void GrTTFFile::_readCmap() {

    if (mCmapTable) {
        savePos();
        setPos(mCmapTable->mOffset);

        mCmapVersion = readUInt16();
        mCmapNumSubTables = readUInt16();
        if (mCmapNumSubTables > 0) {
            
            printf("Cmap version %d, numSubTables %d\n", mCmapVersion, mCmapNumSubTables);
            mCmapSubtables = (GrTTFCmapSubtable *)malloc(sizeof(GrTTFCmapSubtable) * mCmapNumSubTables);
            if (mCmapSubtables) {
            
                for (i32_t i = 0; i < mCmapNumSubTables; i++) {
                    GrTTFCmapSubtable *subtable = &mCmapSubtables[i];
                    subtable->mPlatformID = readInt16();
                    subtable->mPlatformSpecificID = readInt16();
                    subtable->mOffset = readUInt32();
                    
                    if (subtable->mPlatformID == 0) {
                        if (subtable->mPlatformSpecificID == 4) {
                            // Unicode, non-BMP characters allowed
                            _readCmapTable(subtable);
                            break;
                        }
                        else if (subtable->mPlatformSpecificID == 3) {
                            // Unicode 2.0 or later semantics (BMP only)
                            _readCmapTable(subtable);
                            break;
                        }
                    }
                    else {
                        // TODO: Implement other combinations
                        printf("subtable->mPlatformID = %d, subtable->mPlatformSpecificID = %d\n", subtable->mPlatformID, subtable->mPlatformSpecificID);
                        // _readCmapTable(subtable);
                    }
                }
            }
        }

        restorePos();
    }
}



void GrTTFFile::_readCmapTable(GrTTFCmapSubtable *subtable) {
    
    u32_t minCharCode = UINT32_MAX;
    u32_t maxCharCode = 0;
    u32_t minGlyphID = UINT32_MAX;
    u32_t maxGlyphID = 0;

    if (!subtable)
        return;

    printf("mPlatformID = %d, mPlatformSpecificID = %d, mOffset = %d\n", subtable->mPlatformID, subtable->mPlatformSpecificID, subtable->mOffset);

    savePos();
    setPos(subtable->mOffset + mCmapTable->mOffset);

    
    i16_t format = readInt16();
    printf("_readCmapSubtable format = %d\n", format);

    if (format == 0) {
        // TODO: Implement!
    }
    else if (format == 2) {
        // TODO: Implement!
        // TODO
    }
    else if (format == 4) {

        // Segment mapping to delta values

        u16_t length = readUInt16();
        u16_t language = readUInt16();
        u16_t segCountX2 = readUInt16();
        u16_t segCount = segCountX2 / 2;
        u16_t searchRange = readUInt16();
        u16_t entrySelector = readUInt16();
        u16_t rangeShift = readUInt16();
        
        printf("length = %d\n", length);
        printf("language = %d\n", language);
        printf("segCountX2 = %d\n", segCountX2);
        printf("segCount = %d\n", segCount);
        printf("searchRange = %d\n", searchRange);
        printf("entrySelector = %d\n", entrySelector);
        printf("rangeShift = %d\n", rangeShift);

        
        auto data = (u16_t *)malloc(sizeof(u16_t) * segCount * 4);
        auto endCodeTable = &data[0];
        auto startCodeTable = &data[segCount];
        auto idDeltaTable = &data[segCount * 2];
        auto idRangeOffsetTable = &data[segCount * 3];
//        auto glyphIndexTable = &data[segCount * 4];

        for (i32_t i = 0; i < segCount; i++) {
            endCodeTable[i] = readUInt16();
        }

        u16_t reservedPad = readUInt16();

        for (i32_t i = 0; i < segCount; i++) {
            startCodeTable[i] = readUInt16();
        }

        for (i32_t i = 0; i < segCount; i++) {
            idDeltaTable[i] = readUInt16();
        }

        for (i32_t i = 0; i < segCount; i++) {
            idRangeOffsetTable[i] = readUInt16();
        }

        i64_t glyphIndexTableOffset = pos();

        i32_t n = 0;
        i32_t mapIndex = 0;
        u32_t glyphID = 0;

        
        for (i32_t i = 0; i < segCount; i++) {
            i32_t endCode = endCodeTable[i];
            i32_t startCode = startCodeTable[i];
            i32_t idDelta = idDeltaTable[i];
            i32_t idRangeOffset = idRangeOffsetTable[i];
            n += endCode - startCode + 1;
            printf("   endCode = %d, startCode = %d, idDelta = %d, idRangeOffset = %d\n", endCode, startCode, idDelta, idRangeOffset);
            
            for (i32_t charCode = startCode; charCode <= endCode; charCode++) {
                if (idRangeOffset != 0) {
                    
                    savePos();
                    i64_t pos = glyphIndexTableOffset + (i - segCount + idRangeOffset / 2 + (charCode - startCode));
                    setPos(pos);
                    glyphID = readUInt16();
                    restorePos();
                }
                else {
                    glyphID = (charCode + idDelta) & 0xFFFF;
                }
                glyphID %= 0x1000;
                mGlyphMap[mapIndex].mCharCode = charCode;
                mGlyphMap[mapIndex].mGlyphID = glyphID;
                mapIndex++;
            }
        }
    }
    else if (format == 6) {
        // TODO: Implement!
    }
    else if (format == 8) {
        // TODO: Implement!
    }
    else if (format == 10) {
        // TODO: Implement!
    }
    else if (format == 12) {

        // Segmented coverage

        u16_t reserved = readInt16();
        u32_t length = readUInt32();
        u32_t language = readUInt32();
        u32_t nGroups = readUInt32();

        i32_t mapIndex = 0;
        for (i32_t groupIndex = 0; groupIndex < nGroups; groupIndex++) {
            
            u32_t startCharCode = readUInt32();
            u32_t endCharCode = readUInt32();
            u32_t startGlyphID = readUInt32();
            

            printf("..... groupIndex = %d, startCharCode = %d, endCharCode = %d, startGlyphID = %d\n", groupIndex, startCharCode, endCharCode, startGlyphID);

            u32_t glyphID = startGlyphID;
            for (u32_t charCode = startCharCode; charCode <= endCharCode; charCode++) {
                printf("%d: glyphID = %d, charCode = %d\n", mapIndex, glyphID, charCode);
                mGlyphMap[mapIndex].mCharCode = charCode;
                mGlyphMap[mapIndex].mGlyphID = glyphID;
                mapIndex++;
                glyphID++;
            }

            if (startCharCode < minCharCode)
                minCharCode = startCharCode;
            if (endCharCode > maxCharCode)
                maxCharCode = endCharCode;
            if (startGlyphID < minGlyphID)
                minGlyphID = startGlyphID;
            if (startGlyphID + (endCharCode - startCharCode) > maxGlyphID)
                maxGlyphID = startGlyphID + (endCharCode - startCharCode);
        }
        
        printf("mapIndex = %d\n", mapIndex);
    }
    else if (format == 13) {
        // TODO: Implement!
    }
    else if (format == 14) {
        // TODO: Implement!
    }
    else {
        // TODO: Error, unknown format
    }

    print();

    restorePos();
}



bool GrTTFFile::_buildGlyphMap() {

    if (!mLocaTable)
        return false;

    if (mMaxp.mNumGlyphs < 1)
        return true;

    mGlyphOffsets = (u32_t *)malloc(sizeof(u32_t) * mMaxp.mNumGlyphs);
    if (!mGlyphOffsets)
        return false;

    mGlyphMap = (GrTTFMapItem *)malloc(sizeof(GrTTFMapItem) * mMaxp.mNumGlyphs);
    if (!mGlyphMap)
        return false;
    for (i32_t i = 0; i < mMaxp.mNumGlyphs; i++) {
        mGlyphMap[i].mCharCode = -1;
        mGlyphMap[i].mGlyphID = -1;
    }
    

    savePos();
    setPos(mLocaTable->mOffset);
    
//    printf("mGlyfTable->mOffset = %d\n", mGlyfTable->mOffset);
//    printf("mMaxp.mNumGlyphs = %d\n", mMaxp.mNumGlyphs);
    for (i32_t i = 0; i < mMaxp.mNumGlyphs; i++) {
        if (mHead.mIndexToLocFormat == 1) {
            mGlyphOffsets[i] = mGlyfTable->mOffset + readUInt32();
        }
        else {
            mGlyphOffsets[i] = mGlyfTable->mOffset + readUInt16() * 2;
        }
    }
    
    restorePos();
    
    return true;
}
