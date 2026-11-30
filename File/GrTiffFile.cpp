//
//  GrTiffFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 18.11.23.
//

#include "GrTiffFile.h"
#include "GrImage.h"




GrTiffFile::GrTiffFile(const GrString &filePath) noexcept : GrFile(filePath) {
}



GrTiffFile::~GrTiffFile() noexcept {
}



gr_err_t GrTiffFile::writeImage(const GrImage *image, GrDataType dataType) noexcept {

    gr_err_t errCode = Gr::SUCCESS;
    
    try {

        Gr::exc(image == nullptr, Gr::ERR_NULL_DATA);
        // Gr::exc(image->isInterleaved() == false, Gr::ERR_IMG_UNSUPPORTED_PLANARITY);

        u16_t sampleFormat = SampleFormat_Undefined;
        u16_t bitsPerSample = 0;
        
        mComponentCount = image->componentCount();
        mUsedComponentCount = mComponentCount;
        if (image->hasAlpha() && mDropAlpha == true) {
            mUsedComponentCount--;
        }

        
        switch (dataType) {
            case GrDataType::Real32:
                bitsPerSample = 32;
                sampleFormat = SampleFormat_IEEEFP;
                break;
            case GrDataType::UInt8:
                bitsPerSample = 8;
                sampleFormat = SampleFormat_UInt;
                break;
            case GrDataType::UInt16:
                bitsPerSample = 16;
                sampleFormat = SampleFormat_UInt;
                break;
            case GrDataType::UInt32:
                bitsPerSample = 32;
                sampleFormat = SampleFormat_UInt;
                break;
            default:
                break;
        }

        if (dataType == GrDataType::Undefined) {
            
            if (image->isFloat()) {
                switch (image->bitsPerComponent()) {
                    case 32:
                        bitsPerSample = 32;
                        dataType = GrDataType::Real32;
                        sampleFormat = SampleFormat_IEEEFP;
                        break;
                }
            }
            else {
                switch (image->bitsPerComponent()) {
                    case 8:
                        bitsPerSample = 8;
                        dataType = GrDataType::UInt8;
                        sampleFormat = SampleFormat_UInt;
                        break;
                    case 16:
                        bitsPerSample = 16;
                        dataType = GrDataType::UInt16;
                        sampleFormat = SampleFormat_UInt;
                        break;
                    case 32:
                        bitsPerSample = 32;
                        dataType = GrDataType::UInt32;
                        sampleFormat = SampleFormat_UInt;
                        break;
                }
            }
        }

        Gr::exc(sampleFormat == SampleFormat_Undefined, Gr::ERR_UNSUPPORTED_DATA_TYPE);

        
        i32_t photometric = -1;
        switch (image->colorModel()) {
            case GrColorModel::RGB:
            case GrColorModel::RGBA:
                photometric = Photometric_RGB;
                break;

            case GrColorModel::Lumina:
            case GrColorModel::LuminaAlpha:
                photometric = Photometric_MinIsBlack;
                break;

            default:
                Gr::exc(photometric < 0, Gr::ERR_IMG_UNSUPPORTED_COLOR_MODEL);
        }

        checkBeforeWriting();
        setBigEndian();

        
        // Create tempfiles for data and geoData.
        
        // Todo: Use internal buffer instead of temporry file!

        GrString randomName;
        randomName.randomName(8);
        mTempDataFilePath = mFilePath.fileDirPath() + "/_" + randomName + ".dat";
        mTempDataFile = new GrFile(mTempDataFilePath);
        Gr::exc(mTempDataFile == nullptr, Gr::ERR_CLASS_INSTANTIATION_FAILED);
        mTempDataFile->startReadWriteOverwrite();

        mTempGeoDataFilePath = mFilePath.fileDirPath() + "/_" + randomName + "_geo.dat";
        mTempGeoDataFile = new GrFile(mTempGeoDataFilePath);
        Gr::exc(mTempGeoDataFile == nullptr, Gr::ERR_CLASS_INSTANTIATION_FAILED);
        mTempGeoDataFile->startReadWriteOverwrite();


        
        // Write header.
        
        writeUInt16(mEndian);
        writeUInt16(mMagic);
        writeUInt32(8);


        // Prepare and write entries.

        u32_t samplesPerPixel = image->componentCount();
        if (image->hasAlpha() && mDropAlpha == true) {
            samplesPerPixel--;
        }
        
        prepareEntry(GrTiffTag::ImageWidth, GrTiffType::Long, 1, image->width());
        prepareEntry(GrTiffTag::ImageHeight, GrTiffType::Long, 1, image->height());
        prepareEntry(GrTiffTag::BitsPerSample, GrTiffType::Short, 1, bitsPerSample);
        prepareEntry(GrTiffTag::RowsPerStrip, GrTiffType::Long, 1, image->height());
        prepareEntry(GrTiffTag::StripByteCounts, GrTiffType::Long, 1, (u32_t)image->memSize());
        
        prepareEntry(GrTiffTag::SamplesPerPixel, GrTiffType::Short, 1, samplesPerPixel);
        prepareEntry(GrTiffTag::SampleFormat, GrTiffType::Short, 1, sampleFormat);
        prepareEntry(GrTiffTag::PhotometricInterpretation, GrTiffType::Short, 1, photometric);
        prepareEntry(GrTiffTag::PlanarConfig, GrTiffType::Short, 1, PlanarConfig_Contig);
        prepareEntry(GrTiffTag::StripOffsets, GrTiffType::Long, 1, 0);


        if (image->isFloat()) {

            mMinSampleValues[0] = image->minSampleValue();
            mMaxSampleValues[0] = image->maxSampleValue();

            prepareEntry(GrTiffTag::SMinSampleValue, GrTiffType::Double, mUsedComponentCount, 0, mTempDataFile->pos());
            mTempDataFile->writeData(sizeof(r64_t), mMinSampleValues, mUsedComponentCount);

            prepareEntry(GrTiffTag::SMaxSampleValue, GrTiffType::Double, mUsedComponentCount, 0, mTempDataFile->pos());
            mTempDataFile->writeData(sizeof(r64_t), mMaxSampleValues, mUsedComponentCount);
        }


        if (image->isGeoTiffMode() == true) {

            // Geo Tiff

            prepareGeoEntry(GrGeoTiffKey::GTModelTypeGeoKey, 0, 1, GrTiffFile::GeoModelTypeProjected);
            prepareGeoEntry(GrGeoTiffKey::GTRasterTypeGeoKey, 0, 1, GrTiffFile::GeoRasterPixelIsArea);
            prepareGeoEntry(GrGeoTiffKey::GeogAngularUnitsGeoKey, 0, 1, GrTiffFile::GeoAngular_Degree);

            prepareGeoEntry(GrGeoTiffKey::ProjectedCSTypeGeoKey, 0, 1, 32632); // Todo: PCS_WGS84_UTM_zone_32N
            // Todo:
            // prepareGeoEntry(GrGeoTiffTag::ProjectedCitationGeoKey, (u16_t)GrTiffTag::GeoAsciiParams, 22, 0);

            
            if (mGeoAsciiString.length() > 0) {
                prepareEntry(GrTiffTag::GeoAsciiParams, GrTiffType::Ascii, 22 + 1, 0);
            }
            
            
            // Tie points, which comes with image.
            
            for (i32_t tiePointIndex = 0; tiePointIndex < image->tiePointCount(); tiePointIndex++) {
                GrVec3d rasterPos, modelPos;
                image->tiePoint(tiePointIndex, rasterPos, modelPos);
                addGeoTiePoint(rasterPos, modelPos);
            }

            if (mGeoTiePoints.size() > 0) {

                prepareEntry(GrTiffTag::GeoModelTiepoint, GrTiffType::Double, (u32_t)(mGeoTiePoints.size() * 6), 0, mTempDataFile->pos());

                for (auto &tiePoint : mGeoTiePoints) {
                    mTempDataFile->writeVec3d(tiePoint.mRasterPos);
                    mTempDataFile->writeVec3d(tiePoint.mModelPos);
                }
            }


            prepareEntry(GrTiffTag::GeoModelPixelScale, GrTiffType::Double, 3, 0, mTempDataFile->pos());
            mTempDataFile->writeVec3d(mGeoPixelScale);
            
            
            if (mGeoDoubleParamCount > 0) {
                
                prepareEntry(GrTiffTag::GeoDoubleParams, GrTiffType::Double, mGeoDoubleParamCount, 0, mTempDataFile->pos());
                // TODO:!!! mTempDataFile->writeVec3d();
            }


            {
                const char *buffer = "-999999";
                prepareEntry(GrTiffTag::GDAL_NoData, GrTiffType::Ascii, (u32_t)strlen(buffer) + 1, 0, mTempDataFile->pos());
                mTempDataFile->writeData(1, buffer, 8);
            }
            
            
            // GeoDirectory must allways be the last call.

            if (mGeoEntryPreparations.size() > 0) {
                u32_t keyDirectorySize = (u32_t)(mGeoEntryPreparations.size() * 4 + 4);  // 4 shorts per entry + 4 short for header.
                prepareEntry(GrTiffTag::GeoDirectory, GrTiffType::Short, keyDirectorySize, 0);
            }
        }


        mDataSize = mTempDataFile->pos();
        mGeoDataSize = mTempGeoDataFile->pos();
        printf("mDataSize: %lld\n", mDataSize);
        printf("mGeoDataSize: %lld\n", mGeoDataSize);

        sortPreparedEntries();
        writePreparedEntries();

        sortPreparedGeoEntries();
        writePreparedGeoEntries();
        

        verboseText("Writing image Data");
        verboseOff();
        writeImageData(image, dataType);
        verboseOn();

        updateEntryData();
                    
        verboseOff();
        
        mTempDataFile->close();
        mTempGeoDataFile->close();

        close();
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        errCode = Gr::ERR_STD_EXCEPTION;
        std::cerr << "GrTiffFile::_writeGroTiff std::exception: " << e.what() << std::endl; // TODO:!!!!
    }
    
    
    // Remove temporary files
    
    if (mTempDataFile != nullptr) {
        GrFile::removeFile(mTempDataFilePath);
        delete mTempDataFile;
    }
    
    if (mTempGeoDataFile != nullptr) {
        GrFile::removeFile(mTempGeoDataFilePath);
        delete mTempGeoDataFile;
    }

    return errCode;
}



