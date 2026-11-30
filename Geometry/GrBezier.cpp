//
//  GrBezier.cpp
//  GrLib
//
//  Created by Roald Christesen on 07.11.13.
//

#include "GrBezier.h"
#include "GrBezierValueCurve.h"
#include "GrViewport.h"
#include "GrGraphicContext.h"



GrBezier::GrBezier(r64_t x1, r64_t y1, r64_t x2, r64_t y2, r64_t x3, r64_t y3, r64_t x4, r64_t y4)  noexcept {
	
	mPoints[0].set(x1, y1);
	mPoints[1].set(x2, y2);
	mPoints[2].set(x3, y3);
	mPoints[3].set(x4, y4);
}



GrBezier::GrBezier(const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3, const GrVec2d &p4) noexcept {

    mPoints[0] = p1;
	mPoints[1] = p2;
	mPoints[2] = p3;
	mPoints[3] = p4;
}



GrBezier::GrBezier(const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3) noexcept {

    setQuadratic(p1, p2, p3);
}



GrBezier::GrBezier(const GrVec2d *points) noexcept {

	if (points) {
		mPoints[0] = points[0];
		mPoints[1] = points[1];
		mPoints[2] = points[2];
		mPoints[3] = points[3];
	}
}



GrBezier::GrBezier(const GrBezierValueCurvePoint &p1, const GrBezierValueCurvePoint &p2) noexcept {
	
	mPoints[0] = p1.mPos;
	mPoints[1] = p1.usesRightControl() ?  p1.mUsedRightPos : p1.mPos;
	mPoints[2] = p2.usesLeftControl() ? p2.mUsedLeftPos : p2.mPos;
	mPoints[3] = p2.mPos;
}



void GrBezier::set(const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3, const GrVec2d &p4) noexcept {

	mPoints[0] = p1;
	mPoints[1] = p2;
	mPoints[2] = p3;
	mPoints[3] = p4;
}



void GrBezier::setQuadratic(const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3) noexcept {

    printf("p1: %f, %f - p2: %f, %f - p3: %f, %f\n", p1.mX, p1.mY, p2.mX, p2.mY, p3.mX, p3.mY);
    mPoints[0] = p1;
    mPoints[1] = p1 + (p2 - p1) * (2.0 / 3);
    mPoints[2] = p3 + (p2 - p3) * (2.0 / 3);
    mPoints[3] = p3;
}



void GrBezier::set(r64_t x1, r64_t y1, r64_t x2, r64_t y2, r64_t x3, r64_t y3, r64_t x4, r64_t y4) noexcept {

	mPoints[0].set(x1, y1);
	mPoints[1].set(x2, y2);
	mPoints[2].set(x3, y3);
	mPoints[3].set(x4, y4);
}



void GrBezier::setPoint(i32_t index, GrVec2d &p) noexcept {
	
	if (index >= 0 && index < 3) {
		mPoints[index] = p;
	}
}



void GrBezier::setHorizontalSegment(SegmentMode mode, r64_t x1, r64_t y1, r64_t x2, r64_t y2, r64_t smooth) noexcept {

    smooth = Gr::clampReal64(smooth);

	mPoints[0].set(x1, y1);
	mPoints[3].set(x2, y2);
	
	r64_t controlX = (x2 - x1) * smooth;

	switch (mode) {

		case SegmentMode::SCurve:
			mPoints[1].set(x1 + controlX, y1);
			mPoints[2].set(x2 - controlX, y2);
			break;

		case SegmentMode::NegativeSCurve:
			mPoints[1].set(x1, y1 + (y2 - y1) * smooth);
			mPoints[2].set(x2, y2 - (y2 - y1) * smooth);
			break;

		case SegmentMode::SlopeLeft:
			mPoints[1].set(x2 - controlX, y1);
			mPoints[2].set(x2 - controlX, y1);
			break;

		case SegmentMode::SlopeRight:
			mPoints[1].set(x1 + controlX, y2);
			mPoints[2].set(x1 + controlX, y2);
			break;
	}
}



