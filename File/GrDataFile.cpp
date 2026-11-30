//
//  GrDataFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 24.10.23.
//

#include "GrDataFile.h"
#include "GrParamSetupData.h"



const char *GrDataFile::_gFileIdentifier = "Grain#2001";
const char *GrDataFile::_gFileElementIdentifier = "GrEl";



GrDataFile::GrDataFile(const GrString &filePath) : GrFile(filePath) {
    
    _mElementPointers = new GrArray<i64_t>(256, nullptr);
}



GrDataFile::~GrDataFile() noexcept {
    
    delete _mElementPointers;
    delete _mElementInfos;

}



void GrDataFile::print(FILE *stream) const {

    fprintf(stream, "GrDataFile\n");
    
    if (_mPrintWriteInfo) {
        fprintf(stream, "  currentUid: %d\n", currentUid());
        fprintf(stream, "  elementCount: %d\n", elementCount());
    }

    if (_mPrintReadInfo) {
        fprintf(stream, "  mReadFileIdentifier: %s\n", mReadFileIdentifier.utf8());
        fprintf(stream, "  mReadFileTypeString: %s\n", mReadFileTypeString.utf8());
        fprintf(stream, "  mReadFileVersion: %d\n", mReadFileVersion);
        fprintf(stream, "  mReadFileChecksum: %d\n", mReadFileChecksum);
        fprintf(stream, "  mReadElementsCount: %d\n", mReadElementsCount);
        fprintf(stream, "  mReadDateTimeString: %s\n", mReadDateTimeString.utf8());
        fprintf(stream, "  mReadElementListPos: %lld\n", mReadElementListPos);
    }
    
    if (_mElementInfos) {
        i32_t total = _mElementInfos->length();
        i32_t n = Gr::minOfInt32(total, 16);
        for (i32_t i = 0; i < n; i++) {
            auto elementInfo = _mElementInfos->elementPtrAtIndex(i);
            fprintf(stream, "  element %d: mPos: %lld, mUid: %d, mParentUid: %d, mType: %d\n",
                    i, elementInfo->mPos, elementInfo->mUid,
                    elementInfo->mParentUid, elementInfo->mType);
        }

        if ( n < total) {
            fprintf(stream, "  ... %d more elements\n", total - n);
        }
    }

}



gr_err_t GrDataFile::close() {
    
    if (_mMustFinalize) {
        finalize();
    }

    return GrFile::close();
}



void GrDataFile::finalize() {

    if (mWriteFlag && elementCount() > 0) {

        i64_t elementListPos = pos();

        for (i32_t i = 0; i < elementCount(); i++) {
            auto p = _mElementPointers->elementAtIndex(i);
            writeInt64(p);
        }

        setPos(POS_ELEMENT_COUNT);
        writeInt32(_mElementPointers->length());

        setPos(POS_ELEMENTLIST_POS);
        writeInt64(elementListPos);
    }
}



void GrDataFile::writeHeader(const GrString &typeString) {

    _mPrintWriteInfo = true;

    writeStr(_gFileIdentifier);     // Identifier
    writeFixLengthString(typeString, LENGTH_TYPESTRING);    // Typestring
    writeInt32(1000);               // Data file version
    writeInt32(0);                  // Checksum, will be overwritten on finalize()
    writeInt32(0);                  // Elements count, will be overwritten in finalize()
    writeStr("20231024+1000000");   // DateTime, TODO: USer current datetime
    writeInt64(0);                  // Element list position, will be overwritten in finalize()

    _mMustFinalize = true;
}



i32_t GrDataFile::writeElement(i32_t type, i32_t parentUid) {
    
    _mElementPointers->push(pos());

    writeStr(_gFileElementIdentifier);  // Identifier
    writeInt32(type);                   // Type
    writeInt32(_mCurrentElementUid++);  // uid
    writeInt32(parentUid);              // Parent uid

    return _mCurrentElementUid - 1;
}