void GrTiffFile::writeTag(GrTiffTag tag) {

    writeUInt16((u16_t)tag);
}



i32_t GrTiffFile::bytesForType(GrTiffType type) noexcept {
    
    switch (type) {
        case GrTiffType::Byte:
        case GrTiffType::Ascii:
        case GrTiffType::SByte:
        case GrTiffType::Undefine:
            return 1;

        case GrTiffType::Short:
        case GrTiffType::SShort:
            return 2;

        case GrTiffType::Long:
        case GrTiffType::SLong:
        case GrTiffType::Float:
            return 4;

        case GrTiffType::Rational:
        case GrTiffType::SRational:
        case GrTiffType::Double:
        case GrTiffType::Long8:
        case GrTiffType::SLong8:
        case GrTiffType::IFD8:
            return 8;
    }
}



void GrTiffFile::writeEntry(GrTiffEntryPreparation &entryPreparation) {
    
    auto e = &entryPreparation.mEntry;
    writeUInt16((u16_t)e->mTag);
    writeUInt16((u16_t)e->mType);
    writeUInt32(e->mCount);

    if (entryPreparation.mTempFilePos < 0) {
        switch (bytesForType(e->mType)) {
            case 1:
                writeUInt32(e->mOffset << 24);
                break;
            case 2:
                writeUInt32(e->mOffset << 16);
                break;
            case 4:
                writeUInt32(e->mOffset);
                break;
        }
    }
    else {
        writeUInt32(e->mOffset);
    }
}