GrVec2d GrBezier::pointAtIndex(i32_t index) const noexcept {
    
    return GrVec2d(mPoints[Gr::clampInt32(index, 0, 3)]);
}



r64_t GrBezier::approximatedCurveLength(i32_t resolution) const noexcept {

	if (resolution < 64)
		resolution = 64;

	r64_t tStep = 1.0 / resolution;
	GrVec2d v1 = sample(0.0);
	r64_t t = tStep;
	r64_t length = 0.0;
	for (i32_t i = 0; i < resolution; i++) {
		GrVec2d v2 = sample(t);
		length += v2.distance(v1);
		t += tStep;
		v1 = v2;
	}
	
	return length;
}



bool GrBezier::hitBounds(const GrVec2d &pos, r64_t radius) const noexcept {

	r64_t minX = DBL_MAX;
	r64_t minY = DBL_MAX;
	r64_t maxX = -DBL_MAX;
	r64_t maxY = -DBL_MAX;

	for (i32_t i = 0; i < 4; i++) {
		r64_t x = mPoints[i].mX;
		r64_t y = mPoints[i].mY;
		if (x < minX) minX = x;
		if (x > maxX) maxX = x;
		if (y < minY) minY = y;
		if (y > maxY) maxY = y;
	}

	minX -= radius;
	maxX += radius;
	minY -= radius;
	maxY += radius;
		
	return pos.mX >= minX && pos.mX <= maxX && pos.mY >= minY && pos.mY <= maxY;
}


	
r64_t GrBezier::hit(const GrVec2d &pos, r64_t radius) const noexcept {
	
	r64_t tResult = DBL_MAX;

	if (hitBounds(pos, radius)) {

		i32_t resolution = 8;
		i32_t recursionDepth = 16;

		r64_t tStart = 0.0;
		r64_t tEnd = 1.0;

		GrBezier b1, b2;
		split(0.5, b1, b2);
		
		for (i32_t recursionIndex = 0; recursionIndex <= recursionDepth; recursionIndex++) {

			r64_t tStep = (tEnd - tStart) / resolution;
			r64_t dMin = DBL_MAX;
			i32_t index = -1;
		
			for (i32_t i = 0; i <= resolution; i++) {
		
				r64_t t = tStart + i * tStep;

				r64_t d = pos.distance(sample(t));
		
				if (d < dMin) {
					index = i;
					dMin = d;
					tResult = t;
				}
			}

			if (index < 0)
				return DBL_MAX;

			if (recursionIndex == recursionDepth && dMin > radius)
				return DBL_MAX;

			tStart = Gr::clampReal32(tResult - tStep);
			tEnd = Gr::clampReal32(tResult + tStep);
		}
	}
	
	return tResult;
}


/* TODO:
 r64_t GrBezier::hit(const GrViewport &viewport, const GrVec2d &pos, r64_t radius) const noexcept {
	
	GrBezier b = *this;
	b.toViewport(viewport);
	return b.hit(pos, radius);
}
*/


GrVec2d GrBezier::sample(r64_t t) const noexcept {

	GrVec2d pos;

	r64_t d = 1.0 - t;
	r64_t dSq = d * d;	// For reducing the number of multiplications
	r64_t tSq = t * t;
	
	r64_t f1 = d * dSq;
	r64_t f2 = 3.0 * dSq* t;
	r64_t f3 = 3.0 * d * tSq;
	r64_t f4 = t * tSq;
	
	pos.mX = mPoints[0].mX * f1 + mPoints[1].mX * f2 + mPoints[2].mX * f3 + mPoints[3].mX * f4;
	pos.mY = mPoints[0].mY * f1 + mPoints[1].mY * f2 + mPoints[2].mY * f3 + mPoints[3].mY * f4;

	return pos;
}



