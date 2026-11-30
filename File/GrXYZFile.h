//
//  GrXYZFile.hpp
//  GrLib
//
//  Created by Roald Christesen on 17.11.23.
//

// Digital Elevation Model DEM (Digitales Gelände Modell DGM)
// https://en.wikipedia.org/wiki/Digital_elevation_model
// https://pro.arcgis.com/en/pro-app/latest/tool-reference/3d-analyst/ascii-3d-to-feature-class.htm


#ifndef __GrXYZFile_h__
#define __GrXYZFile_h__

#include "Gr.h"
#include "GrFile.h"
#include "GrRangeCube.h"
#include "GrSHA256.h"



class GrXYZFile;
class GrImage;
class GrImageAccess;



typedef void (*GrXYZFileLineAction)(GrXYZFile *file, void *infoPtr);



class GrXYZFile : public GrFile {
    
public:
    enum {
        ERR_INVALID_PROJECTION = Gr::ERR_SPECIFIC,

        MAX_LINE_LENGTH = 1000
    };
    
protected:
    GrString mDelimiter = " ";      //!< Delimiter to use. Default is a space character.
    i32_t mLineCount = 0;           //!< Number of lines in file.
    GrString mLine;                 //!< Buffer for line reading.
    GrVec3d mLastCoordinate;        //!< Buffer for coordinate reading.
    GrRangeCubed mRange;            //!< XYZ range, valid after calling the scan method.
    r64_t mX1, mX2, mY1, mY2;       //!< First two values in x and y direction.
    r64_t mStepX = -1.0;            //!< Horizontal step size of first two values in x direction.
    r64_t mStepY = -1.0;            //!< Vertical step size of first two values in y direction.
    GrSHA256 mHash;                 //!< Hash code, valid after calling the scan method.
    bool mScanDone = false;         //!< Signas, that scan is allready done.
    gr_err_t mLastErrCode = Gr::SUCCESS;    //!< Code of the last error occured.
    GrImage *mImage = nullptr;      //!< Pointer to image for creating images from XYZ file.
    GrImageAccess *mImageAccess = nullptr;
    
public:
    GrXYZFile(const GrString &filePath) noexcept;
    ~GrXYZFile() noexcept;
    
    virtual const char *className() const noexcept override { return "GrXYZFile"; }
    
    virtual void print(FILE *stream = stdout) const override {
        
        fprintf(stream, "GrXYZFile\n");
        fprintf(stream, "  mDelimiter: \"%s\"\n", mDelimiter.utf8());
        fprintf(stream, "  mLineCount: %d\n", mLineCount);
        fprintf(stream, "  mRange: %f, %f, %f - %f, %f, %f\n", mRange.mMinX, mRange.mMinY, mRange.mMinZ, mRange.mMaxX, mRange.mMaxY, mRange.mMaxZ);
        fprintf(stream, "  mStepX: %f, mStepY: %f\n", mStepX, mStepY);
        fprintf(stream, "  mScanDone: %d\n", mScanDone);
        fprintf(stream, "  mLastErrCode: %d ... %s\n", mLastErrCode, Gr::errToStr(mLastErrCode));
        fprintf(stream, "  mImage: %ld\n", (long)mImage);
        fprintf(stream, "  mImageAccess: %ld\n", (long)mImageAccess);
    }

    
    gr_err_t scan() noexcept;
    gr_err_t execActionPerLine(GrXYZFileLineAction action, void *infoPtr) noexcept;

    gr_err_t saveInfo(const GrString &filePath) noexcept;

    i32_t lineCount() const noexcept { return mLineCount; }
    i32_t currentLineIndex() const noexcept { return mLineCount; }

    GrVec3d lastCoordinate() const noexcept { return mLastCoordinate; }
    GrVec3d lastRelativeCoordinate() const noexcept {
        return GrVec3d(mLastCoordinate.mX - mRange.mMinX, mLastCoordinate.mY - mRange.mMinY, mLastCoordinate.mZ);
    }

    GrRangeCubed range() const noexcept { return mRange; }
    const char *hashHexStr() noexcept { return mHash.hexStr(); }

    static void _createImageFromXYZFileLineAction(GrXYZFile *file, void *infoPtr);
    static GrImage *createImageFromXYZFile(const GrString &filePath, const GrString &srcCrs, const GrString &desCrs) noexcept;
};



#endif  /* __GrXYZFile_h__ */
