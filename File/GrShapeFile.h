//
//  GrShapeFile.h
//  GrLib
//
//  Created by Roald Christesen on 05.07.23.
//

/**
 *  @brief ESRI shape files.
 *
 *  http://shapelib.maptools.org
 */

#ifndef __GrShapeFile_h__
#define __GrShapeFile_h__

#include "Gr.h"
#include "GrFile.h"
#include "GrRect.h"
#include "GrRangeRect.h"
#include "GrGeoShape.h"



class GrGeoProj;
class GrShapeFile;



typedef void (*GrShapeFilePointAction)(GrShapeFile *shapeFile, i32_t index, GrVec2d &point, void *infoPtr);



class GrShapeFile : public GrFile {
    
public:
    enum class ReadMode : i32_t {
        Count = 0,
        Read = 1
    };
    
    enum {
        ERR_WRONG_SHAPE_TYPE = Gr::ERR_SPECIFIC,
        ERR_MISSING_GEO_SHAPE_PTR,
        ERR_MISSING_ACTION
    };
    
    
protected:
    i32_t _mShapeFileCode = 0;
    i32_t _mShapeFileLength = -1;
    i32_t _mShapeFileVersion = -1;
    r64_t _mShapeBoundingBox[8] = { 0.0 };
    
    GrGeoShape::ShapeType mShapeType = GrGeoShape::ShapeType::Undefined;
    GrGeoShape *mShape = nullptr;

    i64_t _mRecordStartPos = -1;
    std::vector<i32_t> mRecordFilePosTable;
    
    GrShapeFilePointAction mPointAction = nullptr;
    
public:
    GrShapeFile(const GrString &filePath);
	~GrShapeFile() noexcept;
    
	virtual const char *className() const noexcept override { return "GrShapeFile"; }

    virtual void print(FILE *stream = stdout) const override;
    
    virtual void start(i32_t flags) override;

    
    void setGeoShape(GrGeoShape *geoShape) noexcept;

    GrGeoShape::ShapeType shapeType() const noexcept { return mShapeType; }
    const char *shapeTypeName() const { return GrGeoShape::shapeTypeName(mShapeType); }

    gr_err_t readAllPoints() noexcept {
        gr_err_t errCode = _readAllPoints(ReadMode::Count);
        if (errCode == Gr::SUCCESS)
            errCode = _readAllPoints(ReadMode::Read);
        return errCode;
    }

    gr_err_t readAllPolys() noexcept {
        gr_err_t errCode = _readAllPolys(ReadMode::Count);
        if (errCode == Gr::SUCCESS)
            errCode = _readAllPolys(ReadMode::Read);
        return errCode;
    }
    
    gr_err_t _readAllPoints(ReadMode mode) noexcept;
    gr_err_t _readAllPolys(ReadMode mode) noexcept;
    
    void setPointAction(GrShapeFilePointAction action) noexcept {
        mPointAction = action;
    }
    
    gr_err_t callPointActionForAllPoints(void *infoPtr = nullptr) noexcept;

};



#endif  /* __GrShapeFile_h__ */