bool GrBezier::split(r64_t t, GrBezier &out1, GrBezier &out2) const noexcept {

	if (t < 0.0)
		t = 0.0;
	else if (t > 1.0)
		t = 1.0;

	GrVec2d a = (mPoints[1] - mPoints[0]) * t + mPoints[0];
	GrVec2d b = (mPoints[2] - mPoints[1]) * t + mPoints[1];
	GrVec2d c = (mPoints[3] - mPoints[2]) * t + mPoints[2];
	GrVec2d ab = (b - a) * t + a;
	GrVec2d bc = (c - b) * t + b;
	GrVec2d abc = (bc - ab) * t + ab;

	out1.mPoints[0] = mPoints[0];
	out1.mPoints[1] = a;
	out1.mPoints[2] = ab;
	out1.mPoints[3] = abc;
	
	out2.mPoints[0] = abc;
	out2.mPoints[1] = bc;
	out2.mPoints[2] = c;
	out2.mPoints[3] = mPoints[3];
	
	return true;
}



bool GrBezier::truncate(r64_t tStart, r64_t tEnd, GrBezier &outBezier) const noexcept {

	r64_t t0 = tStart < 0.0 ? 0.0 : tStart > 1.0 ? 1.0 : tStart;
	r64_t t1 = tEnd < 0.0 ? 0.0 : tEnd > 1.0 ? 1.0 : tEnd;
	if (t0 >= t1)
		return false;

	r64_t u0 = 1.0 - t0;
	r64_t u1 = 1.0 - t1;

	r64_t qxa = mPoints[0].mX * u0 * u0 + mPoints[1].mX * 2 * t0 * u0 + mPoints[2].mX * t0 * t0;
	r64_t qxb = mPoints[0].mX * u1 * u1 + mPoints[1].mX * 2 * t1 * u1 + mPoints[2].mX * t1 * t1;
	r64_t qxc = mPoints[1].mX * u0 * u0 + mPoints[2].mX * 2 * t0 * u0 + mPoints[3].mX * t0 * t0;
	r64_t qxd = mPoints[1].mX * u1 * u1 + mPoints[2].mX * 2 * t1 * u1 + mPoints[3].mX * t1 * t1;

	r64_t qya = mPoints[0].mY * u0 * u0 + mPoints[1].mY * 2 * t0 * u0 + mPoints[2].mY * t0 * t0;
	r64_t qyb = mPoints[0].mY * u1 * u1 + mPoints[1].mY * 2 * t1 * u1 + mPoints[2].mY * t1 * t1;
	r64_t qyc = mPoints[1].mY * u0 * u0 + mPoints[2].mY * 2 * t0 * u0 + mPoints[3].mY * t0 * t0;
	r64_t qyd = mPoints[1].mY * u1 * u1 + mPoints[2].mY * 2 * t1 * u1 + mPoints[3].mY * t1 * t1;

	outBezier.mPoints[0].mX = qxa * u0 + qxc * t0;
	outBezier.mPoints[1].mX = qxa * u1 + qxc * t1;
	outBezier.mPoints[2].mX = qxb * u0 + qxd * t0;
	outBezier.mPoints[3].mX = qxb * u1 + qxd * t1;

	outBezier.mPoints[0].mY = qya * u0 + qyc * t0;
	outBezier.mPoints[1].mY = qya * u1 + qyc * t1;
	outBezier.mPoints[2].mY = qyb * u0 + qyd * t0;
	outBezier.mPoints[3].mY = qyb * u1 + qyd * t1;
	
	return true;
}



void GrBezier::buildVec2LUT(GrVec2d *lut, i32_t resolution) const noexcept {

	if (lut && resolution > 1) {
	
		lut[0] = mPoints[0];
		
		for (i32_t i = 1; i < resolution; i++)
			lut[i] = sample((r64_t)i / resolution);
		
		lut[resolution] = mPoints[3];
	}
}



void GrBezier::toViewport(const GrViewport &viewport) noexcept {

	viewport.transformPosToView(mPoints[0]);
	viewport.transformPosToView(mPoints[1]);
	viewport.transformPosToView(mPoints[2]);
	viewport.transformPosToView(mPoints[3]);
}




