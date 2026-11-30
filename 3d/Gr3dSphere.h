//
//  Gr3dSphere.h
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2018 Roald Christesen. All rights reserved.
//

/**
 *  @brief 3D Sphere.
 */

#ifndef __Gr3dSphere_h__
#define __Gr3dSphere_h__


#include "Gr3dObject.h"



class Gr3dSphere : public Gr3dObject {
	
protected:
    GrVec3d mCenter = { 0.0, 0.0, 0.0 };
    r64_t mRadius = 1.0;
	
public:
    Gr3dSphere() noexcept : mRadius(1.0) {}
    Gr3dSphere(r64_t radius) noexcept : mRadius(radius) {}
    Gr3dSphere(r64_t x, r64_t y, r64_t z, r64_t radius) noexcept;
	virtual ~Gr3dSphere() noexcept {}
	
	virtual bool intersect(Gr3dRay &ray) noexcept override;
	virtual GrVec3d normalAtPos(const Gr3dRay &ray) const noexcept override;

    virtual GrVec3d center() const noexcept override { return mCenter; }
    r64_t radius() const noexcept { return mRadius; }
    r64_t area() const noexcept { return (r64_t)M_TAU * mRadius * (2 * mRadius); }
    r64_t sliceRadius(r64_t angle) const noexcept;
    r64_t segmentHeight(r64_t angle1, r64_t angle2) const noexcept;
    r64_t segmentArea(r64_t angle1, r64_t angle2) const noexcept;
    r64_t segmentVolume(r64_t angle1, r64_t angle2) const noexcept;
};


#endif
