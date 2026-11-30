//
//  Gr3dRay.h
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2018 Roald Christesen. All rights reserved.
//

/**
 *  @brief 3D Ray.
 */

#ifndef __Gr3dRay_h__
#define __Gr3dRay_h__


#include "GrVec3.h"
#include "GrAcousticMaterial.h"


class Gr3dScene;
class Gr3dObject;
class Gr3dRay;
class GrPartials;



class Gr3dRayResult {
	
	friend class Gr3dScene;
	friend class Gr3dRay;
	friend class Gr3dMicrophone;

private:
    Gr3dRay *mRay = nullptr;
    GrVec3d mOrigin;
    GrVec3d mDirection;
    r64_t mLength;
    Gr3dObject *mHitObject = nullptr;
    GrAcousticMaterial *mMaterial = nullptr;

public:
    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)Gr3dRayResult();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }

	void origin(GrVec3d &outOrigin) const noexcept { outOrigin = mOrigin; }
	void direction(GrVec3d &outDirection) const noexcept { outDirection = mDirection; }
    r64_t length() const noexcept { return mLength; }
    Gr3dObject *hitObject() const noexcept { return mHitObject; }
    GrAcousticMaterial *material() const noexcept { return mMaterial; }
	
	void setHit(const Gr3dScene *scene, Gr3dRay &ray) noexcept;
    Gr3dRay *ray() const noexcept { return mRay; }
};



class Gr3dRay {

	friend class Gr3dTriangle;
	friend class Gr3dSphere;
	friend class Gr3dBox;
	friend class Gr3dTriMesh;
	friend class Gr3dRayResult;
	friend class Gr3dScene;

private:
    Gr3dRay *mPreRay = nullptr;
    GrVec3d mOrigin;
    GrVec3d mDirection;
    GrVec3d mInvDirection;
	bool mSignX, mSignY, mSignZ;

    i32_t mRecursionLevel = -1;
    r64_t mLength = FLT_MAX;
    r64_t mAttenuation;
    GrVec3d mBounds[2];		// For optimization
	
    GrVec3d mHitPos;
    Gr3dObject *mHitObject;	// Nearest hit object
    i32_t mHitFacetIndex = 0;
    i32_t mMaterialIndex = 0;

    Gr3dObject *mStartObject = nullptr;
    i32_t mStartFacetIndex = -1;


public:
    Gr3dRay() noexcept;
    Gr3dRay(const GrVec3d &origin, const GrVec3d &direction) noexcept;
	~Gr3dRay() noexcept {}
	
    virtual void print(FILE *stream = stdout) const {
        fprintf(stream, "Gr3dRay\n");
        fprintf(stream, "   mOrigin: %f, %f, %f\n", mOrigin.mX, mOrigin.mY, mOrigin.mZ);
        fprintf(stream, "   mDirection: %f, %f, %f\n", mDirection.mX, mDirection.mY, mDirection.mZ);
        fprintf(stream, "   mLength: %f\n", mLength);
    }

    
    Gr3dRay *preRay() const noexcept { return mPreRay; }
    GrVec3d origin() const noexcept { return mOrigin; }
    GrVec3d direction() const noexcept { return mDirection; }
    i32_t recursionLevel() const noexcept { return mRecursionLevel; }
    r64_t length() const noexcept { return mLength; }
    r64_t attenuation() const noexcept { return mAttenuation; }
    Gr3dObject *hitObject() const noexcept { return mHitObject; };
    GrVec3d hitPos() const noexcept { return mHitPos; }
    void posOnRay(r64_t t, GrVec3d &outPos) const noexcept { outPos = mOrigin + mDirection * t; }

	
	void set(const GrVec3d &origin, const GrVec3d &direction) noexcept;
	
	bool setHitObject(Gr3dObject *object, i32_t facetIndex, i32_t materialIndex, r64_t distance) noexcept;
	void setLength(r64_t length) noexcept;
	void _update() noexcept;

	
	void reflect(const GrVec3d &normal, r64_t diffusion, Gr3dRay &outRay) noexcept;
};


#endif
