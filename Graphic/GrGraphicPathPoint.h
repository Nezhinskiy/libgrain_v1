//
//  GrGraphicPathPoint.h
//  GrLib
//
//  Created by Roald Christesen on 22.11.15.
//

#ifndef __GrGraphicPathPoint_h__
#define __GrGraphicPathPoint_h__

#include "GrOb.h"
#include "GrVec2.h"



class GrGraphicPathPoint {
    
    friend class GrGraphicPath;
    friend class GrGraphicCompoundPath;
    friend class GrGraphicContext;
    
    
private:
    GrVec2d mAnchor = { 0.0, 0.0 };
    GrVec2d mLeft = { 0.0, 0.0 };
    GrVec2d mRight = { 0.0, 0.0 };
    bool mLeftFlag = false;
    bool mRightFlag = false;
    r64_t mBezierSegmentLength = -1.0;
    
public:
    GrGraphicPathPoint() noexcept {}
    GrGraphicPathPoint(const GrGraphicPathPoint &point) noexcept;
    GrGraphicPathPoint(GrGraphicPathPoint &&other) noexcept;

    GrGraphicPathPoint(r64_t x, r64_t y) noexcept;
    GrGraphicPathPoint(r64_t x, r64_t y, r64_t lx, r64_t ly, r64_t rx, r64_t ry) noexcept;
    GrGraphicPathPoint(r64_t x, r64_t y, bool leftFlag, r64_t lx, r64_t ly, bool rightFlag, r64_t rx, r64_t ry) noexcept;
    GrGraphicPathPoint(const GrVec2d& anchor, bool leftFlag, const GrVec2d& left, bool rightFlag, const GrVec2d& right) noexcept;

    // Destructor
    ~GrGraphicPathPoint();

    // Copy assignment operator
    GrGraphicPathPoint& operator = (const GrGraphicPathPoint &point) noexcept;

    // Move assignment operator (C++11 and later)
    GrGraphicPathPoint& operator = (GrGraphicPathPoint &&point) noexcept;


    bool usesLeft() noexcept { return mLeftFlag; }
    bool usesRight() noexcept { return mRightFlag; }
    bool isCorner() noexcept { return mLeftFlag == false && mRightFlag == false; }
    
    void setAnchor(const GrVec2d &anchor) noexcept { mAnchor = anchor; mBezierSegmentLength = -1.0; }
    void setAnchor(r64_t x, r64_t y) noexcept { mAnchor.mX = x; mAnchor.mY = y; mBezierSegmentLength = -1.0; }
    void setLeft(const GrVec2d &left) noexcept { mLeft = left; mLeftFlag = true; mBezierSegmentLength = -1.0; }
    void setLeft(r64_t x, r64_t y) noexcept { mLeft.mX = x; mLeft.mY = y; mLeftFlag = true; mBezierSegmentLength = -1.0; }
    void setRight(const GrVec2d &right) noexcept { mRight = right; mRightFlag = true; mBezierSegmentLength = -1.0; }
    void setRight(r64_t x, r64_t y) noexcept { mRight.mX = x; mRight.mY = y; mRightFlag = true; mBezierSegmentLength = -1.0; }
    
    void translate(const GrVec2d &right) noexcept;
    void translate(r64_t tx, r64_t ty) noexcept;
    void rotate(r64_t angle) noexcept;
    
    
    
};



#endif  /* __GrGraphicPathPoint_h__ */
