//
//  GrGraphicPath.cpp
//  GrLib
//
//  Created by Roald Christesen on 22.11.15.
//

#include "GrGraphicPath.h"
#include "GrGraphicPathPoint.h"
#include "GrBezier.h"
#include "GrRangeRect.h"
#include "GrQuadrilateral.h"
#include "GrGraphicContext.h"



GrGraphicPath::GrGraphicPath(i32_t pointCapacity) noexcept {
	
	_init(pointCapacity);
}



GrGraphicPath::~GrGraphicPath() noexcept {
}



void GrGraphicPath::_init(i32_t pointCapacity) noexcept {
	
	mPoints.reserve(GR_MAX(pointCapacity, 5));
	mClosed = false;
}



void GrGraphicPath::_update() noexcept {
	
	if (mMustUpdate) {
		_updateLength(mBezierSgmentResolution);
		mMustUpdate = false;
	}
}



bool GrGraphicPath::hasPoints() const noexcept {

    return pointCount() > 0;
}



i32_t GrGraphicPath::pointCount() const noexcept {

    return (i32_t)mPoints.size();
}



i32_t GrGraphicPath::segmentCount() const noexcept {
    
    return mClosed ? (i32_t)mPoints.size() : (i32_t)mPoints.size() - 1;
}



void GrGraphicPath::_updateLength(i32_t bezierResolution) noexcept {
	
	mLength = 0.0;
	
	if (!hasPoints())
		return;
	
	GrBezier bezier;
	GrGraphicPathPoint *prevPoint = nullptr;

    for (i32_t pointIndex = 0; pointIndex < pointCount(); pointIndex++) {

        auto point = &mPoints[0];
		bezier.mPoints[0] = point->mAnchor;

		if (prevPoint) {
			if (prevPoint->mRightFlag && point->mLeftFlag) {
				bezier.mPoints[1] = prevPoint->mRight;
				bezier.mPoints[2] = point->mLeft;
				bezier.mPoints[3] = point->mAnchor;
			}
			else if (prevPoint->mRightFlag) {
				bezier.mPoints[1] = prevPoint->mRight;
				bezier.mPoints[2] = point->mAnchor;
				bezier.mPoints[3] = point->mAnchor;
			}
			else if (point->mLeftFlag) {
				bezier.mPoints[1] = prevPoint->mAnchor;
				bezier.mPoints[2] = point->mLeft;
				bezier.mPoints[3] = point->mAnchor;
			}
			else {
				bezier.mPoints[1] = prevPoint->mAnchor;
				bezier.mPoints[2] = point->mAnchor;
				bezier.mPoints[3] = point->mAnchor;
			}
			
			point->mBezierSegmentLength = bezier.approximatedCurveLength(bezierResolution);
			mLength += point->mBezierSegmentLength;
		}

		prevPoint = point;
	}
}



GrGraphicPathPoint *GrGraphicPath::pointPtrAtIndex(i32_t index) noexcept {
	
	return index >= 0 && index < mPoints.size() ? &mPoints[index] : nullptr;
}


GrGraphicPathPoint *GrGraphicPath::lastPointPtr() noexcept {
    
    return mPoints.size() > 0 ? &mPoints[mPoints.size() - 1] : nullptr;
}



GrRectd GrGraphicPath::bounds() noexcept {

    GrRectd bounds;
    this->bounds(bounds);
    return bounds;
}



bool GrGraphicPath::bounds(GrRectd &outBounds) noexcept {
	
	if (pointCount() < 1) {
		outBounds.zero();
		return false;
	}
	
	
    GrRangeRectd rangeRect;
    
    i32_t n = segmentCount();
    for (i32_t i = 0; i < n; i++) {
        GrBezier bezier;
        if (bezierAtIndex(i, bezier)) {
            if (i == 0) {
                rangeRect = bezier.bounds();
            }
            else {
                rangeRect += bezier.bounds();
            }
        }
    }

    outBounds = rangeRect.toRect();

	return true;
}



bool GrGraphicPath::bezierAtIndex(i32_t segmentIndex, GrBezier &outBezier) noexcept {

    i32_t lastIndex = lastPointIndex();
	if (segmentIndex >= 0 && segmentIndex < lastIndex) {
		return bezierFromTwoPathPoints(pointPtrAtIndex(segmentIndex), pointPtrAtIndex(segmentIndex + 1), outBezier);
	}
    else if (isClosed() && segmentIndex == lastIndex) {
        return bezierFromTwoPathPoints(pointPtrAtIndex(lastIndex), pointPtrAtIndex(0), outBezier);
    }
	
	return false;
}



