//
//  GrStrokeStyle.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#ifndef __GrStrokeStyle_h__
#define __GrStrokeStyle_h__

#include "Gr.h"



class GrStrokeStyle {

private:
	u32_t mCount;
	r32_t *mPattern;
	r32_t mPhase;
	r32_t mWidth;
    GrStrokeCapStyle mCapStyle;
	GrStrokeJoinStyle mJoinStyle;

public:
	GrStrokeStyle(u32_t count, const r32_t *pattern, r32_t phase, r32_t width) noexcept;
	~GrStrokeStyle() noexcept;
	
	u32_t getCount() const noexcept { return mCount; }
	r32_t *getPatternPtr() const noexcept { return mPattern; }
	r32_t getPhase() const noexcept { return mPhase; }
	r32_t getWidth() const noexcept { return mWidth; }
	
	void setWidth(r32_t width) noexcept { mWidth = width; }
	void setCapStyle(GrStrokeCapStyle capStyle) noexcept { mCapStyle = capStyle; }
	void setJoinStyle(GrStrokeJoinStyle joinStyle) noexcept { mJoinStyle = joinStyle; }
	
	
	void applyToNSBezierPath(NSBezierPath *bezierPath) const noexcept;
};



#endif  /* __GrStrokeStyle_h__ */
