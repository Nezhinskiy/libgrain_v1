//
//  GrGeoShape.hpp
//  GrLib
//
//  Created by Roald Christesen on 13.09.23.
//

// http://switchfromshapefile.org/#geopackage

#ifndef __GrGeoShape_h__
#define __GrGeoShape_h__

#include "Gr.h"
#include "GrRefOb.h"
#include "GrFile.h"
#include "GrRect.h"
#include "GrRangeRect.h"
#include "GrGraphicContext.h"
#include "GrGraphicCompoundPath.h"



class GrGeoProj;
class GrGeoShapePoly;



class GrGeoShape : public GrRefOb {
    
    friend class GrShapeFile;
    friend class GrGeoShapePoly;
    
public:
    enum class ShapeType : i32_t {
        Undefined = -1,
        Null = 0,
        Point = 1,
        PolyLine = 3,
        Polygon = 5,
        MultiPoint = 8,
        PointZ = 11,
        PolyLineZ = 13,
        PolygonZ = 15,
        MultiPointZ = 18,
        PointM = 21,
        PolyLineM = 23,
        PolygonM = 25,
        MultiPointM = 28,
        MultiPatch = 31
    };
    
    enum {
        ERR_WRONG_SHAPE_TYPE = Gr::ERR_SPECIFIC
    };
    
    
protected:
    GrString mShapeFilePath;    //!< File path.
    GrString mDesCrs;           //!< Destination coordinate system, ie. EPSG:4236.

    ShapeType _mShapeType = ShapeType::Undefined;
    r64_t _mShapeBoundingBox[8] = { 0.0 };
    i64_t _mRecordStartPos = -1;
    
    i32_t mPointCount = 0;
    i32_t mPartCount = 0;
    i32_t mPolyCount = 0;
    
    std::vector<GrVec2d> mPoints;
    std::vector<i32_t> mParts;
    std::vector<GrGeoShapePoly> mPolys;
    
    bool _mClosedPathDrawing = false;
    
    GrRangeRectd _mRange;
    
    GrRGBA mFillColor;
    GrRGBA mStrokeColor;
    GrGraphicContext::DrawMode mDrawMode = GrGraphicContext::DrawMode::Undefined;
    r64_t mStrokeWidth = 1.0;
    r64_t mPointRadius = 1.0;
    GrStrokeJoinStyle mStrokeJoinStyle = GrStrokeJoinStyle::Bevel;
    GrStrokeCapStyle mStrokeCapStyle = GrStrokeCapStyle::Square;
    
    r64_t mPointTolerance = 0.000001;
    
public:
    GrGeoShape() noexcept;
    ~GrGeoShape() noexcept;
    
    virtual const char *className() const noexcept override { return "GrGeoShape"; }
    
    virtual void print(FILE *stream = stdout) const override;
    

    GrString fileToLoad() const noexcept { return mShapeFilePath; }
    GrString desCrs() const noexcept { return mDesCrs; }
    
    bool isPointType() const noexcept { return _mShapeType == ShapeType::Point; }
    bool isPolyLine() const noexcept { return _mShapeType == ShapeType::PolyLine; }
    bool isPolygonType() const noexcept { return _mShapeType == ShapeType::Polygon; }
    
    i32_t pointCount() const noexcept { return mPointCount; }
    i32_t partCount() const noexcept { return mPartCount; }
    i32_t polyCount() const noexcept { return mPolyCount; }
    
    void setFileToLoad(const GrString &filePath) noexcept {
        mShapeFilePath = filePath;
        mShapeFilePath.removeStringDoubleQuotes();
    }
    
    void setDesCrs(const GrString &desCrs) noexcept {
        mDesCrs = desCrs;
    }

    void setEPSG(const GrString &epsg) noexcept {
        mDesCrs = "EPSG:";
        mDesCrs += epsg;
    }

    void setShapeType(ShapeType shapeType) noexcept {
        _mShapeType = shapeType;
        updateClosedPathDrawing();
    }
    
    ShapeType shapeType() const noexcept { return _mShapeType; }
    
