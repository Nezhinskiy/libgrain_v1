//
//  Gr3dBox.mm
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "Gr3dBox.h"
#include "Gr3dRay.h"



Gr3dBox::Gr3dBox(const GrVec3d &min, const GrVec3d &max) noexcept {

    mObjectType = ObjectType::Box;

    mBounds[0] = min;
    mBounds[1] = max;
}



bool Gr3dBox::intersect(Gr3dRay &ray) noexcept {
 
    r64_t tmin = (mBounds[ray.mSignX].mX - ray.mOrigin.mX) * ray.mInvDirection.mX;
    r64_t tmax = (mBounds[1 - ray.mSignX].mX - ray.mOrigin.mX) * ray.mInvDirection.mX;
    r64_t tymin = (mBounds[ray.mSignY].mY - ray.mOrigin.mY) * ray.mInvDirection.mY;
    r64_t tymax = (mBounds[1 - ray.mSignY].mY - ray.mOrigin.mY) * ray.mInvDirection.mY;
	
	if ((tmin > tymax) || (tymin > tmax)) {
		return false;
	}
	
	if (tymin > tmin)
		tmin = tymin;
		
	if (tymax < tmax)
		tmax = tymax;
			
    r64_t tzmin = (mBounds[ray.mSignZ].mZ - ray.mOrigin.mZ) * ray.mInvDirection.mZ;
    r64_t tzmax = (mBounds[1 - ray.mSignZ].mZ - ray.mOrigin.mZ) * ray.mInvDirection.mZ;
			
	if ((tmin > tzmax) || (tzmin > tmax)) {
		return false;
	}
	
	if (tzmin > tmin)
		tmin = tzmin;
		
	if (tzmax < tmax)
		tmax = tzmax;

	return ray.setHitObject(this, 0, mMaterialIndex, tmin >= 0.0 ? tmin : tmax);
}
 
 
 
GrVec3d Gr3dBox::normalAtPos(const Gr3dRay &ray) const noexcept {

	return GrVec3d(0, 1, 0);	/// TODO:!!!!
}