void GrTiffFile::writeGeoEntry(GrGeoTiffEntry &entry) {
    
    writeUInt16((u16_t)entry.mKey);
    writeUInt16((u16_t)entry.mLocation);
    writeUInt16(entry.mCount);
    writeUInt16(entry.mOffset);
    
    // TODO: Implement offset
}



void GrTiffFile::prepareEntry(GrTiffTag tag, GrTiffType type, u32_t count, u32_t value, i64_t tempFilePos) {

    GrTiffEntryPreparation ep;
    ep.mEntry.mTag = tag;
    ep.mEntry.mType = type;
    ep.mEntry.mCount = count;
    ep.mTempFilePos = tempFilePos;

    i64_t dataSize = bytesForType(type) * count;
    
    if (dataSize <= 4) {
        ep.mEntry.mOffset = value;
        ep.mDataSize = 0;
    }
    else {
        ep.mEntry.mOffset = 0;  // Not set.
        ep.mDataSize = dataSize;
    }
    
    printf("prepareEntry: tag: %hu, type: %hu, count: %d, value: %d\n", tag, type, count, value);
    printf("   ep.mDataSize: %lld, mDataSize: %lld, tempFilePos: %lld\n", ep.mDataSize, dataSize, tempFilePos);

    mEntryPreparations.push_back(ep);
}



