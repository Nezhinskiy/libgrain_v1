//
//  Gr3dSphere.mm
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "Gr3dSphere.h"
#include "Gr3dRay.h"



Gr3dSphere::Gr3dSphere(r64_t x, r64_t y, r64_t z, r64_t radius) noexcept {

    mObjectType = ObjectType::Sphere;

    mCenter.set(x, y, z);
    mRadius = radius;
}



bool Gr3dSphere::intersect(Gr3dRay &ray) noexcept {
	
    r64_t t0, t1;
    r64_t diameter = mRadius + mRadius;


	// Geometric solution
	
    GrVec3d L = mCenter - ray.mOrigin;
    r64_t tca = L.dot(ray.mDirection);
	if (tca < 0.0)
		return false;
	
    r64_t d2 = L.dot(L) - tca * tca;
	if (d2 > diameter)
		return false;
	
    r64_t thc = std::sqrt(diameter - d2);
	t0 = tca - thc;
	t1 = tca + thc;
	
	if (t0 > t1) {
        r64_t temp = t0;
		t0 = t1;
		t1 = temp;
	}
	
	if (t0 < 0.0) {
		t0 = t1;			// If t0 is negative, use t1 instead
		if (t0 < 0.0) {
			return false;	// Both t0 and t1 are negative
		}
	}
    
	return ray.setHitObject(this, 0, mMaterialIndex, t0);
}



GrVec3d Gr3dSphere::normalAtPos(const Gr3dRay &ray) const noexcept {
	
    GrVec3d normal = ray.mHitPos - mCenter;
	normal.normalize();
	return normal;
}
 
 
// TODO: Move to GrMath
r64_t Gr3dSphere::sliceRadius(r64_t angle) const noexcept {
	return mRadius * std::cos(angle / 180.0 * M_PI);
}


// TODO: Move to GrMath
r64_t Gr3dSphere::segmentHeight(r64_t angle1, r64_t angle2) const noexcept {
	return std::abs(mRadius * (std::sin(angle1 / 180.0 * M_PI) - std::sin(angle2 / 180.0 * M_PI)));
}



// TODO: Move to GrMath
r64_t Gr3dSphere::segmentArea(r64_t angle1, r64_t angle2) const noexcept {
	return M_PI * 2.0 * mRadius * std::abs(mRadius * (std::sin(angle1 / 180.0 * M_PI) - std::sin(angle2 / 180.0 * M_PI)));
}



// TODO: Move to GrMath
r64_t Gr3dSphere::segmentVolume(r64_t angle1, r64_t angle2) const noexcept {
	
    r64_t a1 = angle1 / 180.0 * M_PI;
    r64_t a2 = angle2 / 180.0 * M_PI;
    r64_t r1 = mRadius * std::cos(a1);
    r64_t r2 = mRadius * std::cos(a2);
    r64_t h = std::abs(mRadius * (std::sin(a1) - std::sin(a2)));

	return M_PI / 6.0 * h * (3.0 * r1 * r1 + 3.0 * r2 * r2 + h * h);
}
