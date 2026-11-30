//
//  GrBezier.h
//  GrLib
//
//  Created by Roald Christesen on 07.11.13.
//

// See also: https://pomax.github.io/bezierinfo/

#ifndef __GrBezier_h__
#define __GrBezier_h__

#include "Gr.h"
#include "GrVec2.h"
#include "GrRect.h"



class GrViewport;
class GrBezierValueCurvePoint;
class GrGraphicContext;



class GrBezier {
    
public:
    enum class SegmentMode {
        SCurve = 0,
        NegativeSCurve = 1,
        SlopeRight = 2,
        SlopeLeft = 3
    };
    
    enum class PointType {
        Undefined = -1,
        Linear = 0,
        Corner,
        Smooth1,
        Smooth2,
        Right,
        Left
    };
    
public:
    GrVec2d mPoints[4] = { { 0.0, 0.0 }, { 0.0, 0.0 }, { 0.0, 0.0 }, { 0.0, 0.0 } };
    
public:
    GrBezier() noexcept {}
    GrBezier(r64_t x1, r64_t y1, r64_t x2, r64_t y2, r64_t x3, r64_t y3, r64_t x4, r64_t y4) noexcept;
    GrBezier(const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3, const GrVec2d &p4) noexcept;
    GrBezier(const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3) noexcept;
    GrBezier(const GrVec2d *points) noexcept;
    GrBezier(const GrBezierValueCurvePoint &p1, const GrBezierValueCurvePoint &p2) noexcept;
    
    ~GrBezier() noexcept {}
    
    virtual void print(FILE *stream = stdout) const {
        fprintf(stream, "GrBezier\n");
        fprintf(stream, "  %f, %f\n", mPoints[0].mX, mPoints[0].mY);
        fprintf(stream, "  %f, %f\n", mPoints[1].mX, mPoints[1].mY);
        fprintf(stream, "  %f, %f\n", mPoints[2].mX, mPoints[2].mY);
        fprintf(stream, "  %f, %f\n", mPoints[3].mX, mPoints[3].mY);
    }

    
    void set(const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3, const GrVec2d &p4) noexcept;
    void setQuadratic(const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3) noexcept;
    void set(r64_t x1, r64_t y1, r64_t x2, r64_t y2, r64_t x3, r64_t y3, r64_t x4, r64_t y4) noexcept;
    void setHorizontalSegment(SegmentMode mode, r64_t x1, r64_t y1, r64_t x2, r64_t y2, r64_t smooth) noexcept;
    void setPoint(i32_t index, GrVec2d &p) noexcept;
    
    GrVec2d pointAtIndex(i32_t index) const noexcept;
    r64_t approximatedCurveLength(i32_t resolution = 100) const noexcept;
    
    r64_t hit(const GrVec2d &pos, r64_t radius = 6.0) const noexcept;
    bool hitBounds(const GrVec2d &pos, r64_t radius = 6.0) const noexcept;
    
    GrVec2d sample(r64_t t) const noexcept;
    bool split(r64_t t, GrBezier &out1, GrBezier &out2) const noexcept;
    bool truncate(r64_t tStart, r64_t tEnd, GrBezier &outBezier) const noexcept;
    
    void buildVec2LUT(GrVec2d *lut, i32_t resolution) const noexcept;
    
    
    void toViewport(const GrViewport &viewport) noexcept;
    void fromViewport(const GrViewport &viewport) noexcept;

    static r64_t _bounds_f(r64_t t, r64_t p0, r64_t p1, r64_t p2, r64_t p3);
    const GrRectd bounds() const noexcept;
    
    
    void stroke(GrGraphicContext &gc) const noexcept;
    
};



#endif  /* __GrBezier_h__ */
