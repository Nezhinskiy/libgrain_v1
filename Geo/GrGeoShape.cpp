//
//  GrGeoShape.cpp
//  GrLib
//
//  Created by Roald Christesen on 13.09.23.
//

#include "GrGeoShape.h"
#include "GrGeo.h"
#include "GrShapeFile.h"
#include "GrGraphicCompoundPath.h"
#include "GrGraphicContext.h"



GrGeoShape::GrGeoShape() noexcept {
}



GrGeoShape::~GrGeoShape() noexcept {
}



void GrGeoShape::print(FILE *stream) const {
    
    fprintf(stream, "GrGeoShape\n");
    fprintf(stream, "  _mShapeType: %d\n", _mShapeType);
    fprintf(stream, "  _mPointN: %d\n", mPointCount);
    fprintf(stream, "  _mPolyN: %d\n", mPolyCount);
    fprintf(stream, "  _mPartN: %d\n", mPartCount);
    
    fprintf(stream, "  _mShapeBoundingBox\n");
    for (i32_t i = 0; i < 8; i++) {
        fprintf(stream, "    %d: %f\n", i, _mShapeBoundingBox[i]);
    }
}



GrGeoShapePoly *GrGeoShape::polyPtrAtIndex(i32_t index) noexcept {

    return index >= 0 && index < mPolys.size() ? &mPolys[index] : nullptr;
}



gr_err_t GrGeoShape::initWithShapeAndProjection(const GrString &filePath, const GrString &desCrs) noexcept {

    gr_err_t result = Gr::SUCCESS;
    
    GrGeoProj *proj = nullptr;
    
    try {
        GrString prjFilePath = filePath.fileDirPath() + "/" + filePath.fileBaseNameWithoutExtension() + ".prj";
        if (!GrFile::fileExists(prjFilePath))
            Gr::exc(Gr::ERR_FILE_NOT_FOUND);

        GrString shpFilePath = filePath.fileDirPath() + "/" + filePath.fileBaseNameWithoutExtension() + ".shp";
        if (!GrFile::fileExists(shpFilePath))
            Gr::exc(Gr::ERR_FILE_NOT_FOUND);

        gr_err_t errCode = readFromShapeFile(shpFilePath);
        Gr::excOnError(errCode);

        proj = new GrGeoProj();
        Gr::exc(!proj, Gr::ERR_MEM_CANT_ALLOCATE);
        
        errCode = proj->setSrcCrsByFile(prjFilePath);
        Gr::excOnError(errCode);

        proj->setDesCrs(desCrs.utf8());

        if (!project(*proj))
            Gr::exc(Gr::ERR_FATAL);
    }
    catch (gr_err_t excValue) {
        result = excValue;
    }
    
    delete proj;

    return result;
}



gr_err_t GrGeoShape::initFromSetData() noexcept {

    return GrGeoShape::initWithShapeAndProjection(mShapeFilePath, mDesCrs);
}



void GrGeoShape::_projectFunc(GrGeoProj &proj, GrGeoShape *shape, GrVec2d *p) noexcept {

    proj.transform(p);
    shape->addPointToRange(p);
}



void GrGeoShape::_projectWgs84Func(GrGeoProj &proj, GrGeoShape *shape, GrVec2d *p) noexcept {
    
    proj.transform(p);
    GrGeoProj::wgs84ToXY(p);
    shape->addPointToRange(p);
}



bool GrGeoShape::project(GrGeoProj &proj) noexcept {
    
    clearRange();
        
    if (shapeType() == ShapeType::Polygon || shapeType() == ShapeType::PolyLine) {

        for (i32_t polyIndex = 0; polyIndex < mPolyCount; polyIndex++) {

            if (auto poly = polyPtrAtIndex(polyIndex)) {

                i32_t polyPointIndex = 0;
                for (i32_t partIndex = 0; partIndex < poly->mPartCount; partIndex++) {

                    i32_t pointCount = poly->pointCountOfPartAtIndex(partIndex);

                    for (i32_t pointIndex = 0; pointIndex < pointCount; pointIndex++) {

                        auto pointPtr = poly->pointPtrAtIndex(polyPointIndex);
                        _projectFunc(proj, this, pointPtr);

                        if (polyPointIndex == 0) {
                            poly->mBoundingBox.set(*pointPtr);
                        }
                        else {
                            poly->mBoundingBox.add(*pointPtr);
                        }
                        polyPointIndex++;
                    }
                }
            }
        }
    }
    else if (shapeType() == ShapeType::Point) {
        
        for (auto &point : mPoints) {
            _projectFunc(proj, this, &point);
        }
    }
    
    return true;
}



