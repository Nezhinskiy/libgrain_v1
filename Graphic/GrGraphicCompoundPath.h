//
//  GrGraphicCompoundPath.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#ifndef __GrGraphicCompoundPath_h__
#define __GrGraphicCompoundPath_h__

#include "Gr.h"
#include "GrVec2.h"
#include "GrRect.h"
#include "GrGraphicPath.h"



class GrStrokeStyle;
class GrGraphicContext;
class GrFont;



class GrGraphicCompoundPath {

	friend class GrGraphicPath;
	friend class GrGraphicPathPoint;
	friend class GrGraphicContext;

private:
    std::vector<GrGraphicPath> mPaths;
    GrVec2d mOffset;
    GrVec2d mLastPoint;
    bool mMustAddPath = true;

	
public:
	GrGraphicCompoundPath() noexcept;
	~GrGraphicCompoundPath() noexcept;


	bool hasPaths() const noexcept { return mPaths.size() > 0; }
    i32_t pathCount() const noexcept { return (i32_t)mPaths.size(); };
    i32_t lastPointIndex() const noexcept { return (i32_t)mPaths.size() - 1; }
	GrGraphicPath *pathPtrAtIndex(i32_t index) noexcept;
	GrGraphicPath *lastPathPtr() noexcept;
	bool bounds(GrRectd &outBounds) const noexcept;

	void clear() noexcept;
    void clearOffset() noexcept { mOffset.zero(); }
	
	gr_err_t addEmptyPath(i32_t pointCapacity = 32) noexcept;

    GrRectd buildFromText(const GrFont &font, const char *text) noexcept;
    GrRectd buildFromText(const GrFont &font, const GrString &text) noexcept;

    void _addCGPathElement(const CGPathElement *element) noexcept;
    
	void finish() noexcept;

    void addAllPaths(GrGraphicContext &gc) const noexcept;
	void fill(GrGraphicContext &gc) const noexcept;
	void fillEvenOdd(GrGraphicContext &gc) const noexcept;
	void stroke(GrGraphicContext &gc, GrStrokeStyle *strokeStyle = nullptr) const noexcept;
	void addClip(GrGraphicContext &gc) const noexcept;
};



#endif  /* __GrGraphicCompoundPath_h__ */
