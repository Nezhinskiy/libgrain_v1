//
//  GrTriangle.mm
//  GrLib
//
//  Created by Roald Christesen on 16.01.18.
//

// TODO: Check!

#include "GrTriangle.h"



GrTriangle::GrTriangle(const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3) noexcept {
	
	mPoints[0] = p1;
	mPoints[1] = p2;
	mPoints[2] = p3;
}



r64_t GrTriangle::getSideLength(int16_t sideIndex) const noexcept {
	
	if (sideIndex < 0 || sideIndex > 2)
		return 0.0;
	
	if (sideIndex < 2)
		return mPoints[sideIndex].distance(mPoints[sideIndex + 1]);
		
	return mPoints[sideIndex].distance(mPoints[0]);
}



r64_t GrTriangle::getPerimeter() const noexcept {
	
	return
		mPoints[0].distance(mPoints[1]) +
		mPoints[1].distance(mPoints[2]) +
		mPoints[2].distance(mPoints[0]);
}



r64_t GrTriangle::getArea() const noexcept {
	
    r64_t a = mPoints[0].distance(mPoints[1]);
    r64_t b = mPoints[1].distance(mPoints[2]);
    r64_t c = mPoints[2].distance(mPoints[0]);
	
	if (GR_IS_NAN(a) || GR_IS_NAN(b) || GR_IS_NAN(c))
		return 0.0;
	
    r64_t s = (a + b + c) / 2.0;	// Semiperimeter (half perimeter)
	return sqrtf(s * (s - a) * (s - b) * (s - c));
}



r64_t GrTriangle::getAltitude(int16_t sideIndex) const noexcept {
	
	if (sideIndex < 0 || sideIndex > 2)
		return 0.0;
	
    r64_t l[3];
	l[0] = mPoints[0].distance(mPoints[1]);
	l[1] = mPoints[1].distance(mPoints[2]);
	l[2] = mPoints[2].distance(mPoints[0]);
	
    r64_t s = (l[0] + l[1] + l[2]) / 2.0;	// semiperimeter (half perimeter)
	return (2.0 * sqrtf(s * (s - l[0]) * (s - l[1]) * (s - l[2]))) / l[sideIndex];
}

