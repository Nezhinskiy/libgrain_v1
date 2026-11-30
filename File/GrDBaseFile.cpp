//
//  GrDBaseFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 26.10.23.
//

#include "GrDBaseFile.h"



GrDBaseFile::GrDBaseFile(const GrString &filePath) : GrFile(filePath) {
}



GrDBaseFile::~GrDBaseFile() noexcept {

    delete _mTempBuffer;
}



void GrDBaseFile::print(FILE *stream) const {
    
    fprintf(stream, "GrDBaseFile\n");

    fprintf(stream, "  Header:\n");
    fprintf(stream, "    mVersion: %d\n", mHeader->mVersion);
    fprintf(stream, "    mLastUpdate: %s\n", dateStr());
    fprintf(stream, "    mRowCount: %d\n", mHeader->mRowCount);
    fprintf(stream, "    mHeaderLength: %d\n", mHeader->mHeaderLength);
    fprintf(stream, "    mRowLength: %d\n", mHeader->mRowLength);
    fprintf(stream, "    mTransaction: %d\n", mHeader->mTransaction);
    fprintf(stream, "    mEncryption: %d\n", mHeader->mEncryption);
    fprintf(stream, "    mMdx: %d\n", mHeader->mMdx);
    fprintf(stream, "    mLanguage: %d\n", mHeader->mLanguage);
}



gr_err_t GrDBaseFile::close() {
    
    if (mHeader)
        free(mHeader);

    if (mColums)
        free(mColums);

    return GrFile::close();
}



void GrDBaseFile::start(i32_t flags) {

    gr_err_t result = Gr::SUCCESS;

    try {
        
        GrFile::start(flags);
        
        mHeader = (GrDBaseHeader *)malloc(sizeof(GrDBaseHeader));
        Gr::exc(mHeader == nullptr, Gr::ERR_MEM_CANT_ALLOCATE);
        
        mColums = nullptr;
        _mTempBuffer = new GrByteData(1024);
        
        setLittleEndian();
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    catch (...) {
        result = Gr::ERR_UNKNOWN;
    }


    Gr::exc(result != Gr::SUCCESS, result);
}


void GrDBaseFile::readAll() {

    readHeaderInfo();
    readColumnsInfo();
    
    mCurrRowIndex = 0;
}



void GrDBaseFile::dbVersionString(i32_t version, GrString &outString) const noexcept {

    switch (version) {
        case 0x02:  // Without memo fields
            outString = "FoxBase";
            break;
            
        case 0x03:  // Without memo fields
            outString = "FoxBase+/dBASE III+";
            break;
            
        case 0x04:  // Without memo fields
            outString = "dBASE IV";
            break;
            
        case 0x05:  // Without memo fields
            outString = "dBASE 5.0";
            break;
            
        case 0x83:
            outString = "FoxBase+/dBASE III+";
            break;
            
        case 0x8B:
            outString = "dBASE IV";
            break;
            
        case 0x30:  // Without memo fields
            outString = "Visual FoxPro";
            break;
            
        case 0xF5:  // Without memo fields
            outString = "FoxPro 2.0";
            break;
            
        default:
            outString.setFormatted(100, "Unknown, code 0x%.2X", version);
    }
}



void GrDBaseFile::readHeaderInfo() {

    mHeader->mVersion = readUInt8();
    read(3, mHeader->mLastUpdate);
    mHeader->mRowCount = readInt32();
    mHeader->mHeaderLength = readInt16();
    mHeader->mRowLength = readInt16();
    read(2, mHeader->mReserved1);
    mHeader->mTransaction = readUInt8();
    mHeader->mEncryption = readUInt8();
    read(12, mHeader->mReserved2);
    mHeader->mMdx = readUInt8();
    mHeader->mLanguage = readUInt8();
    read(2, mHeader->mReserved3);
}



void GrDBaseFile::writeHeaderInfo() {

    // TODO: Implement!
    /*
    time_t ps_calendar_time;
    struct tm *ps_local_tm;

    DB_HEADER *newheader = malloc(sizeof(DB_HEADER));
    if(NULL == newheader) {
        return -1;
    }
    memcpy(newheader, header, sizeof(DB_HEADER));

    ps_calendar_time = time(NULL);
    if(ps_calendar_time != (time_t)(-1)) {
        ps_local_tm = localtime(&ps_calendar_time);
        newheader->last_update[0] = ps_local_tm->tm_year;
        newheader->last_update[1] = ps_local_tm->tm_mon+1;
        newheader->last_update[2] = ps_local_tm->tm_mday;
    }

    newheader->header_length = rotate2b(newheader->header_length);
    newheader->record_length = rotate2b(newheader->record_length);
    newheader->records = rotate4b(newheader->records);

    // Make sure the header is written at the beginning of the file
    // because this function is also called after each record has been written.
    lseek(p_dbf->dbf_fh, 0, SEEK_SET);
    if ((write( p_dbf->dbf_fh, newheader, sizeof(DB_HEADER))) == -1 ) {
        free(newheader);
        return -1;
    }
    free(newheader);
    return 0;
    */
}



void GrDBaseFile::readColumnsInfo() {

    mColumnCount = columnCount();
    mHasVariableLengthFields = false;

    
    mColums = (GrDBaseField *)malloc(sizeof(GrDBaseField) * mColumnCount);
    Gr::exc(!mColums, Gr::ERR_MEM_CANT_ALLOCATE);

    setPos(sizeof(GrDBaseHeader));

    for (i32_t i = 0; i < mColumnCount; i++) {

        auto field = &mColums[i];

        read(11, (u8_t *)field->mName);

        field->mType = (GrDBaseFieldType)readUInt8();
        
        field->mAddress = readUInt32();

        field->mLength = readUInt8();
        if (field->mLength == 0) {
            mHasVariableLengthFields = true;
        }

        field->mDecimals = readUInt8();

        read(2, field->mReserved1);

        field->mOffset = readUInt32();

        read(7, field->mReserved1);

        field->mMdx = readUInt8();

        field++;
    }
    

    // Update field offsets.
    
    i32_t offset = 1;   // Skip first byte which indicates whether a record is deleted or not.

    for (u32_t i = 0; i < mColumnCount; i++) {
        
        mColums[i].mOffset = offset;
        offset += mColums[i].mLength;
    }
}



void GrDBaseFile::writeColumnsInfo() {
    // TODO: Implement!
/*
    lseek(p_dbf->dbf_fh, sizeof(DB_HEADER), SEEK_SET);

    if ((write( p_dbf->dbf_fh, fields, numfields * sizeof(DB_FIELD))) == -1 ) {
        perror(_("In function dbf_WriteFieldInfo(): "));
        return -1;
    }

    write(p_dbf->dbf_fh, "\r\0", 2);
 */
}
