//
//  Gr3dScene.mm
//  GrLib
//
//  Created by Roald Christesen on 17.01.18.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "Gr3dScene.h"
#include "Gr3dObject.h"
#include "GrAcousticMaterial.h"
#include "Gr3dMicrophone.h"
#include "Gr3dRay.h"
#include "GrAudio.h"
#include "GrApp.h"



Gr3dRayResult *Gr3dSceneRayTraceCallBackInfo::rayResult() noexcept {

    return mScene != nullptr ? mScene->rayResult(mRecursionLevel) : nullptr;
}


Gr3dScene::Gr3dScene(i32_t sampleRate, i32_t recursionLimit, i32_t capacity) noexcept {
    
    mSampleRate = sampleRate;
    mRecursionLimit = GR_MAX(recursionLimit, 2);
    mRayResultArray = new GrArray<Gr3dRayResult>(mRecursionLimit, Gr3dRayResult::_memFunc);
    for (i32_t i = 0; i < mRecursionLimit; i++) {
        auto rayResult = mRayResultArray->addElement();
    }
    
    mObjects.setCapacity(capacity);

    if (GrAcousticMaterial *material = addMaterial()) {
        material->setName("Default");
        material->setReflectionIntensity(1.0);
        material->setReflectionDiffusion(0.1);
    }
    
    mCombinedMaterialArray = new GrArray<Gr3dAcousticTracingCombinedMaterial>(32, Gr3dAcousticTracingCombinedMaterial::_memFunc);
    
    _mTempSignal = new GrSignal(mSampleRate, mSampleRate);
    _mTempPartials = new GrPartials(GrAcousticMaterial::PARTIALS_RESOLUTION);
}



Gr3dScene::~Gr3dScene() noexcept {

    // Realease other data

    delete mMaterials;
    delete mRayResultArray;
    delete mCombinedMaterialArray;
    delete _mTempSignal;
    delete _mTempPartials;
}



void Gr3dScene::print(FILE *stream) const {
    
    fprintf(stream, "Gr3dScene\n");

    fprintf(stream, "  mRecursionDepth: %d\n", mRecursionLimit);
    fprintf(stream, "  mMicrophoneCount: %d\n", mMicrophoneCount);
    fprintf(stream, "  mAttenuation: %f\n", mAttenuation);
    fprintf(stream, "  mSpeedOfSound: %f\n", mSpeedOfSound);
    
    fprintf(stream, "  objectCount: %d\n", objectCount());
    fprintf(stream, "  mMicrophoneCount: %d\n", mMicrophoneCount);
    fprintf(stream, "  materialCount: %d\n", materialCount());

    fprintf(stream, "  mRayCount: %lld\n", mRayCount);
    fprintf(stream, "  mRayLostCount: %lld\n", mRayLostCount);

    fprintf(stream, "  mMicrophoneHitCount: %lld\n", mMicrophoneHitCount);
    fprintf(stream, "  mMaxRecursionLevel: %d\n", mMaxRecursionLevel);
    fprintf(stream, "  mMaxMicrophoneRecursionLevel: %d\n", mMaxMicrophoneRecursionLevel);
    fprintf(stream, "  maxDelayTime: %f\n", mMaxDelayTime);
}



Gr3dObject *Gr3dScene::objectAtIndex(i32_t index) const noexcept {

	return (Gr3dObject *)mObjects.refAtIndex(index);
}



Gr3dObject *Gr3dScene::addObject(Gr3dObject *object) noexcept {

	if (object) {
		
		if (object->isMicrophone()) {
			((Gr3dMicrophone *)object)->setChannel(mMicrophoneCount++);
		}
		
        if (mObjects.addRefOb(object) != Gr::SUCCESS) {
            delete object;
            return nullptr;
        }
    }
	
	return object;
}



Gr3dTriMesh *Gr3dScene::addTriMesh(i32_t capacity) noexcept {
    
    if (auto triMesh = new Gr3dTriMesh(capacity)) {
        if (addObject(triMesh) != nullptr)
            return triMesh;
    }

    return nullptr;
}



