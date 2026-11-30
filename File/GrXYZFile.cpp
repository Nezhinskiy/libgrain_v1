//
//  GrXYZFile.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.11.23.
//

#include "GrXYZFile.h"
#include "GrImage.h"
#include "GrGeo.h"



GrXYZFile::GrXYZFile(const GrString &filePath) noexcept : GrFile(filePath) {
}



GrXYZFile::~GrXYZFile() noexcept {
	
}



/**
 *  @brief Scan an XYZ file.
 *
 *  This function scans an XYZ file to perform the following tasks:
 *  1. Finds the number of lines in the file.
 *  2. Determines the coordinate range and stores it for later use.
 *  3. Computes a hash value for file comparison.
 *
 *  @return Gr::SUCCESS if successful, or an error code otherwise.
 */
gr_err_t GrXYZFile::scan() noexcept {
    
    if (mScanDone) {
        return Gr::SUCCESS;
    }

    gr_err_t result = Gr::SUCCESS;
    
    bool checkX = true;
    bool checkY = true;
    bool hasX1 = false;
    bool hasX2 = false;
    bool hasY1 = false;
    bool hasY2 = false;

    try {
        checkBeforeReading();

        mHash.init();
        mLineCount = 0;

        while (true) {

            readLine(MAX_LINE_LENGTH, mLine);

            if (mLine.length() > 0) {
                
                mHash.update(mLine.dataPtr(), mLine.byteLength());
                
                bool success = mLine.vec3d(mDelimiter, mLastCoordinate);
                Gr::exc(success == false, Gr::ERR_UNEXPECTED_DATA);
                
                if (mLineCount == 0) {
                    mRange = mLastCoordinate;
                }
                else {
                    mRange += mLastCoordinate;
                }
                
                if (checkX == true) {
                    if (hasX1 == false) {
                        mX1 = mLastCoordinate.mX;
                        hasX1 = true;
                    }
                    else if (hasX2 == false) {
                        if (fabs(mLastCoordinate.mX - mX1) > FLT_EPSILON) {
                            mX2 = mLastCoordinate.mX;
                            mStepX = mX2 - mX1;
                            hasX2 = true;
                            checkX = false;
                        }
                    }
                }
                
                if (checkY == true) {
                    if (hasY1 == false) {
                        mY1 = mLastCoordinate.mY;
                        hasY1 = true;
                    }
                    else if (hasY2 == false) {
                        if (fabs(mLastCoordinate.mY - mY1) > FLT_EPSILON) {
                            mY2 = mLastCoordinate.mY;
                            mStepY = mY2 - mY1;
                            hasY2 = true;
                            checkY = false;
                        }
                    }
                }
                
                mLineCount++;
            }
        }
    }
    catch (gr_err_t excValue) {
        if (excValue != Gr::ERR_FILE_EOF && excValue != Gr::SUCCESS) {
            result = excValue;
        }
    }
    catch (const std::exception &e) {
        result = Gr::ERR_STD_EXCEPTION;
    }
    catch (...) {
        result = Gr::ERR_STD_EXCEPTION;
    }
    
    mHash.finalize();

    mScanDone = true;
    mLastErrCode = result;

    return result;
}



/**
 *  @brief Executes a custom function for each line in an XYZ file.
 *
 *  @param action The action function to be executed for each line.
 *  @param infoPtr A pointer to some custom data that the action function can access.
 *  @return Gr::SUCCESS if successful, or an error code otherwise.
 */
gr_err_t GrXYZFile::execActionPerLine(GrXYZFileLineAction action, void *infoPtr) noexcept {
    
    gr_err_t result = Gr::SUCCESS;

    try {
        Gr::exc(action == nullptr, Gr::ERR_NULL_DATA);

        setPos(0);
        mLineCount = 0;

        checkBeforeReading();

        while (true) {

            readLine(MAX_LINE_LENGTH, mLine);
            mLine.trim();

            if (mLine.length() > 0) {

                bool success = mLine.vec3d(mDelimiter, mLastCoordinate);
                Gr::exc(success == false, Gr::ERR_UNEXPECTED_DATA);
                action(this, infoPtr);
                mLineCount++;
            }
        }
    }
    catch (gr_err_t excValue) {
        if (excValue != Gr::ERR_FILE_EOF && excValue != Gr::SUCCESS) {
            result = excValue;
        }
    }
    catch (const std::exception &e) {
        result = Gr::ERR_STD_EXCEPTION;
    }
    catch (...) {
        result = Gr::ERR_OTHER_EXCEPTION;
    }

    mLastErrCode = result;

    return result;
}



/**
 *  @brief Save info about the XYZ file in a new file.
 *
 *  @param filePath Path to the new file.
 *  @return Gr::SUCCESS if successful, or an error code otherwise.
 */
