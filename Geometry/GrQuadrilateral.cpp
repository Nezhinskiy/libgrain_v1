//
//  GrQuadrilateral.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#include "GrQuadrilateral.h"
#include "GrLine.h"



bool GrQuadrilateral::horizontalLine(r64_t v, GrLined &outLine) noexcept {
	
	project(0.0, v, outLine.mP1);
	project(1.0, v, outLine.mP2);
	
	return true;
}



bool GrQuadrilateral::verticalLine(r64_t u, GrLined &outLine) noexcept {
	
	project(u, 0.0, outLine.mP1);
	project(u, 1.0, outLine.mP2);
	
	return true;
}



bool GrQuadrilateral::bezierCirclePoints(GrVec2d *outPoints) noexcept {
	
	if (outPoints) {
	
		r64_t a = 0.0;
		r64_t b = 0.5 - 0.551915024494 / 2;
		r64_t c = 0.5;
		r64_t d = 0.5 + 0.551915024494 / 2;
		r64_t e = 1.0;
	
		project(c, a, outPoints[0]);
		project(d, a, outPoints[1]);
		project(e, b, outPoints[2]);
		project(e, c, outPoints[3]);
		project(e, d, outPoints[4]);
		project(d, e, outPoints[5]);
		project(c, e, outPoints[6]);
		project(b, e, outPoints[7]);
		project(a, d, outPoints[8]);
		project(a, c, outPoints[9]);
		project(a, b, outPoints[10]);
		project(b, a, outPoints[11]);
	
		return true;
	}
	
	return false;
}



r64_t GrQuadrilateral::area() const noexcept {
	
	r64_t p = mPoints[0].distance(mPoints[2]);
	r64_t q = mPoints[1].distance(mPoints[3]);
	
	r64_t a = mPoints[0].distance(mPoints[1]);
	r64_t b = mPoints[1].distance(mPoints[2]);
	r64_t c = mPoints[2].distance(mPoints[3]);
	r64_t d = mPoints[3].distance(mPoints[0]);
	
	r64_t m = b * b + d * d - a * a - c * c;
	
	return 0.25 * std::sqrt(4 * p * p * q * q - m * m);
}



bool GrQuadrilateral::isSimple() const noexcept {
	
	if (!mValidPoints)
		return false;
	
	bool s1 = mPoints[0].sign(mPoints[1], mPoints[3]) > 0;
	bool s3 = mPoints[2].sign(mPoints[1], mPoints[3]) > 0;
	if (s1 == s3)
		return false;
	
	bool s2 = mPoints[1].sign(mPoints[0], mPoints[2]) > 0;
	bool s4 = mPoints[3].sign(mPoints[0], mPoints[2]) > 0;
	if (s2 == s4)
		return false;
	
	return true;
}



void GrQuadrilateral::set(const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3, const GrVec2d &p4) noexcept {

	mPoints[0] = p1;
	mPoints[1] = p2;
	mPoints[2] = p3;
	mPoints[3] = p4;
	
	mValidPoints = true;
	_solvePerspective();
}



void GrQuadrilateral::set(r64_t x1, r64_t y1, r64_t x2, r64_t y2, r64_t x3, r64_t y3, r64_t x4, r64_t y4) noexcept {

	mPoints[0].set(x1, y1);
	mPoints[1].set(x2, y2);
	mPoints[2].set(x3, y3);
	mPoints[3].set(x4, y4);
	
	mValidPoints = true;
	_solvePerspective();
}



bool GrQuadrilateral::_solvePerspective() noexcept {

	// Compute the transform coefficients
	// Perspective projection of a rectangle (homography) by YvesDaoust

	r64_t x1 = mPoints[0].mX, x2 = mPoints[1].mX, x3 = mPoints[2].mX, x4 = mPoints[3].mX;
	r64_t y1 = mPoints[0].mY, y2 = mPoints[1].mY, y3 = mPoints[2].mY, y4 = mPoints[3].mY;

	r64_t t = (x3 - x2) * (y3 - y4) - (x3 - x4) * (y3 - y2);
	if (std::fabs(t) < DBL_EPSILON)
		return false;
	
	_mCoefG = ((x3 - x1) * (y3 - y4) - (x3 - x4) * (y3 - y1)) / t;
	_mCoefH = ((x3 - x2) * (y3 - y1) - (x3 - x1) * (y3 - y2)) / t;

	_mCoefA = _mCoefG * (x2 - x1);
	_mCoefD = _mCoefG * (y2 - y1);
	_mCoefB = _mCoefH * (x4 - x1);
	_mCoefE = _mCoefH * (y4 - y1);

	_mCoefG -= 1.0;
	_mCoefH -= 1.0;

	return true;
}



