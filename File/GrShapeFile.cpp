//
//  GrShapeFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 05.07.23.
//

#include "GrShapeFile.h"
#include "GrGeo.h"
#include "GrGeoShape.h"



GrShapeFile::GrShapeFile(const GrString &filePath) : GrFile(filePath) {
}



GrShapeFile::~GrShapeFile() noexcept {
}



void GrShapeFile::print(FILE *stream) const {
    
    fprintf(stream, "GrShapeFile\n");
    fprintf(stream, "  _mShapeFileCode: %d (must be 9994)\n", _mShapeFileCode);
    fprintf(stream, "  _mShapeFileLength: %d 16-bit words\n", _mShapeFileLength);
    fprintf(stream, "  _mShapeFileVersion: %d\n", _mShapeFileVersion);
    fprintf(stream, "  mShapeType: %d\n", mShapeType);
    fprintf(stream, "  shapeTypeName: %s\n", shapeTypeName());

    for (i32_t i = 0; i < 8; i++) {
        fprintf(stream, "  _mShapeBoundingBox %d: %f\n", i, _mShapeBoundingBox[i]);
    }
}



void GrShapeFile::start(i32_t flags) {

    gr_err_t result = Gr::SUCCESS;

    try {
        
        GrFile::start(flags);
        
        // Read 100 bytes header
        // Header stores data in different endian order!
        
        checkBeforeReading();

        setBigEndian();
        _mShapeFileCode = this->readInt32();
        skip(20);
        _mShapeFileLength = this->readInt32();
        setLittleEndian();
        _mShapeFileVersion = this->readInt32();
        mShapeType = (GrGeoShape::ShapeType)this->readInt32();

        for (i32_t i = 0; i < 8; i++) {
            _mShapeBoundingBox[i] = this->readReal64();
        }
            
        _mRecordStartPos = this->pos();
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    catch (...) {
        result = Gr::ERR_UNKNOWN;
    }


    Gr::exc(result != Gr::SUCCESS, result);
}





void GrShapeFile::setGeoShape(GrGeoShape *geoShape) noexcept {

    mShape = geoShape;
}



gr_err_t GrShapeFile::_readAllPoints(ReadMode mode) noexcept {

    gr_err_t errCode = Gr::SUCCESS;

    i32_t recordIndex = 0;

    try {
        Gr::exc(mShape == nullptr, ERR_MISSING_GEO_SHAPE_PTR);
        Gr::exc(mShapeType != GrGeoShape::ShapeType::Point, ERR_WRONG_SHAPE_TYPE);

        mShape->setShapeType(mShapeType);
        for (i32_t i = 0; i < 8; i++)
            mShape->_mShapeBoundingBox[i] = _mShapeBoundingBox[i];

        switch (mode) {
                
            case ReadMode::Count:
                mShape->mPointCount = 0;
                break;

            case ReadMode::Read:
                Gr::exc(mShape->mPointCount < 0, Gr::ERR_SPECIFIC);
                mShape->mPoints.reserve(mShape->mPointCount);
                Gr::exc(mShape->mPoints.capacity() != mShape->mPointCount, Gr::ERR_MEM_CANT_ALLOCATE);
                break;
        }
        
        this->setPos(_mRecordStartPos);

        i64_t pos = _mRecordStartPos;
        i64_t skipN = 0;
        while (pos + skipN < size()) {
            if (skipN > 0) {
                this->skip(skipN);
                skipN = 0;
            }

            setBigEndian();
            
            i32_t recordNumber = this->readInt32();
            i32_t contentLength = this->readInt32();
            
            if (contentLength == 10) {  // Point in shape files consists of 10 words (20 bytes)

                GrVec2d point;

                setLittleEndian();
                auto recordShapeType = (GrGeoShape::ShapeType)this->readInt32();
                Gr::exc(recordShapeType != GrGeoShape::ShapeType::Point, ERR_WRONG_SHAPE_TYPE);
                
                switch (mode) {
                        
                    case ReadMode::Count:
                        mShape->mPointCount++;
                        skipN = 16;
                        break;
                    
                    case ReadMode::Read:
                        Gr::exc(recordIndex >= mShape->mPointCount, Gr::ERR_SPECIFIC);
                        this->readVec2d(point);
                        mShape->mPoints.push_back(point);
                        mShape->addPointToRange(point);
                        break;
                }
            }
            else {
                skipN = contentLength * 2;
            }

            recordIndex++;
            pos = this->pos();
        }
    }
    catch (gr_err_t excValue) {

        if (mode == ReadMode::Read && recordIndex == mShape->mPointCount) {
            // If all points are there when in read mode, mark as succeeded.
            errCode = Gr::SUCCESS;
        }
        else {
            errCode = excValue;
        }
    }
    catch (const std::exception &e) {
        std::cerr << "GrShapeFile::_readAllPoints std::exception: " << e.what() << std::endl; // TODO:!!!!
    }

    if (errCode != Gr::SUCCESS) {
        printf("GrShapeFile::_readAllPoints errCode: %d\n", errCode);
    }
    

    return errCode;
}



gr_err_t GrShapeFile::_readAllPolys(ReadMode mode) noexcept {

    // TODO: Show progress, how?

    gr_err_t errCode = Gr::SUCCESS;

    i32_t recordIndex = 0;

    try {
        Gr::exc(!mShape, ERR_MISSING_GEO_SHAPE_PTR);
        
        if (mShapeType != GrGeoShape::ShapeType::PolyLine && mShapeType != GrGeoShape::ShapeType::Polygon)
            Gr::exc(ERR_WRONG_SHAPE_TYPE);

        mShape->setShapeType(mShapeType);
        mShape->updateClosedPathDrawing();
        for (i32_t i = 0; i < 8; i++)
            mShape->_mShapeBoundingBox[i] = _mShapeBoundingBox[i];

        switch (mode) {
                
            case ReadMode::Count:
                mShape->mPolyCount = 0;
                mShape->mPartCount = 0;
                mShape->mPointCount = 0;
                break;

            case ReadMode::Read:
                Gr::exc(mShape->mPolyCount < 0, Gr::ERR_SPECIFIC);
                mShape->mParts.reserve(mShape->mPartCount);
                Gr::exc(mShape->mParts.capacity() != mShape->mPartCount, Gr::ERR_MEM_CANT_ALLOCATE);
                mShape->mPolys.reserve(mShape->mPolyCount);
                Gr::exc(mShape->mPolys.capacity() != mShape->mPolyCount, Gr::ERR_MEM_CANT_ALLOCATE);
                break;
        }
        
        this->setPos(_mRecordStartPos);

        i32_t partIndex = 0;
        i32_t pointIndex = 0;

        i64_t pos = _mRecordStartPos;
        i64_t skipN = 0;
        while (pos + skipN < size()) {
            
            if (skipN > 0) {
                this->skip(skipN);
                skipN = 0;
            }

            switch (mode) {
                    
                case ReadMode::Count:
                    {
                        mShape->mPolyCount++;
                        this->skip(3 * 4 + 4 * 8);
                        i32_t partN = this->readInt32();
                        i32_t pointN = this->readInt32();
                        mShape->mPartCount += partN;
                        mShape->mPointCount += pointN;
                        
                        skipN = 4 * partN + 8 * 2 * pointN;
                    }
                    break;
                    
                case ReadMode::Read:
                    {
                        Gr::exc(recordIndex >= mShape->mPolyCount, Gr::ERR_SPECIFIC);
                        
                        mRecordFilePosTable.push_back((i32_t)this->pos());
                        
                        setBigEndian();
                        
                        GrGeoShapePoly poly;
                        
                        poly.mShape = mShape;
                        poly.mRecordNumber = this->readInt32();
                        poly.mContentLength = this->readInt32();
                        
                        setLittleEndian();
                        poly.mShapeType = (GrGeoShape::ShapeType)this->readInt32();
                        if (poly.mShapeType != GrGeoShape::ShapeType::PolyLine && poly.mShapeType != GrGeoShape::ShapeType::Polygon)
                            Gr::exc(ERR_WRONG_SHAPE_TYPE);
                        
                        poly.mBoundingBox.mMinX = this->readReal64();
                        poly.mBoundingBox.mMinY = this->readReal64();
                        poly.mBoundingBox.mMaxX = this->readReal64();
                        poly.mBoundingBox.mMaxY = this->readReal64();
                        poly.mPartCount = this->readInt32();
                        poly.mPointCount = this->readInt32();
                        
                        poly.mPartOffset = partIndex;
                        for (i32_t i = 0; i < poly.mPartCount; i++) {
                            i32_t part = this->readInt32();
                            mShape->mParts.push_back(part);
                            partIndex++;
                        }
                        
                        poly.mPointOffset = pointIndex;
                        for (i32_t i = 0; i < poly.mPointCount; i++) {
                            GrVec2d point;
                            this->readVec2d(point);
                            mShape->mPoints.push_back(point);
                            mShape->addPointToRange(point);
                            pointIndex++;
                        }
                        
                        mShape->mPolys.push_back(poly);
                    }                    
                    break;
            }

            recordIndex++;
            pos = this->pos();
        }
    }
    catch (gr_err_t excValue) {
        if (mode == ReadMode::Read && recordIndex == mShape->mPointCount) {
            // If all points are there when in read mode, mark as succeeded.
            errCode = Gr::SUCCESS;
        }
        else {
            errCode = excValue;
        }
    }
    catch (const std::exception &e) {
        // Todo: Message to app
        errCode = Gr::ERR_STD_EXCEPTION;
        std::cerr << "GrShapeFile::_readAllPolys std::exception: " << e.what() << std::endl; // TODO:!!!!
    }

    
    if (mode == ReadMode::Count && mShape->mPolyCount > 0 && errCode == Gr::SUCCESS) {
        mRecordFilePosTable.reserve(mShape->mPolyCount);
    }

    if (errCode != Gr::SUCCESS) {
        printf("GrShapeFile::_readAllPolys errCode: %d\n", errCode); // TODO: Messaging!
    }

    return errCode;
}



gr_err_t GrShapeFile::callPointActionForAllPoints(void *infoPtr) noexcept {

    gr_err_t errCode = Gr::SUCCESS;

    i32_t recordIndex = 0;

    try {
        Gr::exc(mPointAction == nullptr, ERR_MISSING_ACTION);
        Gr::exc(mShapeType != GrGeoShape::ShapeType::Point, ERR_WRONG_SHAPE_TYPE);

        this->setPos(_mRecordStartPos);

        i64_t pos = _mRecordStartPos;
        i64_t skipN = 0;
        while (pos + skipN < size()) {
            if (skipN > 0) {
                this->skip(skipN);
                skipN = 0;
            }

            setBigEndian();
            
            i32_t recordNumber = this->readInt32();
            i32_t contentLength = this->readInt32();
            
            if (contentLength == 10) {  // Point in shape files consists of 10 words (20 bytes)
                setLittleEndian();
                auto recordShapeType = (GrGeoShape::ShapeType)this->readInt32();
                Gr::exc(recordShapeType != GrGeoShape::ShapeType::Point, ERR_WRONG_SHAPE_TYPE);
                GrVec2d point;
                this->readVec2d(point);
                mPointAction(this, recordIndex, point, infoPtr);
            }
            else {
                skipN = contentLength * 2;
            }

            recordIndex++;
            pos = this->pos();
        }
    }
    catch (gr_err_t excValue) {
        errCode = excValue;
    }
    

    return errCode;
}