GrAcousticMaterial *Gr3dScene::addMaterial() noexcept {
	
    GrAcousticMaterial *material = nullptr;
	
    if (!mMaterials)
        mMaterials = new GrArray<GrAcousticMaterial>(16, GrAcousticMaterial::_memFunc);

    if (mMaterials) {
        if ((material = mMaterials->addElement())) {
            material->_init(mNextMaterialIndex++);
        }
    }

    return material;
}



Gr3dRayResult *Gr3dScene::rayResult(i32_t recursionLevel) const noexcept {

	return recursionLevel >= 0 && recursionLevel < mRecursionLimit ? mRayResultArray->elementPtrAtIndex(recursionLevel) : nullptr;
}



i32_t Gr3dScene::combinedMaterialIndexForHash(const GrSHA256 &hash) const noexcept {
    
    GrArrayIterator<Gr3dAcousticTracingCombinedMaterial> iterator(mCombinedMaterialArray);
    while (auto combinedMaterial = iterator.next()) {
        if (combinedMaterial->mHash.same(hash))
            return iterator.index();
    }

    return -1;
}



Gr3dAcousticTracingCombinedMaterial *Gr3dScene::addCombinedMaterial(const GrSHA256 &hash, const i32_t *materialHitCounter) noexcept {

    if (auto combinedMaterial = mCombinedMaterialArray->addElement()) {

        combinedMaterial->_init();
        combinedMaterial->mHash = hash;

        //

        _mTempPartials->setAmplitudes(1);
        _mTempPartials->setAmplitudeAtIndex(0, 0);

        for (i32_t i = 0; i < materialCount(); i++) {
            if (materialHitCounter[i] > 0) {
                if (auto material = materialAtIndex(i)) {
                    if (material->mReflectionPartials) {
                        for (i32_t partialIndex = 1; partialIndex < GrAcousticMaterial::PARTIALS_RESOLUTION; partialIndex++) {
                            r32_t scale = std::pow(material->mReflectionPartials->amplitudeAtIndex(partialIndex), materialHitCounter[i]);
                            _mTempPartials->scaleAmplitudeAtIndex(partialIndex, scale);
                        }
                    }
                }
                else {
                    // TODO: Count errors
                }
            }
        }

        _mTempSignal->clear();
        _mTempSignal->setSampleReal32(0, GrAcousticMaterial::IMPULSE_LENGTH / 2, 1);
        _mTempPartials->setAmplitudeAtIndex(0, 0);
        _mTempSignal->applyFilterFFT(_mTempPartials, GrAcousticMaterial::IMPULSE_LENGTH);
//        _mTempSignal->normalize();
        _mTempSignal->readSamples(0, 0, GrAcousticMaterial::IMPULSE_LENGTH, GrDataType::Real32, combinedMaterial->mSamples);
//        _mTempSignal->writeFile(GrApp::getDesktopDirPath() + "/acoustic_ir/" + mCombinedMaterialArray->length() + ".aiff", 0, 1024);
        
        return combinedMaterial;
    }
    else {
        return nullptr;
    }
}



Gr3dAcousticTracingCombinedMaterial *Gr3dScene::combinedMaterialForHash(const GrSHA256 &hash) noexcept {
    
    GrArrayIterator<Gr3dAcousticTracingCombinedMaterial> iterator(mCombinedMaterialArray);
    while (auto combinedMaterial = iterator.next()) {
        if (combinedMaterial->mHash.same(hash))
            return combinedMaterial;
    }

    return nullptr;
}


 
void Gr3dScene::resetAudioRayTracer() noexcept {
	
    mRayCount = 0;
    mRayLostCount = 0;
    mMicrophoneHitCount = 0;
    mMaxRecursionLevel = 0;
    mMaxMicrophoneRecursionLevel = 0;
    mMaxDelayTime = 0.0;

	
    i32_t n = objectCount();
	for (i32_t i = 0; i < n; i++) {
        Gr3dObject *object = objectAtIndex(i);
		object->resetRayTracer();
 	}
}