bool GrGraphicPath::bezierFromTwoPathPoints(const GrGraphicPathPoint *p1, const GrGraphicPathPoint *p2, GrBezier &outBezier) noexcept {

	if (p1 && p2) {

		outBezier.mPoints[0] = p1->mAnchor;
		if (p1->mRightFlag)
			outBezier.mPoints[1] = p1->mRight;
		else
			outBezier.mPoints[1] = p1->mAnchor;
		if (p2->mLeftFlag)
			outBezier.mPoints[2] = p2->mLeft;
		else
			outBezier.mPoints[2] = p2->mAnchor;
		outBezier.mPoints[3] = p2->mAnchor;

		return true;
	}
	
	return false;
}



void GrGraphicPath::clear() noexcept {
	
    mPoints.clear();
}



void GrGraphicPath::addPoint(r64_t x, r64_t y, bool useLeft, r64_t lx, r64_t ly, bool useRight, r64_t rx, r64_t ry) noexcept {
	
    GrGraphicPathPoint point;

    point.mAnchor.set(x, y);
    point.mLeft.set(lx, ly);
    point.mRight.set(rx, ry);
    point.mLeftFlag = useLeft;
    point.mRightFlag = useRight;

    mPoints.push_back(point);
}



void GrGraphicPath::addPoint(const GrGraphicPathPoint *point) noexcept {

	if (point) {
		addPoint(point->mAnchor.mX, point->mAnchor.mY,
                 point->mLeftFlag, point->mLeft.mX, point->mLeft.mY,
                 point->mRightFlag, point->mRight.mX, point->mRight.mY);
	}
}



void GrGraphicPath::addPoint(const GrVec2d &pos) noexcept {

    addPoint(pos.mX, pos.mY, false, 0.0, 0.0, false, 0.0, 0.0);
}



void GrGraphicPath::addPoint(r64_t x, r64_t y) noexcept {
	
    addPoint(x, y, false, 0.0, 0.0, false, 0.0, 0.0);
}



void GrGraphicPath::addPoint(const GrVec2d &pos, const GrVec2d &left, const GrVec2d &right) noexcept {

    addPoint(pos.mX, pos.mY, true, left.mX, left.mY, true, right.mX, right.mY);
}



void GrGraphicPath::addPoint(r64_t x, r64_t y, r64_t lx, r64_t ly, r64_t rx, r64_t ry) noexcept {

	addPoint(x, y, true, lx, ly, true, rx, ry);
}



void GrGraphicPath::addPointLeft(const GrVec2d &pos, const GrVec2d &left) noexcept {
    
    addPoint(pos.mX, pos.mY, true, left.mX, left.mY, false, 0.0, 0.0);
}



void GrGraphicPath::addPointLeft(r64_t x, r64_t y, r64_t lx, r64_t ly) noexcept {
	
	addPoint(x, y, true, lx, ly, false, 0.0, 0.0);
}



void GrGraphicPath::addPointRight(const GrVec2d &pos, const GrVec2d &right) noexcept {
    
    addPoint(pos.mX, pos.mY, false, 0.0, 0.0, true, right.mX, right.mY);
}



void GrGraphicPath::addPointRight(r64_t x, r64_t y, r64_t rx, r64_t ry) noexcept {
	
	addPoint(x, y, false, 0.0, 0.0, true, rx, ry);
}



void GrGraphicPath::addPointByAngle(const GrVec2d &pos, r64_t angle, r64_t leftLength, r64_t rightLength) noexcept {

    GrVec2d lv(-leftLength, 0.0);
    lv.rotate(angle);

    GrVec2d rv(rightLength, 0.0);
    rv.rotate(angle);

    addPoint(pos.mX, pos.mY, pos.mX + lv.mX, pos.mY + lv.mY, pos.mX + rv.mX, pos.mY + rv.mY);
}



void GrGraphicPath::addPointByAngle(r64_t x, r64_t y, r64_t angle, r64_t leftLength, r64_t rightLength) noexcept {

	GrVec2d lv(-leftLength, 0.0);
	lv.rotate(angle);

	GrVec2d rv(rightLength, 0.0);
	rv.rotate(angle);

    addPoint(x, y, x + lv.mX, y + lv.mY, x + rv.mX, y + rv.mY);
}



