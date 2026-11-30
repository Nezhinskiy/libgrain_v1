//
//  GrGraphicPathPoint.cpp
//  GrLib
//
//  Created by Roald Christesen on 22.11.15.
//

#include "GrGraphicPathPoint.h"



GrGraphicPathPoint::GrGraphicPathPoint(r64_t x, r64_t y) noexcept {
	
	mAnchor.mX = mLeft.mX = mRight.mX = x;
	mAnchor.mY = mLeft.mY = mRight.mY = y;
}



/**
 *  @brief Copy constructor.
 */
GrGraphicPathPoint::GrGraphicPathPoint(const GrGraphicPathPoint &point) noexcept
    : mAnchor(point.mAnchor), mLeft(point.mLeft), mRight(point.mRight),
      mLeftFlag(point.mLeftFlag), mRightFlag(point.mRightFlag), mBezierSegmentLength(point.mBezierSegmentLength) {
}



/**
 *  @breif Move constructor.
 */
GrGraphicPathPoint::GrGraphicPathPoint(GrGraphicPathPoint &&point) noexcept
    : mAnchor(std::move(point.mAnchor)), mLeft(std::move(point.mLeft)), mRight(std::move(point.mRight)),
      mLeftFlag(point.mLeftFlag), mRightFlag(point.mRightFlag), mBezierSegmentLength(point.mBezierSegmentLength) {
}



GrGraphicPathPoint::GrGraphicPathPoint(r64_t x, r64_t y, r64_t lx, r64_t ly, r64_t rx, r64_t ry) noexcept {
	
	mAnchor.set(x, y);
	mLeft.set(lx, ly);
	mRight.set(rx, ry);

	mLeftFlag = mAnchor.distance(mLeft) > FLT_MIN;
	mRightFlag = mAnchor.distance(mRight) > FLT_MIN;
}



GrGraphicPathPoint::GrGraphicPathPoint(r64_t x, r64_t y, bool leftFlag, r64_t lx, r64_t ly, bool rightFlag, r64_t rx, r64_t ry) noexcept {
	
	mAnchor.set(x, y);
	mLeft.set(lx, ly);
	mRight.set(rx, ry);

	mLeftFlag = leftFlag;
	mRightFlag = rightFlag;
}



GrGraphicPathPoint::GrGraphicPathPoint(const GrVec2d& anchor, bool leftFlag, const GrVec2d& left, bool rightFlag, const GrVec2d& right) noexcept
    : mAnchor(anchor), mLeft(left), mRight(right), mLeftFlag(leftFlag), mRightFlag(rightFlag), mBezierSegmentLength(0.0) {
}



GrGraphicPathPoint::~GrGraphicPathPoint() {    
}



/**
 *  @brief Copy assignment operator.
 */
GrGraphicPathPoint& GrGraphicPathPoint::operator = (const GrGraphicPathPoint &point) noexcept {

    if (this != &point) {

        // Copy data from 'other' to 'this'
        mAnchor = point.mAnchor;
        mLeft = point.mLeft;
        mRight = point.mRight;
        mLeftFlag = point.mLeftFlag;
        mRightFlag = point.mRightFlag;
        mBezierSegmentLength = point.mBezierSegmentLength;
    }

    return *this;
}



/**
 *  @brief Move assignment operator.
 */
GrGraphicPathPoint& GrGraphicPathPoint::operator = (GrGraphicPathPoint &&point) noexcept {

    if (this != &point) {

        // Move data from 'other' to 'this'
        mAnchor = std::move(point.mAnchor);
        mLeft = std::move(point.mLeft);
        mRight = std::move(point.mRight);
        mLeftFlag = point.mLeftFlag;
        mRightFlag = point.mRightFlag;
        mBezierSegmentLength = point.mBezierSegmentLength;
    }

    return *this;
}



void GrGraphicPathPoint::translate(const GrVec2d &t) noexcept {

    mAnchor.translate(t);
    mLeft.translate(t);
    mRight.translate(t);
}



void GrGraphicPathPoint::translate(r64_t tx, r64_t ty) noexcept {

	mAnchor.translate(tx, ty);
	mLeft.translate(tx, ty);
	mRight.translate(tx, ty);
}



void GrGraphicPathPoint::rotate(r64_t angle) noexcept {
	
	mLeft.rotate(mAnchor, angle);
	mRight.rotate(mAnchor, angle);
}


