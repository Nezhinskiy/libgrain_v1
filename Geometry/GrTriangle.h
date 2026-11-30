//
//  GrTriangle.h
//  GrLib
//
//  Created by Roald Christesen on 16.01.18.
//

#ifndef __GrTriangle_h__
#define __GrTriangle_h__



#include "Gr.h"
#include "GrVec2.h"
#include "GrDimension.h"
#include "GrBorder.h"



class GrTriangle {

public:
    GrVec2d mPoints[3] = { { 0.0, 0.0 }, { 0.0, 0.0 }, { 0.0, 0.0 } };
	
public:
    GrTriangle() noexcept {}
    GrTriangle(const GrVec2d &p1, const GrVec2d &p2, const GrVec2d &p3) noexcept;
	
	r64_t getSideLength(int16_t sideIndex) const noexcept;
    r64_t getPerimeter() const noexcept;
    r64_t getArea() const noexcept;
    r64_t getAltitude(int16_t sideIndex) const noexcept;
};



#endif  /* __GrTriangle_h__ */