    GrVec2d *pointPtrAtIndex(i32_t index) noexcept {
        return index >= 0 && index < mPoints.size() ? &mPoints[index] : nullptr;
    }
    
    
    GrGeoShapePoly *polyPtrAtIndex(i32_t index) noexcept;
    
    gr_err_t initWithShapeAndProjection(const GrString &filePath, const GrString &desCrs) noexcept;
    gr_err_t initFromSetData() noexcept;
    
    
    bool shouldDrawAsLines() const noexcept {
        switch (_mShapeType) {
            case ShapeType::PolyLine:
            case ShapeType::PolyLineZ:
            case ShapeType::PolyLineM:
                return true;
            default:
                return false;
        }
    }
    
    bool shouldDrawAsPoints() const noexcept {
        switch (_mShapeType) {
            case ShapeType::Point:
            case ShapeType::MultiPoint:
            case ShapeType::PointZ:
            case ShapeType::PointM:
            case ShapeType::MultiPointM:
                return true;
            default:
                return false;
        }
    }
    
    GrGraphicContext::DrawMode defaultDrawMode() const noexcept {
        if (shouldDrawAsLines()) {
            return GrGraphicContext::DrawMode::Stroke;
        }
        else {
            return GrGraphicContext::DrawMode::Fill;
        }
    }
    
    GrGraphicContext::DrawMode drawMode() const noexcept { return mDrawMode; }
    GrRGBA fillColor(const GrRGBA &color) const noexcept { return mFillColor; }
    GrRGBA strokeColor(const GrRGBA &color) const noexcept { return mStrokeColor; }
    r64_t strokeWidth() const noexcept { return mStrokeWidth; }
    r64_t pointRadius() const noexcept { return mPointRadius; }
    GrStrokeJoinStyle strokeJoinStyle() const noexcept { return mStrokeJoinStyle; }
    GrStrokeCapStyle strokeCapStyle() const noexcept { return mStrokeCapStyle; }
    
    
    void setDrawMode(GrGraphicContext::DrawMode drawMode) { mDrawMode = drawMode; }
    void setDrawModeFill() { mDrawMode = GrGraphicContext::DrawMode::Fill; }
    void setDrawModeStroke() { mDrawMode = GrGraphicContext::DrawMode::Stroke; }
    void setDrawModeFillStroke() { mDrawMode = GrGraphicContext::DrawMode::FillStroke; }
    void setDrawModeStrokeFill() { mDrawMode = GrGraphicContext::DrawMode::StrokeFill; }
    void setFillColor(const GrRGB &color) noexcept { mFillColor = GrRGBA(color, 1.0f); }
    void setStrokeColor(const GrRGB &color) noexcept { mStrokeColor = GrRGBA(color, 1.0f); }
    void setFillColor(const GrRGBA &color) noexcept { mFillColor = color; }
    void setStrokeColor(const GrRGBA &color) noexcept { mStrokeColor = color; }
    void setStrokeWidth(r64_t width) noexcept { mStrokeWidth = width; }
    void setPointRadius(r64_t radius) noexcept { mPointRadius = radius; }
    void setStrokeJoinStyle(GrStrokeJoinStyle joinStyle) noexcept { mStrokeJoinStyle = joinStyle; }
    void setStrokeCapStyle(GrStrokeCapStyle capStyle) noexcept { mStrokeCapStyle = capStyle; }
    
    
    const char *shapeTypeName() const { return shapeTypeName(_mShapeType); }
    
    static const char *shapeTypeName(ShapeType shapeType) noexcept {
        switch (shapeType) {
            case ShapeType::Null: return "Null Shape";
            case ShapeType::Point: return "Point";
            case ShapeType::PolyLine: return "PolyLine";
            case ShapeType::Polygon: return "Polygon";
            case ShapeType::MultiPoint: return "MultiPoint";
            case ShapeType::PointZ: return "PointZ";
            case ShapeType::PolyLineZ: return "PolyLineZ";
            case ShapeType::PolygonZ: return "PolygonZ";
            case ShapeType::MultiPointZ: return "MultiPointZ";
            case ShapeType::PointM: return "PointM";
            case ShapeType::PolyLineM: return "PolyLineM";
            case ShapeType::PolygonM: return "PolygonM";
            case ShapeType::MultiPointM: return "MultiPointM";
            case ShapeType::MultiPatch: return "MultiPatch";
            default: return "Undefined";
        }
    }
    