void GrBezier::fromViewport(const GrViewport &viewport) noexcept {

	viewport.transformPosToView(mPoints[0]);
	viewport.transformPosToView(mPoints[1]);
	viewport.transformPosToView(mPoints[2]);
	viewport.transformPosToView(mPoints[3]);
}



r64_t GrBezier::_bounds_f(r64_t t, r64_t p0, r64_t p1, r64_t p2, r64_t p3) {

    r64_t tInv = 1.0 - t;

    return std::pow(tInv, 3.0) * p0
        + 3.0 * std::pow(tInv, 2.0) * t * p1
        + 3.0 * tInv * std::pow(t, 2.0) * p2
        + std::pow(t, 3.0) * p3;
}



const GrRectd GrBezier::bounds() const noexcept {

    GrVec2d p0 = mPoints[0];
    GrVec2d p1 = mPoints[1];
    GrVec2d p2 = mPoints[2];
    GrVec2d p3 = mPoints[3];

    GrRangeRectd rangeRect;
    rangeRect = mPoints[0];
    rangeRect += mPoints[3];

    {
        r64_t b = (6.0 * p0.mX - 12.0 * p1.mX + 6.0 * p2.mX);
        r64_t a = (-3.0 * p0.mX + 9.0 * p1.mX - 9.0 * p2.mX + 3.0 * p3.mX);
        r64_t c = (3.0 * p1.mX - 3.0 * p0.mX);

        if (a != 0.0 && b != 0.0) {
            r64_t t = -c / b;
            if (0.0 < t && t < 1.0) {
                rangeRect.addX(_bounds_f(t, p0.mX, p1.mX, p2.mX, p3.mX));
            }
        }

        r64_t b2ac = std::pow(b, 2.0) - 4.0 * c * a;

        if (b2ac >= 0.0) {
            
            r64_t t1 = (-b + std::sqrt(b2ac)) / (2.0 * a);
            if (0.0 < t1 && t1 < 1.0) {
                rangeRect.addX(_bounds_f(t1, p0.mX, p1.mX, p2.mX, p3.mX));
            }
            
            r64_t t2 = (-b - std::sqrt(b2ac)) / (2 * a);
            if (0.0 < t2 && t2 < 1.0) {
                rangeRect.addX(_bounds_f(t2, p0.mX, p1.mX, p2.mX, p3.mX));
            }
        }
    }


    {
        r64_t b = (6.0 * p0.mY - 12.0 * p1.mY + 6.0 * p2.mY);
        r64_t a = (-3.0 * p0.mY + 9.0 * p1.mY - 9.0 * p2.mY + 3.0 * p3.mY);
        r64_t c = (3.0 * p1.mY - 3.0 * p0.mY);

        if (a != 0.0 && b != 0.0) {
            r64_t t = -c / b;
            if (0.0 < t && t < 1.0) {
                rangeRect.addY(_bounds_f(t, p0.mY, p1.mY, p2.mY, p3.mY));
            }
        }

        r64_t b2ac = std::pow(b, 2.0) - 4.0 * c * a;

        if (b2ac >= 0.0) {
            
            r64_t t1 = (-b + std::sqrt(b2ac)) / (2.0 * a);
            if (0.0 < t1 && t1 < 1.0) {
                rangeRect.addY(_bounds_f(t1, p0.mY, p1.mY, p2.mY, p3.mY));
            }
            
            r64_t t2 = (-b - std::sqrt(b2ac)) / (2 * a);
            if (0.0 < t2 && t2 < 1.0) {
                rangeRect.addY(_bounds_f(t2, p0.mY, p1.mY, p2.mY, p3.mY));
            }
        }
    }

    return rangeRect.toRect();
}



void GrBezier::stroke(GrGraphicContext &gc) const noexcept {

    gc.strokeBezier(*this);
}
