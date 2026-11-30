//
//  Gr3dRay.mm
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "Gr3dRay.h"
#include "Gr3dScene.h"
#include "Gr3dObject.h"
#include "GrVec2.h"
#include "GrVec3.h"
#include "GrMat4.h"
#include "GrPartials.h"
#include "GrAudio.h"



/*
 *	Gr3dRayResult
 *
 ********************************************************************************/



void Gr3dRayResult::setHit(const Gr3dScene *scene, Gr3dRay &ray) noexcept {
    
    mRay = &ray;
    mOrigin = ray.mOrigin;
    mDirection = ray.mDirection;
    mLength = ray.mLength;
    mHitObject = ray.mHitObject;
    mMaterial = mHitObject && scene ? scene->materialAtIndex(mHitObject->materialIndex(ray.mHitFacetIndex)) : nullptr;
}



/*
 *	Gr3dRay
 *
 ********************************************************************************/



Gr3dRay::Gr3dRay() noexcept {

	set(GrVec3d(0.0, 0.0, 0.0), GrVec3d(0.0, 0.0, 1.0));
}



Gr3dRay::Gr3dRay(const GrVec3d &origin, const GrVec3d &direction) noexcept {
	
	set(origin, direction);
}



void Gr3dRay::set(const GrVec3d &origin, const GrVec3d &direction) noexcept {

    mOrigin = origin;			// TODO:!!!!! + mDirection * 0.001f
    mDirection = direction;
    mDirection.normalize();
    mLength = FLT_MAX;

    mStartObject = nullptr;
    mStartFacetIndex = -1;
	
    mInvDirection.mX = std::fabs(mDirection.mX) <= FLT_MIN ? -FLT_MAX : 1.0 / mDirection.mX;
    mInvDirection.mY = std::fabs(mDirection.mY) <= FLT_MIN ? -FLT_MAX : 1.0 / mDirection.mY;
    mInvDirection.mZ = std::fabs(mDirection.mZ) <= FLT_MIN ? -FLT_MAX : 1.0 / mDirection.mZ;
	
    mSignX = (mInvDirection.mX < 0.0);
    mSignY = (mInvDirection.mY < 0.0);
    mSignZ = (mInvDirection.mZ < 0.0);

    mBounds[0] = mOrigin;
    mBounds[1] = mOrigin;
	
	if (mDirection.mX == 0.0) {
        mBounds[0].mX = -(FLT_MIN * 10);
        mBounds[1].mX =  (FLT_MIN * 10);
	}
	else if (mDirection.mX > 0.0)
        mBounds[1].mX = FLT_MAX;
	else
        mBounds[0].mX = -FLT_MAX;
			
	if (mDirection.mY == 0.0) {
        mBounds[0].mY = -(FLT_MIN * 10);
        mBounds[1].mY =  (FLT_MIN * 10);
	}
	else if (mDirection.mY > 0.0)
        mBounds[1].mY = FLT_MAX;
	else
        mBounds[0].mY = -FLT_MAX;
					
	if (mDirection.mZ == 0.0) {
        mBounds[0].mZ = -(FLT_MIN * 10);
        mBounds[1].mZ =  (FLT_MIN * 10);
	}
	else if (mDirection.mZ > 0.0)
        mBounds[1].mZ = FLT_MAX;
	else
        mBounds[0].mZ = -FLT_MAX;
		
    mHitObject = nullptr;
}



bool Gr3dRay::setHitObject(Gr3dObject *object, i32_t facetIndex, i32_t materialIndex, r64_t distance) noexcept {
	
	if (distance > FLT_EPSILON && distance < mLength) {

        mLength = distance;
        mHitObject = object;
        mHitFacetIndex = facetIndex;
        mMaterialIndex = materialIndex;
		return true;
	}
	
	return false;
}



void Gr3dRay::_update() noexcept {
	
    // Compute position where the ray hits the object

    mHitPos = mOrigin + (mDirection * mLength);

    r64_t l = mHitObject->isMicrophone() ? mOrigin.distance(mHitObject->center()) : mLength;
    mAttenuation = GrAudio::amplitudeAttenuation(6, l);
    if (mPreRay)
        mAttenuation *= mPreRay->mAttenuation;
	
	// Compute new bounds for ray
		
	if (mHitPos.mX > mBounds[0].mX)	mBounds[0].mX = mHitPos.mX;
	if (mHitPos.mY > mBounds[0].mY)	mBounds[0].mY = mHitPos.mY;
	if (mHitPos.mZ > mBounds[0].mZ)	mBounds[0].mZ = mHitPos.mZ;
					
	if (mHitPos.mX < mBounds[1].mX)	mBounds[1].mX = mHitPos.mX;
	if (mHitPos.mY < mBounds[1].mY)	mBounds[1].mY = mHitPos.mY;
	if (mHitPos.mZ < mBounds[1].mZ)	mBounds[1].mZ = mHitPos.mZ;
}



void Gr3dRay::setLength(r64_t length) noexcept {

    mLength = length;
	
	// TODO: Set bounds ...
}



void Gr3dRay::reflect(const GrVec3d &normal, r64_t diffusion, Gr3dRay &outRay) noexcept {

    GrVec3d tempNormal = normal;
    r64_t dot = mDirection.dot(tempNormal);


    // Ensure that the surface normal points outward by negating it if necessary

    if (dot > 0.0) {
        tempNormal.flip();
        dot = -dot;
    }

    GrVec3d reflection;
    r64_t f = dot + dot;
    reflection.mX = mDirection.mX - tempNormal.mX * f;
    reflection.mY = mDirection.mY - tempNormal.mY * f;
    reflection.mZ = mDirection.mZ - tempNormal.mZ * f;

    outRay.set(mHitPos + reflection * 0.00001f, reflection);
    outRay.mStartObject = mHitObject;
    outRay.mStartFacetIndex = mHitFacetIndex;
    outRay.mPreRay = this;
    outRay.mLength = FLT_MAX;

    
    
/*
	if (diffusion > FLT_EPSILON) { // TODO!!!!!!
		
		// The following code is like the code in Gr3dRayEmitter::getRay(...)
		
        r64_t maxAngle = 45.0 * diffusion;
        r64_t minAngle = maxAngle * 0.5;
        r64_t angle = minAngle + Gr::random() * (maxAngle - minAngle);
        r64_t rad = angle * M_PI / 180.0;
        r64_t y = std::cos(rad);
        r64_t h = std::abs(y - 1.0) * 0.5;
        r64_t u = 1.0 - (Gr::random(h)) * 2.0;
        r64_t alpha = std::acos(u) / M_PI * 180.0;
        GrVec3d v(0.0, 1.0, 0.0);
		v.rotateZ(alpha);
		v.rotateY(Gr::random(360.0));
        GrVec3d upVector(0.0, 1.0, 0.0);
        GrVec3d axisOfRotation = reflectedVec.cross(upVector);
		axisOfRotation.normalize();
        r64_t angleOfRotation = reflectedVec.angle(upVector);
		
        GrMat4d m;
		m.rotate(angleOfRotation, axisOfRotation);
		m.transformVec3(v);

		
		if (v.dot(normalVec) > FLT_EPSILON) {
			reflectedVec = v;
		}

		if (reflectedVec.dot(v) < minDot) {
			minDot = reflectedVec.dot(v);
		}
	}
	
	
	outRay.set(mHitPos + reflectedVec * 0.0001f, reflectedVec);
	outRay.mStartObject = mHitObject;
	outRay.mStartFacetIndex = mHitFacetIndex;
 */
}