GrRangeRectd GrGeoShape::polyBoundingBox(i32_t index) noexcept {
    
    if (auto poly = polyPtrAtIndex(index)) {
        return poly->mBoundingBox;
    }
    
    return GrRangeRectd(0, 0, 0, 0);
}



void GrGeoShape::buildPolyCompoundPath(GrGraphicContext &gc, i32_t index, const GrRemapRectd &remapRect, GrGraphicCompoundPath &outPath) noexcept {
    
    // TODO: Implement!!!
}



void GrGeoShape::buildPolyGCPath(GrGraphicContext &gc, i32_t index, const GrRemapRectd &remapRect) noexcept {

    if (auto poly = polyPtrAtIndex(index)) {
        
        GrVec2d point;
        
        gc.beginPath();
        for (i32_t partIndex = 0; partIndex < poly->mPartCount; partIndex++) {
            
            i32_t pointCount = poly->pointCountOfPartAtIndex(partIndex);
            for (i32_t pointIndex = 0; pointIndex < pointCount; pointIndex++) {
                
                poly->pointAtIndex(pointIndex + poly->partAtIndex(partIndex), point);
                remapRect.remapVec2(point);
                
                if (pointIndex == 0)
                    gc.moveToPoint(point);
                else
                    gc.lineToPoint(point);
            }
            
            if (closedPathDrawing()) {
                gc.closePath();
            }
        }
    }
}



bool GrGeoShape::pointAtIndex(i32_t index, GrVec2d &outPoint) noexcept {
    
    if (index >= 0 && index < mPoints.size()) {
        outPoint = mPoints[index];
        return true;
    }
    else {
        return false;
    }
}



void GrGeoShape::pointAtIndex(i32_t index, const GrRemapRectd &remapRect, GrVec2d &outPoint) noexcept {
    
    if (index >= 0 && index < mPoints.size()) {
        outPoint = mPoints[index];
        remapRect.remapVec2(outPoint);
    }
}



GrGraphicContext::DrawMode GrGeoShape::usedDrawMode(GrGraphicContext::DrawMode drawMode) const noexcept {
    
    if (drawMode == GrGraphicContext::DrawMode::Undefined) {
        return defaultDrawMode();
    }
    else {
        return drawMode;
    }
}



/**
 *  @brief Prepare the Graphic Context with style of shape.
 *
 *  @param gc The graphic context to prepare.
 */
void GrGeoShape::applyDrawStyle(GrGraphicContext &gc) {

    bool fillFlag = false;
    bool strokeFlag = false;

    GrGraphicContext::DrawMode drawMode = usedDrawMode(mDrawMode);
    
    switch (drawMode) {
        case GrGraphicContext::DrawMode::Undefined:
        case GrGraphicContext::DrawMode::Fill:
            fillFlag = true;
            break;

        case GrGraphicContext::DrawMode::Stroke:
            strokeFlag = true;
            break;

        case GrGraphicContext::DrawMode::FillStroke:
        case GrGraphicContext::DrawMode::StrokeFill:
            fillFlag = true;
            strokeFlag = true;
            break;
    }
    
    if (fillFlag) {
        gc.setFillColor(mFillColor);
    }

    if (strokeFlag) {
        gc.setStrokeColor(mStrokeColor);
        gc.setStrokeWidth(mStrokeWidth);
        gc.setStrokeJoinStyle(mStrokeJoinStyle);
        gc.setStrokeCapStyle(mStrokeCapStyle);
    }
}



void GrGeoShape::drawAll(GrGraphicContext &gc, const GrRemapRectd &remapRect, GrGraphicContext::DrawMode drawMode) noexcept {

    if (shouldDrawAsPoints()) {

        for (i32_t pointIndex = 0; pointIndex < mPoints.size(); pointIndex++) {
            GrVec2d point;
            pointAtIndex(pointIndex, point);
            remapRect.remapVec2(point);
            gc.fillCircle(point, mPointRadius);
        }
    }
    else {
        for (i32_t i = 0; i < polyCount(); i++) {
            drawPoly(gc, i, remapRect, drawMode);
        }
    }
}



/**
 *  @brief Draw a single polygon from shape with remapped point coordinates.
 *
 *  @param gc The graphic context to draw in.
 *  @param index The index of the polygon to draw.
 *  @param remapRect The information about remapping.
 *  @param drawMode The draw mode.
 */
