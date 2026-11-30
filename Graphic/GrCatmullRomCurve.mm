//
//  GrCatmullRomCurve.mm
//  GrLib
//
//  Created by Roald Christesen on 30.07.23.
//

// TODO: Check!

#include "GrCatmullRomCurve.h"
#include "GrVec2.h"



GrCatmullRomCurve::GrCatmullRomCurve(i32_t pointCount) noexcept {

    mPoints.reserve(GR_MAX(pointCount, 4));
}



GrCatmullRomCurve::~GrCatmullRomCurve()  noexcept {
}



gr_err_t GrCatmullRomCurve::addPoint(const GrVec2d &point) noexcept {
    
    mPoints.push_back(point);
    mPointCount++;
    mSegmentCount = mPointCount - 3;
    mMaxSegmentIndex = mSegmentCount - 1;
    return Gr::SUCCESS;

    // TODO:catsch push_back exception
}



void GrCatmullRomCurve::extend() noexcept {
    
    auto a = &mPoints[0];
    auto b = &mPoints[1];
    auto c = &mPoints[2];
    *a = *b + (*b - *c);

    i32_t lastIndex = (i32_t)mPoints.size() - 1;
    a = &mPoints[lastIndex];
    b = &mPoints[lastIndex - 1];
    c = &mPoints[lastIndex - 2];
    *a = *b + (*b - *c);
}



GrVec2d GrCatmullRomCurve::pointAtIndex(i32_t index) noexcept {

    return (index >= 0 && index < mPointCount) ? mPoints[index] : GrVec2d();
}



r64_t GrCatmullRomCurve::_getT(r64_t t, r32_t alpha, const GrVec2d &p0, const GrVec2d &p1) const noexcept {

    auto d  = p1 - p0;
    r64_t a = d.dot(d);
    r64_t b = std::pow(a, alpha * 0.5);
    return (b + t);
}



void GrCatmullRomCurve::_getPoint(const GrVec2d &p0, const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3, r64_t t, r32_t alpha, GrVec2d &outPoint) const noexcept {

    r64_t t0 = 0.0;
    r64_t t1 = _getT(t0, alpha, p0, p1);
    r64_t t2 = _getT(t1, alpha, p1, p2);
    r64_t t3 = _getT(t2, alpha, p2, p3);
    t = Gr::lerp(t1, t2, t);
    GrVec2d pa1 = p0  * ((t1 - t) / (t1 - t0)) + p1  * ((t - t0) / (t1 - t0));
    GrVec2d pa2 = p1  * ((t2 - t) / (t2 - t1)) + p1  * ((t - t1) / (t2 - t1));
    GrVec2d pa3 = p2  * ((t3 - t) / (t3 - t2)) + p3  * ((t - t2) / (t3 - t2));
    GrVec2d pb1 = pa1 * ((t2 - t) / (t2 - t0)) + pa2 * ((t - t0) / (t2 - t0));
    GrVec2d pb2 = pa2 * ((t3 - t) / (t3 - t1)) + pa3 * ((t - t1) / (t3 - t1));
    outPoint = pb1 * ((t2 - t) / (t2 - t1)) + pb2 * ((t - t1) / (t2 - t1));
}



void GrCatmullRomCurve::_getPoint(i32_t segmentIndex, r64_t t, r32_t alpha, GrVec2d &outPoint) const noexcept {

    auto p = &mPoints[segmentIndex];

    r64_t t0 = 0.0;
    r64_t t1 = _getT(t0, alpha, p[0], p[1]);
    r64_t t2 = _getT(t1, alpha, p[1], p[2]);
    r64_t t3 = _getT(t2, alpha, p[2], p[3]);
    t = Gr::lerp(t1, t2, t);
    
    r64_t td_1_0 = t1 - t0;
    r64_t td_2_1 = t2 - t1;
    r64_t td_3_2 = t3 - t2;
    r64_t td_2_0 = t2 - t0;
    r64_t td_3_1 = t3 - t1;

    GrVec2d pa1 = p[0] * ((t1 - t) / td_1_0) + p[1] * ((t - t0) / td_1_0);
    GrVec2d pa2 = p[1] * ((t2 - t) / td_2_1) + p[2] * ((t - t1) / td_2_1);
    GrVec2d pa3 = p[2] * ((t3 - t) / td_3_2) + p[3] * ((t - t2) / td_3_2);
    GrVec2d pb1 = pa1 * ((t2 - t) / td_2_0) + pa2 * ((t - t0) / td_2_0);
    GrVec2d pb2 = pa2 * ((t3 - t) / td_3_1) + pa3 * ((t - t1) / td_3_1);

    outPoint = pb1 * ((t2 - t) / td_2_1) + pb2 * ((t - t1) / td_2_1);
}



void GrCatmullRomCurve::pointOnCurve(r64_t t, GrVec2d &outPoint) const noexcept {

    GR_CLAMP(t, 0.0, 1.0);

    i32_t segmentIndex = (i32_t)(t * mSegmentCount);
    if (segmentIndex > mMaxSegmentIndex)
        segmentIndex = mMaxSegmentIndex;

    r32_t t2 = Gr::remap((r64_t)segmentIndex / mSegmentCount, (r64_t)(segmentIndex + 1) / mSegmentCount, 0.0, 1.0, t);
    _getPoint(segmentIndex, t2, mAlpha, outPoint);
}