gr_err_t GrXYZFile::saveInfo(const GrString &filePath) noexcept {

    gr_err_t result = Gr::SUCCESS;

    GrFile *file = nullptr;

    try {
        file = new GrFile(filePath);
        Gr::exc(file == nullptr, Gr::ERR_CLASS_INSTANTIATION_FAILED);
        
        file->startWriteAsciiOverwrite();

        file->writeStr("FilePath: ");
        file->writeString(mFilePath);
        file->writeNewLine();

        file->writeStr("LineCount: ");
        file->writeTextInt32(mLineCount);
        file->writeNewLine();

        file->writeStr("Range: ");
        file->writeTextReal64(mRange.mMinX);
        file->writeComma();
        file->writeTextReal64(mRange.mMinY);
        file->writeComma();
        file->writeTextReal64(mRange.mMinZ);
        file->writeComma();
        file->writeTextReal64(mRange.mMaxX);
        file->writeComma();
        file->writeTextReal64(mRange.mMaxY);
        file->writeComma();
        file->writeTextReal64(mRange.mMaxZ);
        file->writeNewLine();

        file->writeStr("StepX, StepY: ");
        file->writeTextReal64(mStepX);
        file->writeComma();
        file->writeTextReal64(mStepY);
        file->writeNewLine();

        file->writeStr("Hash: ");
        file->writeStr(mHash.hexStr());
        file->writeNewLine();
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    
    if (file) {
        file->close();
    }

    return result;
}



void GrXYZFile::_createImageFromXYZFileLineAction(GrXYZFile *file, void *infoPtr) {

    auto xyzFile = (GrXYZFile *)infoPtr;
    
    if (xyzFile != nullptr) {
        auto c = file->lastRelativeCoordinate();
        auto imageAccess = xyzFile->mImageAccess;
        
        auto p = (r32_t *)imageAccess->ptrAt((u32_t)c.mX, imageAccess->height() - 1 - (u32_t)c.mY);
        if (p != nullptr) {
            *p = c.mZ;
        }
    }
}



/**
 *  @brief Create an image representing the heights of an XYZ file as grayscales.
 *
 *  The image could be saved in GeoTIFF file format.
 *
 *  @param filePath The path to the XYZ file, which is the source for the values.
 *  @param srcCrs The source coordinate system.
 *  @param desCrs The destination coordinate system.
 *  @return A pointer to the created image, or nullptr if the image couldn't be created.
 */
GrImage *GrXYZFile::createImageFromXYZFile(const GrString &filePath, const GrString &srcCrs, const GrString &desCrs) noexcept {

    GrXYZFile *xyzFile1 = nullptr;
    GrXYZFile *xyzFile2 = nullptr;
    GrImage *image = nullptr;
    GrGeoProj *proj = nullptr;

    try {

        // Transformation

        if (srcCrs.length() > 0 && desCrs.length() > 0) {
            proj = new GrGeoProj();
            proj->setSrcCrs(srcCrs);
            proj->setDesCrs(desCrs);
            proj->_update();
            Gr::exc(proj->isValid() == false, ERR_INVALID_PROJECTION);
        }


        // First pass, scan

        xyzFile1 = new GrXYZFile(filePath);
        Gr::exc(xyzFile1 == nullptr, Gr::ERR_FILE_NOT_FOUND);
        xyzFile1->startReadAscii();

        xyzFile1->scan();
        GrRangeCubed range = xyzFile1->range();


        // Calculate image size

        if (fabs(range.width() - (i64_t)range.width()) > FLT_EPSILON) {
            Gr::exc(Gr::ERR_SPECIFIC + 1);
        }

        if (fabs(range.height() - (i64_t)range.height()) > FLT_EPSILON) {
            Gr::exc(Gr::ERR_SPECIFIC + 2);
        }

        i64_t imageWidth = (i64_t)range.width() + 1;
        i64_t imageHeight = (i64_t)range.height() + 1;
        Gr::exc(imageWidth < 1, Gr::ERR_SPECIFIC + 3);
        Gr::exc(imageHeight < 1, Gr::ERR_SPECIFIC + 4);
        Gr::exc(imageHeight * imageHeight > 10000 * 10000, Gr::ERR_SPECIFIC + 5);


        xyzFile1->close();


        // Second pass, process.
        xyzFile2 = new GrXYZFile(filePath);
        Gr::exc(xyzFile2 == nullptr, Gr::ERR_FILE_NOT_FOUND);

        xyzFile2->startReadAscii();
        
        // Let the new instance know the allready scanned range.
        xyzFile2->mRange = xyzFile1->mRange;
        xyzFile2->mStepX = xyzFile1->mStepX;
        xyzFile2->mStepY = xyzFile1->mStepY;


        image = GrImage::createLumina((i32_t)imageWidth, (i32_t)imageHeight);
        Gr::exc(image == nullptr, Gr::ERR_SPECIFIC + 6);

        // Mark all pixels as unused.
        image->clear(-100000, 0, 0, 0);
        image->setSampleValueRange(range.mMinZ, range.mMaxZ);

        
        // Add tie points.

        GrVec2d tiePointPos;

        if (proj) {
            proj->transform(GrVec2d(range.mMinX, range.mMaxY), tiePointPos);
            image->addTiePoint(GrVec3d(0, 0, 0), GrVec3d(tiePointPos.mX, tiePointPos.mY, 0));
            
            proj->transform(GrVec2d(range.mMaxX, range.mMaxY), tiePointPos);
            image->addTiePoint(GrVec3d(imageWidth, 0, 0), GrVec3d(tiePointPos.mX, tiePointPos.mY, 0));
            
            proj->transform(GrVec2d(range.mMinX, range.mMinY), tiePointPos);
            image->addTiePoint(GrVec3d(0, imageHeight, 0), GrVec3d(tiePointPos.mX, tiePointPos.mY, 0));
        }
        
        r32_t pixels[4];
        GrImageAccess imageAccess(image, pixels);


        // Let the new instance know where to store image values.
        xyzFile2->mImage = image;
        xyzFile2->mImageAccess = &imageAccess;

        // image->print();
        
        xyzFile2->execActionPerLine(_createImageFromXYZFileLineAction, xyzFile2);

        xyzFile2->close();
    }
    catch (gr_err_t excValue) {
        delete image;
        image = nullptr;
    }
    
    delete xyzFile1;
    delete xyzFile2;
    delete proj;
    
    return image;
}