void GrGraphicPath::addPointByAngle(const GrVec2d &pos, r64_t leftAngle, r64_t leftLength, r64_t rightAngle, r64_t rightLength) noexcept {

    GrVec2d lv(-leftLength, 0.0);
    lv.rotate(leftAngle);

    GrVec2d rv(rightLength, 0.0);
    rv.rotate(rightAngle);

    addPoint(pos.mX, pos.mY, pos.mX + lv.mX, pos.mY + lv.mY, pos.mY + rv.mX, pos.mY + rv.mY);
}



void GrGraphicPath::addPointByAngle(r64_t x, r64_t y, r64_t leftAngle, r64_t leftLength, r64_t rightAngle, r64_t rightLength) noexcept {

    GrVec2d lv(-leftLength, 0.0);
    lv.rotate(leftAngle);

    GrVec2d rv(rightLength, 0.0);
    rv.rotate(rightAngle);

    addPoint(x, y, x + lv.mX, y + lv.mY, x + rv.mX, y + rv.mY);
}



void GrGraphicPath::translatePoint(i32_t index, r64_t tx, r64_t ty) noexcept {
	
	auto point = (GrGraphicPathPoint *)pointPtrAtIndex(index);
	if (point)
		point->translate(tx, ty);
}



void GrGraphicPath::rotatePoint(i32_t index, r64_t angle) noexcept {

    auto point = (GrGraphicPathPoint *)pointPtrAtIndex(index);
	if (point)
		point->rotate(angle);
}



NSBezierPath *GrGraphicPath::addNSBezierPath(bool closed) noexcept {
	
	NSBezierPath *bezierPath = [NSBezierPath bezierPath];
	return addNSBezierPath(bezierPath, closed);
}



NSBezierPath *GrGraphicPath::addNSBezierPath(const GrQuadrilateral &quadrilateral, bool closed) noexcept {
	
	NSBezierPath *bezierPath = [NSBezierPath bezierPath];
	return addNSBezierPath(bezierPath, quadrilateral, closed);
}



NSBezierPath *GrGraphicPath::addNSBezierPath(NSBezierPath *bezierPath, bool closed) noexcept {
	
	if (!hasPoints())
		return bezierPath;
	
	if (bezierPath == nil)
		bezierPath = [NSBezierPath bezierPath];
		
	GrGraphicPathPoint *firstPoint = nullptr;
	GrGraphicPathPoint *prevPoint = nullptr;
		
	GrVec2d p, cp1, cp2;
	
    for (i32_t pointIndex = 0; pointIndex < mPoints.size(); pointIndex++) {
        
        auto point = &mPoints[pointIndex];
		
		if (!prevPoint) {
			firstPoint = point;
			[bezierPath moveToPoint:point->mAnchor.nsPoint()];
		}
		else {
			if (prevPoint->mRightFlag && point->mLeftFlag) {
				
				[bezierPath curveToPoint:point->mAnchor.nsPoint()
						   controlPoint1:prevPoint->mRight.nsPoint()
						   controlPoint2:point->mLeft.nsPoint()];
			}
			else if (prevPoint->mRightFlag) {
				[bezierPath curveToPoint:point->mAnchor.nsPoint()
						   controlPoint1:prevPoint->mRight.nsPoint()
						   controlPoint2:point->mAnchor.nsPoint()];
			}
			else if (point->mLeftFlag) {
				[bezierPath curveToPoint:point->mAnchor.nsPoint()
						   controlPoint1:prevPoint->mAnchor.nsPoint()
						   controlPoint2:point->mLeft.nsPoint()];
			}
			else {
				[bezierPath lineToPoint:point->mAnchor.nsPoint()];
			}
		}
		
		prevPoint = point;
	}
	
	if (closed)
		[bezierPath closePath];
	
	return bezierPath;
}



