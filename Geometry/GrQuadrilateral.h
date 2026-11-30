//
//  GrQuadrilateral.h
//  GrLib
//
//  Created by Roald Christesen on 23.11.15.
//

#ifndef __GrQuadrilateral_h__
#define __GrQuadrilateral_h__

#include "Gr.h"
#include "GrVec2.h"
#include "GrLine.h"



class GrQuadrilateral {

protected:
	GrVec2d mPoints[4] { { -1.0, -1.0 }, { 1.0, -1.0 }, { 1.0, 1.0 }, { -1.0, 1.0 } };

	bool mValidPoints = false;
	bool mMustSolve = false;

	r64_t _mCoefA = 0.0;
	r64_t _mCoefB = 0.0;
	r64_t _mCoefD = 0.0;
	r64_t _mCoefE = 0.0;
	r64_t _mCoefG = 0.0;
	r64_t _mCoefH = 0.0;


public:
	GrQuadrilateral() noexcept {}
	~GrQuadrilateral() noexcept {}
	
	bool horizontalLine(r64_t v, GrLined &outLine) noexcept;
	bool verticalLine(r64_t u, GrLined &outLine) noexcept;
	bool bezierCirclePoints(GrVec2d *outPoints) noexcept;
	r64_t area() const noexcept;

	bool isSimple() const noexcept;

	
	void set(const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3, const GrVec2d &p4) noexcept;
	void set(r64_t x0, r64_t y0, r64_t x1, r64_t y1, r64_t x2, r64_t y2, r64_t x3, r64_t y3) noexcept;

	bool project(GrVec2d &vec) const noexcept { return project(vec, vec); }
	bool project(const GrVec2d &uv, GrVec2d &outVec) const noexcept;
	bool project(const GrVec2d &uv, NSPoint &outNSpoint) const noexcept;
	bool project(r64_t u, r64_t v, GrVec2d &outVec) const noexcept;

	bool map(r64_t x, r64_t y, GrVec2d &outUV) const noexcept;

	bool hit(const GrVec2d &pos) const noexcept;

protected:
	bool _solvePerspective() noexcept;
};



#endif  /* __GrQuadrilateral_h__ */