    void updateClosedPathDrawing() noexcept {
        switch (_mShapeType) {
            case ShapeType::Polygon:
            case ShapeType::PolygonZ:
            case ShapeType::PolygonM:
                _mClosedPathDrawing = true;
                break;
            default:
                _mClosedPathDrawing = false;
        }
    }
    
    bool closedPathDrawing() const noexcept { return _mClosedPathDrawing; }
    
    static void _projectFunc(GrGeoProj &proj, GrGeoShape *shape, GrVec2d *p) noexcept;
    static void _projectWgs84Func(GrGeoProj &proj, GrGeoShape *shape, GrVec2d *p) noexcept;
    
    bool project(GrGeoProj &proj) noexcept;
    bool project(GrGeoProj *proj) noexcept { return proj != nullptr ? project(*proj) : false; }
    
    GrRangeRectd range() const noexcept { return _mRange; }
    void clearRange() noexcept { _mRange.set(100000000.0, -100000000.0, 100000000.0, -100000000.0); }
    bool addPointToRange(GrVec2d *point) noexcept { return point ? _mRange.add(point) : false; }
    bool addPointToRange(GrVec2d &point) noexcept { return addPointToRange(&point); }
    
    
    GrRangeRectd polyBoundingBox(i32_t index) noexcept;
    
    void buildPolyCompoundPath(GrGraphicContext &gc, i32_t index, const GrRemapRectd &remapRect, GrGraphicCompoundPath &outPath) noexcept;
    void buildPolyGCPath(GrGraphicContext &gc, i32_t index, const GrRemapRectd &remapRect) noexcept;
    
    
    bool pointAtIndex(i32_t index, GrVec2d &outPoint) noexcept;
    void pointAtIndex(i32_t index, const GrRemapRectd &remapRect, GrVec2d &outPoint) noexcept;
    
    GrGraphicContext::DrawMode usedDrawMode(GrGraphicContext::DrawMode drawMode) const noexcept;
    void applyDrawStyle(GrGraphicContext &gc);
    
    void drawAll(GrGraphicContext &gc, const GrRemapRectd &remapRect, GrGraphicContext::DrawMode drawMode = GrGraphicContext::DrawMode::Undefined) noexcept;
    
    void drawPoly(GrGraphicContext &gc, i32_t index, const GrRemapRectd &remapRect, GrGraphicContext::DrawMode drawMode = GrGraphicContext::DrawMode::Undefined) noexcept;
    void drawPolys(GrGraphicContext &gc, i32_t startIndex, i32_t endIndex, const GrRemapRectd &remapRect, GrGraphicContext::DrawMode drawMode = GrGraphicContext::DrawMode::Undefined) noexcept;
    void drawPolys(GrGraphicContext &gc, const GrRemapRectd &remapRect, GrGraphicContext::DrawMode drawMode = GrGraphicContext::DrawMode::Undefined) noexcept;
    
    
    gr_err_t readFromShapeFile(const GrString &filePath) noexcept;
    
    
    // Implementation of methods for parameter handling
    
    virtual gr_err_t setParam(const GrString &name, const GrString &value) noexcept override;
};



class GrGeoShapePoly {
    
public:
    GrGeoShape *mShape = nullptr;
    i32_t mRecordNumber;
    i32_t mContentLength;
    GrGeoShape::ShapeType mShapeType;
    GrRangeRectd mBoundingBox;
    i32_t mPartOffset = 0;
    i32_t mPartCount = 0;
    i32_t mPointOffset = 0;
    i32_t mPointCount = 0;


    GrGeoShapePoly() {}

    // Copy constructor
    GrGeoShapePoly(const GrGeoShapePoly &poly) { _copyFrom(poly); }
    