void GrGeoShape::drawPoly(GrGraphicContext &gc, i32_t index, const GrRemapRectd &remapRect, GrGraphicContext::DrawMode drawMode) noexcept {

    if (auto poly = polyPtrAtIndex(index)) {

        buildPolyGCPath(gc, index, remapRect);


        if (drawMode != GrGraphicContext::DrawMode::Undefined) {
            drawMode = usedDrawMode(drawMode);
        }
        else {
            drawMode = usedDrawMode(mDrawMode);
        }

        switch (drawMode) {
                
            case GrGraphicContext::DrawMode::Undefined:
            case GrGraphicContext::DrawMode::Fill:
                gc.fillPath();
                break;

            case GrGraphicContext::DrawMode::Stroke:
                gc.strokePath();
                break;

            case GrGraphicContext::DrawMode::FillStroke:
                gc.drawPath();
                break;

            case GrGraphicContext::DrawMode::StrokeFill:
                gc.strokePath();
                buildPolyGCPath(gc, index, remapRect);  // TODO: Check, is it correct to call buildPolyGCPath again?
                gc.fillPath();
                break;
        }
    }
}



void GrGeoShape::drawPolys(GrGraphicContext &gc, i32_t startIndex, i32_t endIndex, const GrRemapRectd &remapRect, GrGraphicContext::DrawMode drawMode) noexcept {

    if (startIndex < 0)
        startIndex = 0;
    
    i32_t lastIndex = polyCount() - 1;
    if (endIndex > lastIndex)
        endIndex = lastIndex;
    
    for (i32_t i = startIndex; i < endIndex; i++) {
        drawPoly(gc, i, remapRect, drawMode);
    }
}



void GrGeoShape::drawPolys(GrGraphicContext &gc, const GrRemapRectd &remapRect, GrGraphicContext::DrawMode drawMode) noexcept {
    
    for (i32_t i = 0; i < polyCount(); i++) {
        drawPoly(gc, i, remapRect, drawMode);
    }
}



gr_err_t GrGeoShape::readFromShapeFile(const GrString &filePath) noexcept {
    
    gr_err_t result = Gr::SUCCESS;

    
    GrShapeFile *shapeFile = nullptr;
    
    try {
        shapeFile = new GrShapeFile(filePath);
        Gr::exc(shapeFile == nullptr, Gr::ERR_MEM_CANT_ALLOCATE);
        
        shapeFile->startRead();        
        shapeFile->setGeoShape(this);   // Tell the file where it should put the geometry data.

        clearRange();

        switch (shapeFile->shapeType()) {
            case GrGeoShape::ShapeType::Point:
                {
                    gr_err_t errCode = shapeFile->readAllPoints();
                    Gr::exc(errCode, errCode);
                }
                break;

            case GrGeoShape::ShapeType::PolyLine:
            case GrGeoShape::ShapeType::Polygon:
                {
                    gr_err_t errCode = shapeFile->readAllPolys();
                    Gr::exc(errCode, errCode);
                }
                break;

            // Todo: Handle Multiline, Multipolygon...

            default:
                // Todo: Manage errors
                Gr::exc(Gr::ERR_SPECIFIC);
        }
        
    }
    catch (gr_err_t excValue) {
        // Todo: Manage errors
        result = excValue;
    }
    
    delete shapeFile;
    
    return result;
}



gr_err_t GrGeoShape::setParam(const GrString &name, const GrString &value) noexcept {

    if (name == "path") {
        setFileToLoad(value);
    }
    else if (name == "epsg") {
        setEPSG(value);
    }
    else if (name == "draw-mode") {
        if (value == "fill") {
            setDrawMode(GrGraphicContext::DrawMode::Fill);
        }
        else if (value == "stroke") {
            setDrawMode(GrGraphicContext::DrawMode::Stroke);
        }
        else if (value == "fill-stroke") {
            setDrawMode(GrGraphicContext::DrawMode::FillStroke);
        }
        else if (value == "stroke-fill") {
            setDrawMode(GrGraphicContext::DrawMode::StrokeFill);
        }
        else {
            return Gr::ERR_PARAM_UNKNOWN_VALUE;
        }
    }
    else if (name == "fill-color") {
        mFillColor.setByCSV(value.utf8());
        mFillColor.print();
    }
    else if (name == "fill-color-bytes") {
        mFillColor.setByCSV(value.utf8(), 255);
        mFillColor.print();
    }
    else if (name == "stroke-color") {
        mStrokeColor.setByCSV(value.utf8());
        mStrokeColor.print();
    }
    else if (name == "stroke-color-bytes") {
        mStrokeColor.setByCSV(value.utf8(), 255);
        mStrokeColor.print();
    }
    else if (name == "stroke-width") {
        setStrokeWidth(value.real32()); // TODO: Check format!
    }
    else if (name == "point-radius") {
        setPointRadius(value.real32()); // TODO: Check format!
    }
    else {
        return Gr::ERR_PARAM_UNKNOWN_PARAMETER;
    }
    
    return Gr::SUCCESS;
}
