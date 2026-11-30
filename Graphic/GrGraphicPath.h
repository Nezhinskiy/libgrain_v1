//
//  GrGraphicPath.h
//  GrLib
//
//  Created by Roald Christesen on 22.11.15.
//

#ifndef __GrGraphicPath_h__
#define __GrGraphicPath_h__

#include "Gr.h"
#include "GrRect.h"
#include "GrVec2.h"
#include "GrBezier.h"
#include "GrQuadrilateral.h"



class GrGraphicContext;
class GrGraphicPathPoint;



class GrGraphicPathSplitParam {
	
public:
	bool mValid = false;
	r64_t mStart = 0.0;
	r64_t mEnd = 1.0;
	i32_t mStartIndex = -1;
	i32_t mEndIndex = -1;
	r64_t mT0 = -1.0;
	r64_t mT1 = -1.0;
};



class GrGraphicPath {
	
	friend class GrGraphicPathPoint;
	friend class GrGraphicCompoundPath;
	friend class GrGraphicContext;

private:
    std::vector<GrGraphicPathPoint> mPoints;
	bool mClosed = false;
	bool mMustUpdate = false;
	i32_t mBezierSgmentResolution = 100;
	r64_t mLength = -1.0;

	
public:
	GrGraphicPath(i32_t pointCapacity = 32) noexcept;
	~GrGraphicPath() noexcept;

    /* Todo: Remove?
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)GrGraphicPath();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }
     */

	void _init(i32_t pointCapacity) noexcept;
	void _update() noexcept;
	void _updateLength(i32_t bezierResolution = 100) noexcept;

    bool hasPoints() const noexcept;
    i32_t pointCount() const noexcept;
    i32_t segmentCount() const noexcept;
    
	i32_t lastPointIndex() const noexcept { return pointCount() - 1; }
    GrGraphicPathPoint *pointPtrAtIndex(i32_t index) noexcept;
    GrGraphicPathPoint *lastPointPtr() noexcept;
    GrRectd bounds() noexcept;
	bool bounds(GrRectd &outBounds) noexcept;
	bool bezierAtIndex(i32_t segmentIndex, GrBezier &outBezier) noexcept;
	static bool bezierFromTwoPathPoints(const GrGraphicPathPoint *p1, const GrGraphicPathPoint *p2, GrBezier &outBezier) noexcept;

	void clear() noexcept;

	void addPoint(r64_t x, r64_t y, bool useLeft, r64_t lx, r64_t ly, bool useRight, r64_t rx, r64_t ry) noexcept;
    void addPoint(const GrGraphicPathPoint *point) noexcept;
    void addPoint(const GrVec2d &pos) noexcept;
    void addPoint(r64_t x, r64_t y) noexcept;
    void addPoint(const GrVec2d &pos, const GrVec2d &left, const GrVec2d &right) noexcept;
    void addPoint(r64_t x, r64_t y, r64_t lx, r64_t ly, r64_t rx, r64_t ry) noexcept;
    void addPointLeft(const GrVec2d &pos, const GrVec2d &left) noexcept;
    void addPointLeft(r64_t x, r64_t y, r64_t lx, r64_t ly) noexcept;
    void addPointRight(const GrVec2d &pos, const GrVec2d &right) noexcept;
    void addPointRight(r64_t x, r64_t y, r64_t rx, r64_t ry) noexcept;
    void addPointByAngle(const GrVec2d &pos, r64_t angle, r64_t leftLength, r64_t rightLength) noexcept;
    void addPointByAngle(r64_t x, r64_t y, r64_t angle, r64_t leftLength, r64_t rightLength) noexcept;
    void addPointByAngle(const GrVec2d &pos, r64_t leftAngle, r64_t leftLength, r64_t rightAngle, r64_t rightLength) noexcept;
    void addPointByAngle(r64_t x, r64_t y, r64_t leftAngle, r64_t leftLength, r64_t rightAngle, r64_t rightLength) noexcept;
		

    bool isClosed() const noexcept { return mClosed; }
	void close() noexcept { mClosed = true; }
	

	r64_t length() noexcept { _update(); return mLength; }

	
	void translatePoint(i32_t index, r64_t tx, r64_t ty) noexcept;
	void rotatePoint(i32_t index, r64_t angle) noexcept;


	NSBezierPath *addNSBezierPath(bool closed = true) noexcept;
	NSBezierPath *addNSBezierPath(const GrQuadrilateral &quadrilateral, bool closed = true) noexcept;
	NSBezierPath *addNSBezierPath(NSBezierPath *bezierPath, bool closed = true) noexcept;
	NSBezierPath *addNSBezierPath(NSBezierPath *bezierPath, const GrQuadrilateral &quadrilateral, bool closed = true) noexcept;

	void fill(const GrQuadrilateral &quadrilateral) noexcept;
    void fill(GrGraphicContext &gc) const noexcept;
	void stroke(GrGraphicContext &gc) const noexcept;
	void addClip(GrGraphicContext &gc) const noexcept;
	
	void check(r64_t start, r64_t end, GrGraphicPathSplitParam &outSplitParam);
};



#endif  /* __GrGraphicPath_h__ */