bool GrQuadrilateral::project(const GrVec2d &uv, GrVec2d &outVec) const noexcept {
	
	// Evaluate the homographic transform
	
	r64_t u = uv.mX;
	r64_t v = uv.mY;
	r64_t t = _mCoefG * u + _mCoefH * v + 1.0;
	outVec.set((_mCoefA * u + _mCoefB * v) / t + mPoints[0].mX, (_mCoefD * u + _mCoefE * v) / t + mPoints[0].mY);
	
	return true;
}



bool GrQuadrilateral::project(const GrVec2d &uv, NSPoint &outNSpoint) const noexcept {
	
	// Evaluate the homographic transform
	
	r64_t u = uv.mX;
	r64_t v = uv.mY;
	r64_t t = _mCoefG * u + _mCoefH * v + 1.0;
	outNSpoint.x = (_mCoefA * u + _mCoefB * v) / t + mPoints[0].mX;
	outNSpoint.y = (_mCoefD * u + _mCoefE * v) / t + mPoints[0].mY;
	
	return true;
}



bool GrQuadrilateral::project(r64_t u, r64_t v, GrVec2d &outVec) const noexcept {
	
	GrVec2d uv(u, v);
	return GrQuadrilateral::project(uv, outVec);
}



bool GrQuadrilateral::map(r64_t x, r64_t y, GrVec2d &outUV) const noexcept {

	// Converts physical (x, y) to logical (u, v)


	// Inverse 4 x 4 matrix of  1, 0, 0, 0, 1, 1, 0, 0, 1, 1, 1, 1, 1, 0, 1, 0
	
	r64_t m[16] = { 1, 0, 0, 0, -1, 1, 0, 0, -1, 0, 0, 1, 1, -1, 1, -1 };

	r64_t x1 = mPoints[0].mX;
	r64_t x2 = mPoints[1].mX;
	r64_t x3 = mPoints[2].mX;
	r64_t x4 = mPoints[3].mX;

	r64_t y1 = mPoints[0].mY;
	r64_t y2 = mPoints[1].mY;
	r64_t y3 = mPoints[2].mY;
	r64_t y4 = mPoints[3].mY;


	// Coefficients
	
	r64_t a1 = m[0] * x1 + m[1] * x2 + m[2] * x3 + m[3] * x4;
	r64_t a2 = m[4] * x1 + m[5] * x2 + m[6] * x3 + m[7] * x4;
	r64_t a3 = m[8] * x1 + m[9] * x2 + m[10] * x3 + m[11] * x4;
	r64_t a4 = m[12] * x1 + m[13] * x2 + m[14] * x3 + m[15] * x4;
	
	r64_t b1 = m[0] * y1 + m[1] * y2 + m[2] * y3 + m[3] * y4;
	r64_t b2 = m[4] * y1 + m[5] * y2 + m[6] * y3 + m[7] * y4;
	r64_t b3 = m[8] * y1 + m[9] * y2 + m[10] * y3 + m[11] * y4;
	r64_t b4 = m[12] * y1 + m[13] * y2 + m[14] * y3 + m[15] * y4;

	r64_t aa = a4 * b3 - a3 * b4;
	r64_t bb = a4 * b1 - a1 * b4 + a2 * b3 - a3 * b2 + x * b4 - y * a4;
	r64_t cc = a2 * b1 - a1 * b2 + x * b2 - y * a2;
 
	r64_t det = std::sqrt(bb * bb - 4 * aa * cc);
	r64_t v = (-bb + det) / (2 * aa);
	r64_t u = (x -a1 - a3 * v) / (a2 + a4 * v);

	outUV.mX = u;
	outUV.mY = v;

	return true;
}



bool GrQuadrilateral::hit(const GrVec2d &pos) const noexcept {
	
	if (!mValidPoints)
		return false;
	
	bool s1 = pos.sign(mPoints[0], mPoints[1]) > 0;
	bool s2 = pos.sign(mPoints[1], mPoints[2]) > 0;
	bool s3 = pos.sign(mPoints[2], mPoints[3]) > 0;
	bool s4 = pos.sign(mPoints[3], mPoints[0]) > 0;
	
	return s1 == s2 && s1 == s3 && s1 == s4;
}