void Gr3dScene::audioTraceRay(Gr3dRay &ray, i32_t recursionLevel, void (*callBackFunction)(Gr3dSceneRayTraceCallBackInfo *info), void *callBackRefCon) noexcept {

    if (recursionLevel >= mRecursionLimit)
        return;

    mRayCount++;

    ray.mRecursionLevel = recursionLevel;

    
    i32_t n = objectCount();
    for (i32_t i = 0; i < n; i++) {
		
        // Find the nearest intersecting object

        if (Gr3dObject *object = objectAtIndex(i))
            object->intersect(ray);
	}

    
    if (Gr3dObject *hitObject = ray.hitObject()) {
		
        ray._update();

        if (auto rayResult = mRayResultArray->elementPtrAtIndex(recursionLevel)) {
            rayResult->setHit(this, ray);
            
        }
		
		if (hitObject->isMicrophone()) {

            Gr3dMicrophone *mic = (Gr3dMicrophone *)hitObject;
			if (recursionLevel || mic->doesDetectFirstHit()) {
				
				if (recursionLevel > mMaxMicrophoneRecursionLevel)
                    mMaxMicrophoneRecursionLevel = recursionLevel;

                mMicrophoneHitCount++;
 
				if (callBackFunction) {

                    Gr3dSceneRayTraceCallBackInfo info;
 					info.mScene = this;
					info.mObject = hitObject;
					info.mRecursionLevel = recursionLevel;
					info.mRefCon = callBackRefCon;
                    
					// Compute total ray length from source to microphone


                    i32_t materialHitCounter[Gr3dScene::MAX_MATERIAL_COUNT]; // TODO: Check!!!!
                    //i32_t materialHitCounter[materialCount()]; // TODO: Check!!!!
                    memset(materialHitCounter, 0, sizeof(i32_t) * materialCount());

                    info.mTotalRayLength = 0.0;
                    i32_t rayDepth = recursionLevel;
                    if (auto rayResult = mRayResultArray->elementPtrAtIndex(recursionLevel)) {
                        if (auto ray = rayResult->ray()) {
                            do {
                                if (ray->mMaterialIndex < 0 || ray->mMaterialIndex >= materialCount()) {
                                    // TODO: Error!!!!!
                                }
                                info.mTotalRayLength += ray->mLength;
                                materialHitCounter[ray->mMaterialIndex]++;
                                rayDepth--;
                                ray = ray->preRay();
                            } while (ray);
                        }
                    }


                    info.mMaterialHash = GrSHA256(materialHitCounter, sizeof(i32_t) * materialCount());
                    auto m = combinedMaterialForHash(info.mMaterialHash);
                    if (!m) {
                        m = addCombinedMaterial(info.mMaterialHash, materialHitCounter);
                    }
                    if (m) {
                        info.mCombinedMaterial = m;
                    }
                    else {
                        // TODO: ERROR!!!!!
                    }
                    
                    info.mHitLevel = GrAudio::amplitudeAttenuation(mAttenuation, info.mTotalRayLength);
                    info.mDelayTime = info.mTotalRayLength / mSpeedOfSound;
                    if (info.mDelayTime > mMaxDelayTime)
                        mMaxDelayTime = info.mDelayTime;
								
					callBackFunction(&info);
				}
			}
		}
		
        if (recursionLevel > mMaxRecursionLevel)
            mMaxRecursionLevel = recursionLevel;

        if (ray.attenuation() > 0.1) {  // TODO: Wheich level here?
            
            GrVec3d normal = hitObject->normalAtPos(ray);
            
            r64_t diffusion = 0.0;
            GrAcousticMaterial *material = materialAtIndex(hitObject->materialIndex(ray.mHitFacetIndex));
            if (material)
                diffusion = material->mReflectionDiffusion;
            
            Gr3dRay reflectedRay;
            ray.reflect(normal, diffusion, reflectedRay);
            
            audioTraceRay(reflectedRay, recursionLevel + 1, callBackFunction, callBackRefCon);
        }
	}
	else {
        mRayLostCount++;
	}
}