void GrTiffFile::prepareGeoEntry(GrGeoTiffKey key, u16_t location, u16_t count, u16_t offset, i64_t tempFilePos) {
    
    GrGeoTiffEntryPreparation gep;
    gep.mEntry.mKey = key;
    gep.mEntry.mLocation = location;
    gep.mEntry.mCount = count;
    gep.mTempFilePos = tempFilePos;

    i64_t dataSize = geoKeyBytes(key) * count;

    if (location == 0) {
        gep.mEntry.mOffset = offset;
        gep.mPosInFile = -1; // Not used.
        gep.mDataSize = 0;
    }
    else {
        gep.mEntry.mOffset = 0;  // Not set.
        gep.mPosInFile = 0; // Not set.
        gep.mDataSize = dataSize;
        mDataSize += dataSize;
    }
        
    mGeoEntryPreparations.push_back(gep);
}



void GrTiffFile::sortPreparedEntries() {
    
    std::sort(mEntryPreparations.begin(), mEntryPreparations.end(), GrTiffEntryPreparation::tagComparator);
}



void GrTiffFile::sortPreparedGeoEntries() {
    
    std::sort(mGeoEntryPreparations.begin(), mGeoEntryPreparations.end(), GrGeoTiffEntryPreparation::tagComparator);
}



void GrTiffFile::writePreparedEntries() {
    
    // printf("GrTiffFile::writePreparedEntries\n");
    
    u16_t entryCount = mEntryPreparations.size();
    
    verboseText("Start of Tiff entries");
    
    // Write IFD entry count.
    writeUInt16(entryCount);
    
    
    i64_t dataOffset = HeaderSize + IFDEntryCountSize + mEntryPreparations.size() * IFDEntrySize + NextIFDPosSize;
    printf("* * * * * dataOffset: %lld\n", dataOffset);
    printf("  HeaderSize: %d\n", HeaderSize);
    printf("  mEntryPreparations.size(): %lu\n", mEntryPreparations.size());
    printf("  IFDEntryCountSize: %d\n", IFDEntryCountSize);
    printf("  IFDEntrySize: %d\n", IFDEntrySize);
    printf("  NextIFDPos: %d\n", NextIFDPosSize);

    // Write entries.
    
    i32_t index = 0;
    for (auto &ep : mEntryPreparations) {
        
        ep.mPosInFile = pos();
        if (ep.mTempFilePos >= 0) {
            printf("* * * * tag: %hu, dataOffset: %lld, ep.mTempFilePos: %lld\n", ep.mEntry.mTag, dataOffset, ep.mTempFilePos);
            ep.mEntry.mOffset = (u32_t)(ep.mTempFilePos + dataOffset);
            printf("* * * * ep.mEntry.mOffset: %d\n", ep.mEntry.mOffset);
        }
        
        ep.print();
        verboseText("\nEntry");
        writeEntry(ep);
        
        index++;
    }
    
    // Next IFD position.
    verboseText("\nNext IFD");
    writeUInt32(0); // No other IFD.
    

    // Write data.
    verboseText("\nData");
    mTempDataFile->setPos(0);
    for (i64_t i = 0; i < mDataSize; i++) {
        writeUInt8(mTempDataFile->readUInt8());
    }
    
    // Write Geo keys.

}



void GrTiffFile::writePreparedGeoEntries() {

    u16_t entryCount = mGeoEntryPreparations.size();
    if (entryCount > 0) {

        mGeoDirectoryPos = pos();   // Save for later usage.
        

        // Write GeoKeyDirectory header.

        writeUInt16(mGeoKeyDirectoryVersion);
        writeUInt16(mGeoKeyRevision);
        writeUInt16(mGeoMinorRevision);
        writeUInt16(entryCount);  // Number of entries.

        
        // Write entries.
        
        for (auto &gep : mGeoEntryPreparations) {
            gep.mPosInFile = pos();
            gep.print();
            writeGeoEntry(gep.mEntry);
        }
    }
}



