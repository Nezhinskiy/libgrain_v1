//
//  Gr3dScene.h
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2018 Roald Christesen. All rights reserved.
//

/**
 *  @brief 3D Scene Description.
 *
 *  A representation of a three-dimensional environment that can be utilized for various purposes,
 *  such as audio or image ray tracing or rendering in graphics frameworks like Metal.
 *
 *  A 3d scene can consist of an arbitrary number of objects.
 *  There are different types of objects, like a spher, a cube, a triangle mesh.
 *  There are specialized objects audio applications, like microphone and audio sound emitter.
 *  The group objects is a container for further objects and is usefull for hirarchical object trees.
 *  Each object has its own 3d transformation matrix.
 *
 *  3d scenes play a pivotal role in various domains, including computer graphics, game development, scientific
 *  visualization, and simulations. They facilitate the creation of immersive virtual worlds and provide a means to
 *  visually and aurally represent complex scenarios within a controlled digital environment.
 */

#ifndef __Gr3dScene_h__
#define __Gr3dScene_h__


#include "GrRefOb.h"
#include "GrVec3.h"
#include "GrRefList.h"
#include "GrArray.h"
#include "GrPartials.h"
#include "GrAcousticMaterial.h"
#include "Gr3dTriMesh.h"
#include "Gr3dRay.h"
#include "GrSignal.h"
#include "GrSHA256.h"


class Gr3dObject;
class GrAcousticMaterial;
class Gr3dRay;
class Gr3dRayResult;
class Gr3dScene;



class Gr3dAcousticTracingCombinedMaterial {
    
    friend class Gr3dScene;
    
private:
    GrSHA256 mHash;
    r32_t mSamples[GrAcousticMaterial::IMPULSE_LENGTH];

    ~Gr3dAcousticTracingCombinedMaterial() {}

public:

    static void _memFunc(void *mem, GrMemAllocMode mode) {
        if (mode == GrMemAllocMode::Init) {
            new (mem)Gr3dAcousticTracingCombinedMaterial();
        }
        else if (mode == GrMemAllocMode::Clean) {
        }
    }

    void _init() {
        memset(&mSamples, 0, sizeof(r32_t) * GrAcousticMaterial::IMPULSE_LENGTH);
    }
    
    r32_t *sampleData() noexcept { return mSamples; }
};



class Gr3dSceneRayTraceCallBackInfo {

public:
    Gr3dScene *mScene = nullptr;
    Gr3dObject *mObject = nullptr;
    i32_t mRecursionLevel = 0;
	void *mRefCon = nullptr;
    r64_t mTotalRayLength = 0;
    r64_t mDelayTime = 0.0;
    r64_t mHitLevel = 0.0;
    GrSHA256 mMaterialHash;
    Gr3dAcousticTracingCombinedMaterial *mCombinedMaterial = nullptr;
    
public:
    Gr3dSceneRayTraceCallBackInfo() noexcept {}
    ~Gr3dSceneRayTraceCallBackInfo() noexcept {}
    
    Gr3dRayResult *rayResult() noexcept;
};



class Gr3dScene : public GrRefOb {
	
	friend class Gr3dMicrophone;
	friend class Gr3dRayResult;

public:
    enum {
        MAX_MATERIAL_COUNT = 100
    };
    
    
private:
    GrRefObList mObjects;
    GrArray<GrAcousticMaterial> *mMaterials = nullptr;

    i32_t mSampleRate = 44100;
    i32_t mRecursionLimit = 32;
    i32_t mMicrophoneCount = 0;
    r64_t mAttenuation = 6.0;                 // Dampening in dB
    r64_t mSpeedOfSound = GR_SPEED_OF_SOUND;
    GrArray<Gr3dRayResult> *mRayResultArray = nullptr;

    i64_t mRayCount = 0;
    i64_t mRayLostCount = 0;
    i64_t mMicrophoneHitCount = 0;
    i32_t mMaxRecursionLevel = 0;
    i32_t mMaxMicrophoneRecursionLevel = 0;
    r64_t mMaxDelayTime = 0.0;
    
    i32_t mNextMaterialIndex = 1;
    
    GrArray<Gr3dAcousticTracingCombinedMaterial> *mCombinedMaterialArray;
    
    GrSignal *_mTempSignal = nullptr;
    GrPartials *_mTempPartials = nullptr;

public:
    Gr3dScene(i32_t sampleRate, i32_t recursionLimit = 32, i32_t capacity = 100) noexcept;
	~Gr3dScene() noexcept;
    
    virtual const char *className() const noexcept override { return "Gr3dScene"; }

    virtual void print(FILE *stream = stdout) const override;

    i32_t sampleRate() const noexcept { return mSampleRate; }
    r64_t attenuation() const noexcept { return mAttenuation; }
    r64_t speedOfSound() const noexcept { return mSpeedOfSound; }
    i32_t recursionLimit() const noexcept { return mRecursionLimit; }
    i64_t microphoneHitCount() const noexcept { return mMicrophoneHitCount; }
    r64_t maxDelayTime() const noexcept { return mMaxDelayTime; }

	void setAttenuation(r64_t attenuation) noexcept { mAttenuation = attenuation; }
	void setSpeedOfSound(r64_t speedOfSound) noexcept { mSpeedOfSound = speedOfSound; }

	
	// Object

    i32_t objectCount() const noexcept { return (i32_t)mObjects.length(); }
    Gr3dObject *objectAtIndex(i32_t index) const noexcept;

    Gr3dObject *addObject(Gr3dObject *object) noexcept;
    Gr3dTriMesh *addTriMesh(i32_t capacity = 32) noexcept;

	
	// Material
		
    i32_t materialCount() const noexcept { return mMaterials ? mMaterials->length() : 0; }
    GrAcousticMaterial *addMaterial() noexcept;
    GrAcousticMaterial *materialAtIndex(i32_t index) const noexcept { return mMaterials ? mMaterials->elementPtrAtIndex(index) : 0; }

    Gr3dRayResult *rayResult(i32_t recursionLevel) const noexcept;

    
    // Combined material
	
    i32_t combinedMaterialIndexForHash(const GrSHA256 &hash) const noexcept;
    Gr3dAcousticTracingCombinedMaterial *addCombinedMaterial(const GrSHA256 &hash, const i32_t *materialHitCounter) noexcept;
    Gr3dAcousticTracingCombinedMaterial *combinedMaterialForHash(const GrSHA256 &hash) noexcept;
    i32_t combinedMaterialCount() const noexcept { return mCombinedMaterialArray ? mCombinedMaterialArray->length() : 0; }
    
    
    // Ray
    
	void resetAudioRayTracer() noexcept;
	void audioTraceRay(Gr3dRay &ray, i32_t recursionLevel, void (*callBackFunction)(Gr3dSceneRayTraceCallBackInfo *info), void *callBackRefCon) noexcept;
};


#endif