NSBezierPath *GrGraphicPath::addNSBezierPath(NSBezierPath *bezierPath, const GrQuadrilateral &quadrilateral, bool closed) noexcept {

	if (!hasPoints())
		return bezierPath;

	if (bezierPath == nil)
		bezierPath = [NSBezierPath bezierPath];

	GrGraphicPathPoint *firstPoint = nullptr;
	GrGraphicPathPoint *prevPoint = nullptr;
	
		
	GrVec2d p, cp1, cp2;
	NSPoint nsAnchor, nsControl1, nsControl2;

    for (i32_t pointIndex = 0; pointIndex < mPoints.size(); pointIndex++) {
        
        auto point = &mPoints[pointIndex];

		if (!prevPoint) {
			firstPoint = point;
			quadrilateral.project(point->mAnchor, nsAnchor);
			[bezierPath moveToPoint:nsAnchor];
		}
		else {
			quadrilateral.project(point->mAnchor, nsAnchor);
			if (prevPoint->mRightFlag && point->mLeftFlag) {
				quadrilateral.project(prevPoint->mRight, nsControl1);
				quadrilateral.project(point->mLeft, nsControl2);
				[bezierPath curveToPoint:nsAnchor controlPoint1:nsControl1 controlPoint2:nsControl2];
			}
			else if (prevPoint->mRightFlag) {
				quadrilateral.project(prevPoint->mRight, nsControl1);
				[bezierPath curveToPoint:nsAnchor controlPoint1:nsControl1 controlPoint2:nsAnchor];
			}
			else if (point->mLeftFlag) {
				quadrilateral.project(prevPoint->mLeft, nsControl1);
				[bezierPath curveToPoint:nsAnchor controlPoint1:nsAnchor controlPoint2:nsControl1];
			}
			else {
				[bezierPath lineToPoint:nsAnchor];
			}
		}

		prevPoint = point;
	}
	
	if (closed)
		[bezierPath closePath];	

	return bezierPath;
}



void GrGraphicPath::fill(const GrQuadrilateral &quadrilateral) noexcept {
	
	if (hasPoints()) {
		NSBezierPath *bezierPath = addNSBezierPath(quadrilateral, false);
		if (bezierPath != nil)
			[bezierPath fill];
	}
}



void GrGraphicPath::fill(GrGraphicContext &gc) const noexcept {
    
    if (hasPoints()) {
        gc.addPath((GrGraphicPath *)this);
        gc.fillPath();
    }
}



void GrGraphicPath::stroke(GrGraphicContext &gc) const noexcept {

    if (hasPoints()) {
        gc.addPath((GrGraphicPath *)this);
        gc.strokePath();
    }
}



void GrGraphicPath::addClip(GrGraphicContext &gc) const noexcept  {
	
	if (hasPoints()) {
        gc.addPath((GrGraphicPath *)this);
        gc.clipPath();
    }
}



void GrGraphicPath::check(r64_t start, r64_t end, GrGraphicPathSplitParam &outSplitParam) {

	mMustUpdate = true;	// TODO:!!!!
	_update();
	
	GR_CLAMP(start, 0.0, 1.0);
	GR_CLAMP(end, start, 1.0);
	
	if ((end - start) < FLT_EPSILON) {
		outSplitParam.mValid = false;
		return;
	}

	outSplitParam.mStart = start;
	outSplitParam.mEnd = end;
	
	// printf("*** start = %f, end = %f\n", start, end);

	i32_t n  = pointCount();
	r64_t a = start * mLength;
	r64_t b = end * mLength;
	
	r64_t pos1 = 0.0;
	r64_t pos2 = 0.0;

	i32_t si1 = -1;
	i32_t si2 = -1;

    for (i32_t pointIndex = 0; pointIndex < mPoints.size(); pointIndex++) {
        
        auto point = &mPoints[pointIndex];

		if (pointIndex > 0) {

			// printf("*** pointIndex = %d, bezier segment length = %f\n", pointIndex, point->mBezierSegmentLength);

			pos2 += point->mBezierSegmentLength;
			
			if (si1 < 0) {
				if ((a >= pos1 && a <= pos2) || a < 0.0) {
					si1 = pointIndex - 1;
					GrBezier bezier;
					if (bezierAtIndex(si1, bezier)) {
						outSplitParam.mStartIndex = si1;
						r64_t l = (pos2 - pos1);
						outSplitParam.mT0 = l > 0.0 ? (a - pos1) / l : 0.0;
					}
				}
			}
			
			if (si2 < 0) {
				if ((b >= pos1 && b <= pos2) || b > mLength) {
					si2 = pointIndex - 1;
					GrBezier bezier;
					if (bezierAtIndex(si2, bezier)) {
						outSplitParam.mEndIndex = si2;
						r64_t l = (pos2 - pos1);
						outSplitParam.mT1 = l > 0.0 ? (b - pos1) / l : 0.0;
					}
				}
			}

			pos1 = pos2;
		}
			
		pointIndex++;
	}

	if (si1 < 0) {
		outSplitParam.mStartIndex = 0;
		outSplitParam.mT0 = 0.0;

	}

	if (si2 < 0) {
		outSplitParam.mEndIndex = n - 1;
		outSplitParam.mT1 = 1.0;
	}
	
	outSplitParam.mStartIndex = si1;
	outSplitParam.mEndIndex = si2;
	
	outSplitParam.mValid = true;
}