void GrTiffFile::updateEntryData() {

    for (auto &ep : mEntryPreparations) {
        
        switch (ep.mEntry.mTag) {

            case GrTiffTag::StripOffsets:
                // Supports only images with a single strip.
                setPos(ep.mPosInFile + 8);
                writeUInt32((u32_t)mPixelDataPos);
                break;

            case GrTiffTag::GeoDirectory:
                setPos(ep.mPosInFile + 8);
                writeUInt32((u32_t)mGeoDirectoryPos);
                break;

            default:
                break;
        }
    }
}



void GrTiffFile::writeImageData(const GrImage *image, GrDataType dataType) {
    
    if (image != nullptr) {
        
        mPixelDataPos = pos();  // Save for later usage.
        
        if (image->dataType() == dataType) {
            
            // Write data as it is.
 
            writeData((i32_t)Gr::dataTypeSize(dataType), image->immutablePixelDataPtr(), image->pixelCount());
        }
        else {

            // Write data by converting type.

            r32_t pixel[4] = { 0, 0, 0, 1 };
            GrImageAccess imageAccess((GrImage *)image, pixel);
            imageAccess.setPos(0, 0);
            
            if (dataType == GrDataType::Real32) {
                while (imageAccess.stepY()) {
                    while (imageAccess.stepX()) {
                        imageAccess.read();
                        for (i32_t i = 0; i < mUsedComponentCount; i++) {
                            writeReal32(pixel[i]);
                        }
                    }
                }
            }
            else if (dataType == GrDataType::UInt8) {
                while (imageAccess.stepY()) {
                    while (imageAccess.stepX()) {
                        imageAccess.read();
                        for (i32_t i = 0; i < mUsedComponentCount; i++) {
                            writeUInt8((u8_t)round(pixel[i] * UINT8_MAX));
                        }
                    }
                }
            }
            else if (dataType == GrDataType::UInt16) {
                while (imageAccess.stepY()) {
                    while (imageAccess.stepX()) {
                        imageAccess.read();
                        for (i32_t i = 0; i < mUsedComponentCount; i++) {
                            writeUInt16((u16_t)round(pixel[i] * UINT16_MAX));
                        }
                    }
                }
            }
            else if (dataType == GrDataType::UInt32) {
                while (imageAccess.stepY()) {
                    while (imageAccess.stepX()) {
                        imageAccess.read();
                        for (i32_t i = 0; i < mUsedComponentCount; i++) {
                            writeUInt32((u32_t)round(pixel[i] * UINT32_MAX));
                        }
                    }
                }
            }
        }
    }
}



void GrTiffFile::writeEntryData(GrTiffTag tag, const void *data, i32_t length) {
    
    if (data != nullptr) {

        for (auto &ep : mEntryPreparations) {

            if (ep.mEntry.mTag == tag) {

                savePos();
                setPos(ep.mPosInFile + 8);

                writeData(bytesForType(ep.mEntry.mType), data, length);

                restorePos();
            }
        }
    }
}



void GrTiffFile::writeTiffDoubles(i32_t n, const r64_t *data) {

    if (data != nullptr) {
        auto p = data;
        while (n > 0) {
            writeReal64(*p++);
            n--;
        }
    }
}



void GrTiffFile::addGeoTiePoint(const GrVec3d &rasterPos, const GrVec3d &modelPos) {
    
    GrGeoTiffTiePoint tiePoint;

    tiePoint.mRasterPos = rasterPos;
    tiePoint.mModelPos = modelPos;

    mGeoTiePoints.push_back(tiePoint);
}



void GrTiffFile::addGeoAscii(const char *str) {
    
    if (str != nullptr) {
        mGeoAsciiString.append(str);
        mGeoAsciiString.append('|');
    }
}


/*
 *  GrTiffFileValidator
 */

GrTiffFileValidator::GrTiffFileValidator(const GrString &filePath) noexcept : GrFile(filePath) {
}



GrTiffFileValidator::~GrTiffFileValidator() noexcept {
}



