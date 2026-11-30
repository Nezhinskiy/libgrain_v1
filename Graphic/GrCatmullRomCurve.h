//
//  GrCatmullRomCurve.h
//  GrLib
//
//  Created by Roald Christesen on 30.07.23.
//

/**
 *  @brief Centripetal Catmull–Rom spline curve.
 */

//  TODO: Check!

#ifndef __GrCatmullRomCurve_h__
#define __GrCatmullRomCurve_h__



#include "Gr.h"
#include "GrVec2.h"



class GrCatmullRomCurve {
    
protected:
    std::vector<GrVec2d> mPoints;
    i32_t mPointCount = 0;
    i32_t mSegmentCount = 0;
    i32_t mMaxSegmentIndex = 0;
    r32_t mAlpha = 0.5;
    
public:
    GrCatmullRomCurve(i32_t pointCount) noexcept;
    ~GrCatmullRomCurve() noexcept;
    
    gr_err_t addPoint(const GrVec2d &point) noexcept;
    void extend() noexcept; 
    
    GrVec2d pointAtIndex(i32_t index) noexcept;
    i32_t pointCount() noexcept { return mPointCount; }
    i32_t segmentCount() noexcept { return GR_MAX(mSegmentCount, 0); }
    
    r32_t alpha() noexcept { return mAlpha; }
    void setAlpha(r32_t alpha) noexcept { mAlpha = alpha; }

    r64_t _getT(r64_t t, r32_t alpha, const GrVec2d &p0, const GrVec2d &p1) const noexcept;
    void _getPoint(const GrVec2d &p0, const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3, r64_t t, r32_t alpha, GrVec2d &outPoint) const noexcept;
    void _getPoint(i32_t segmentIndex, r64_t t, r32_t alpha, GrVec2d &outPoint) const noexcept;

    void pointOnCurve(r64_t t, GrVec2d &outPoint) const noexcept;
};



#endif  /* __GrCatmullRomCurve_h__ */