    // Copy assignment operator
    GrGeoShapePoly &operator = (const GrGeoShapePoly &poly) {
        if (this != &poly) {
            _copyFrom(poly);
        }
        return *this;
    }
    
    // Move constructor
    GrGeoShapePoly(GrGeoShapePoly &&poly) noexcept { _moveFrom(std::move(poly)); }

    // Move assignment operator
    GrGeoShapePoly &operator = (GrGeoShapePoly &&poly) noexcept {
        if (this != &poly) {
            _moveFrom(std::move(poly));
        }
        return *this;
    }
    
    void _copyFrom(const GrGeoShapePoly &poly) {
        mShape = poly.mShape;
        mRecordNumber = poly.mRecordNumber;
        mContentLength = poly.mContentLength;
        mShapeType = poly.mShapeType;
        mBoundingBox = poly.mBoundingBox;
        mPartOffset = poly.mPartOffset;
        mPartCount = poly.mPartCount;
        mPointOffset = poly.mPointOffset;
        mPointCount = poly.mPointCount;

    }

    // Helper function for move semantics
    void _moveFrom(GrGeoShapePoly &&poly) {
        mShape = poly.mShape;
        mRecordNumber = poly.mRecordNumber;
        mContentLength = poly.mContentLength;
        mShapeType = poly.mShapeType;
        mBoundingBox = std::move(poly.mBoundingBox);
        mPartOffset = poly.mPartOffset;
        mPartCount = poly.mPartCount;
        mPointOffset = poly.mPointOffset;
        mPointCount = poly.mPointCount;

        // Reset the source object
        // You may not need to reset all members; it depends on your design.
        poly.mShape = nullptr;
        poly.mRecordNumber = 0;
        poly.mContentLength = 0;
        poly.mShapeType = GrGeoShape::ShapeType::Undefined;
    }

    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrGeoShapePoly();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }

    void print(FILE *stream = stdout) const {
        fprintf(stream, "GrGeoShapePoly\n");
        fprintf(stream, "  mShape: %ld\n", (long)mShape);
        fprintf(stream, "  mRecordNumber: %d\n", mRecordNumber);
        fprintf(stream, "  mContentLength: %d\n", mContentLength);
        fprintf(stream, "  mShapeType: %d\n", mShapeType);
        fprintf(stream, "  mBoundingBox: %f, %f, %f, %f\n", mBoundingBox.mMinX, mBoundingBox.mMaxX, mBoundingBox.mMinY, mBoundingBox.mMaxY);
        fprintf(stream, "  mPartOffset: %d\n", mPartOffset);
        fprintf(stream, "  mPartCount: %d\n", mPartCount);
        fprintf(stream, "  mPointOffset: %d\n", mPointOffset);
        fprintf(stream, "  mPointCount: %d\n", mPointCount);
    }
    
    
    bool isPartIndex(i32_t index) noexcept { return index >= 0 && index < mPartCount; }
    bool isPointIndex(i32_t index) noexcept { return index >= 0 && index < mPointCount; }

    i32_t partAtIndex(i32_t index) noexcept {
        return isPartIndex(index) ? mShape->mParts[mPartOffset + index] : 0;
    }

    bool pointAtIndex(i32_t index, GrVec2d &outPoint) noexcept {
        if (isPointIndex(index)) {
            outPoint = mShape->mPoints[mPointOffset + index];
            return true;
        }
        else {
            return false;
        }
    }

    GrVec2d *pointPtrAtIndex(i32_t index) noexcept {
        if (isPointIndex(index)) {
            return &mShape->mPoints[mPointOffset + index];
        }
        else {
            return nullptr;
        }
    }

    
    i32_t pointCountOfPartAtIndex(i32_t index) noexcept {
        if (!isPartIndex(index)) {
            return 0;
        }
        if (index == mPartCount - 1) {
            return mPointCount - mShape->mParts[mPartOffset + index];
        }
        else {
            return mShape->mParts[mPartOffset + index + 1] - mShape->mParts[mPartOffset + index];
        }
    }
};


#endif  /* __GrGeoShape_h__ */
