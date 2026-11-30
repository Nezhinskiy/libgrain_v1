//
//  GrStrokeStyle.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#include "GrStrokeStyle.h"
#include "GrGraphicPath.h"



GrStrokeStyle::GrStrokeStyle(u32_t count, const r32_t *pattern, r32_t phase, r32_t width) noexcept {
	
	if (!pattern) {
		count = 2;
	}
	
	mCount = count;
	mPattern = (r32_t *)malloc(count * sizeof(r32_t));
	mPhase = phase;
	mWidth = width;
	mCapStyle = GrStrokeCapStyle::Butt;
	mJoinStyle = GrStrokeJoinStyle::Miter;

	if (!pattern) {
		for (u32_t i = 0; i < count; i++)
			mPattern[i] = 1.0f;
	}
	else {
		for (u32_t i = 0; i < count; i++)
			mPattern[i] = pattern[i];
	}
}



GrStrokeStyle::~GrStrokeStyle() noexcept {
	free(mPattern);
}



void GrStrokeStyle::applyToNSBezierPath(NSBezierPath *bezierPath) const noexcept {

	CGFloat cgPattern[mCount];
	for (i32_t i = 0; i < mCount; i++)
		cgPattern[i] = mPattern[i];
	
	[bezierPath setLineDash:cgPattern count:mCount phase:mPhase];
	[bezierPath setLineWidth:mWidth];
	
	switch (mCapStyle) {
        case GrStrokeCapStyle::Butt: [bezierPath setLineCapStyle:NSLineCapStyleButt]; break;
        case GrStrokeCapStyle::Round: [bezierPath setLineCapStyle:NSLineCapStyleRound]; break;
        case GrStrokeCapStyle::Square: [bezierPath setLineCapStyle:NSLineCapStyleSquare]; break;
	}

	switch (mJoinStyle) {
        case GrStrokeJoinStyle::Round: [bezierPath setLineJoinStyle:NSLineJoinStyleRound]; break;
        case GrStrokeJoinStyle::Miter: [bezierPath setLineJoinStyle:NSLineJoinStyleMiter]; break;
        case GrStrokeJoinStyle::Bevel: [bezierPath setLineJoinStyle:NSLineJoinStyleBevel]; break;
	}

	[bezierPath stroke];
}