void GrTiffFileValidator::validate() noexcept {
    
    printf("TIFF validation of file: %s\n", mFilePath.utf8());

    try {
        checkBeforeReading();

        u8_t buffer[100];
        readStr(4, (char *)buffer);

        if (buffer[0] == 'I' && buffer[1] == 'I' && buffer[2] == 42 && buffer[3] == 0) {
            setLittleEndian();
            printf("  File has little endian byte order (Intel).\n");
        }
        else if (buffer[0] == 'M' && buffer[1] == 'M' && buffer[2] == 0 && buffer[3] == 42) {
            setBigEndian();
            printf("  File has big endian byte order (Motorola).\n");
        }
        else {
            printf("  Error in TIFF file header.\n");
            for (i32_t i = 0; i < 4; i++) {
                printf("    %d - %c, 0x%x, %d\n", i, buffer[i], buffer[i], buffer[i]);
            }
            Gr::exc(Gr::ERR_SPECIFIC);
        }
        
        i64_t ifdPos = readUInt32();
        while (ifdPos >= 8) {
            ifdPos = validateIFD(ifdPos);
        }
    }
    catch (gr_err_t errCode) {
        
    }
}



i64_t GrTiffFileValidator::validateIFD(i64_t filePos) {
    
    i64_t nextIFDPos = -1;

    mIFDCount++;

    printf("IFD (%d) at file position: %lld\n", mIFDCount, filePos);

    setPos(filePos);

    u16_t entryCount = readUInt16();
    printf("  IFD entries: %d\n", entryCount);

    for (u16_t i = 0; i < entryCount; i++) {

        printf("Entry (%d) at file position: %lld\n", i + 1, pos());

        GrTiffTag tag = (GrTiffTag)readUInt16();
        GrTiffType type = (GrTiffType)readUInt16();
        u32_t count = readUInt32();

        i32_t byteCount = GrTiffFile::bytesForType(type);
        i32_t dataSize = count * byteCount;
        u32_t offset = 0;
        if (dataSize <= 4) {
            if (byteCount == 1) {
                offset = readUInt8();
                skip(3);
            }
            else if (byteCount == 2) {
                offset = readUInt16();
                skip(2);
            }
            else if (byteCount >= 4) {
                offset = readUInt32();
            }
        }
        else {
            offset = readUInt32();
        }

        printf("  Tag: %hu - %s\n", tag, GrTiffFile::tagName(tag));
        printf("  Type: %hu - %s, byteCount: %d\n", (GrTiffType)type, GrTiffFile::typeName(type), byteCount);
        printf("  Count: %d - dataSize: %d\n", count, dataSize);
        printf("  Offset/Value: %d\n", offset);

        if (dataSize > 4) {
            savePos();

            setPos(offset);
            if ((GrTiffType)type == GrTiffType::Double) {
                for (i32_t i = 0; i < count; i++) {
                    r64_t value = readReal64();
                    printf("    %d: %f\n", i, value);
                }
            }
            else if ((GrTiffType)type == GrTiffType::Ascii) {
                char buffer[1000];
                readStr(MIN(count, 1000), buffer);
                printf("    %s\n", buffer);
            }


            restorePos();
        }

        if (tag == GrTiffTag::GeoDirectory) {
            mGeoDirectoryPos = offset;
        }
    }


    if (mGeoDirectoryPos > 0) {
        savePos();
        validateGeo(mGeoDirectoryPos);
        restorePos();
    }
    
    nextIFDPos = readUInt32();
    printf("Next IFD at file position: %lld\n", nextIFDPos);
    
    return nextIFDPos;
}



i64_t GrTiffFileValidator::validateGeo(i64_t filePos) {
    
    printf("GeoTIFF directory at file position: %lld\n", filePos);

    setPos(filePos);

    u16_t keyDirectoryVersion = readUInt16();
    u16_t keyRevision = readUInt16();
    u16_t minorRevision = readUInt16();
    u16_t keysCount = readUInt16();

    printf("  keyDirectoryVersion: %d\n", keyDirectoryVersion);
    printf("  keyRevision: %d\n", keyRevision);
    printf("  minorRevision: %d\n", minorRevision);
    printf("  keysCount: %d\n", keysCount);
    
    
    for (u16_t i = 0; i < keysCount; i++) {
        
        printf("Key (%d) at file position: %lld\n", i + 1, pos());
        
        u16_t keyId = readUInt16();
        u16_t tiffTagLocation = readUInt16();
        u16_t count = readUInt16();
        u16_t valueOffset = readUInt16();
        
        printf("  KeyID: %d - %s\n", keyId, GrTiffFile::geoKeyName(keyId));
        printf("  TIFFTagLocation: %d\n", tiffTagLocation);
        printf("  Count: %d\n", count);
        printf("  Offset/Value: %d\n", valueOffset);
    }
    
    return pos();
}