void GrDataFile::writePropertyString(i32_t key, const GrString &string) {

    writeInt16(PropertyType::String);
    writeInt32(key);
    writeInt32(string.length());
    writeString(string);
}



void GrDataFile::writePropertyInt8(i32_t key, i8_t value) {

    writeInt16(PropertyType::Byte);
    writeInt32(key);
    writeInt8(value);
}



void GrDataFile::writePropertyInt16(i32_t key, i16_t value) {

    writeInt16(PropertyType::Short);
    writeInt32(key);
    writeInt32(value);
}



void GrDataFile::writePropertyInt32(i32_t key, i32_t value) {

    writeInt16(PropertyType::Int);
    writeInt32(key);
    writeInt32(value);
}



void GrDataFile::writePropertyInt64(i32_t key, i64_t value) {

    writeInt16(PropertyType::Long);
    writeInt32(key);
    writeInt64(value);
}



void GrDataFile::writePropertyReal32(i32_t key, r32_t value) {

    writeInt16(PropertyType::Float);
    writeInt32(key);
    writeReal32(value);
}



void GrDataFile::writePropertyReal64(i32_t key, r64_t value) {

    writeInt16(PropertyType::Double);
    writeInt32(key);
    writeReal64(value);
}



void GrDataFile::writePropertyFix(i32_t key, const GrFix &value) {

    writeInt16(PropertyType::Fix);
    writeInt32(key);
    writeFix(value);
}



void GrDataFile::writePropertyEnd() {

    writeInt16(PropertyType::End);
}



void GrDataFile::writeParamGroup(GrParamGroup *paramGroup) {
    
    if (paramGroup != nullptr) {
        for (i32_t i = 0; i < paramGroup->length(); i++) {
            if (!paramGroup->isParamAtIndexDefault(i)) {
                if (auto param = paramGroup->paramSetupDataAtIndex(i)) {
                    printf("write param: %d\n", i);
                    writePropertyFix(param->mUid, paramGroup->fixValue(i));
                }
                else {
                    // TODO: Coming here is an error. Save errors for debugging!
                }
            }
        }
    }
}



void GrDataFile::readHeader() {

    _mPrintReadInfo = true;

    readToString(LENGTH_IDENTIFIER, mReadFileIdentifier);
    readToString(LENGTH_TYPESTRING, mReadFileTypeString);
    
    mReadFileVersion = readInt32();
    mReadFileChecksum = readInt32();
    mReadElementsCount = readInt32();
    
    readToString(LENGTH_DATETIME, mReadDateTimeString);
    
    mReadElementListPos = readInt64();

    _mElementInfos = new GrArray<GrDataFileElementInfo>(mReadElementsCount, GrDataFileElementInfo::_memFunc);

    
    // Read all element infos.
    
    setPos(mReadElementListPos);
    
    for (i32_t i = 0; i < mReadElementsCount; i++) {

        auto pos = readInt64();
        
        Gr::exc(pos < POS_ELEMENTS_START && pos >= mReadElementListPos, Gr::ERR_FILE_BAD_CONTENT);
            
        auto elementInfo = _mElementInfos->addElement();
        elementInfo->mPos = pos;
        _mElementPointers->push(pos);
        
        // Mark all other information as undefined.

        elementInfo->mUid = -1;
        elementInfo->mParentUid = -1;
        elementInfo->mType = -1;
    }
}



bool GrDataFile::readStartElementAtIndex(i32_t index) {

    bool result = false;

    auto elementInfo = _mElementInfos->elementPtrAtIndex(index);
    if (elementInfo) {
        setPos(elementInfo->mPos);      // Set the file position for reading
        fourcc_t magic = readFourCC();
        char buffer[GR_FOURCC_STRING_LENGTH];
        Gr::fourCCToStr(magic, buffer);
        printf("magic: %s\n", buffer);
        result = true;
    }
    
    return result;
}
