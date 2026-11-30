//
//  GrWeightedSamples.cpp
//  GrLib
//
//  Created by Roald Christesen on 19.03.15.
//

#include "GrWeightedSamples.h"

#include "GrBezier.h"
#include <float.h>



GrWeightedSamples::GrWeightedSamples(i32_t resolution) noexcept {

	GR_CLAMP(resolution, MIN_RESOLUTION, MAX_RESOLUTION);

	mResolution = 0;
	mMaxResolution = 0;
	mSamples = nullptr;
	mWeights = nullptr;

	gr_err_t errCode = setResolution(resolution);
	if (errCode) {
		printf("errCode: %d\n", errCode);	// TODO:!!!!!
		NSBeep();
	}
	
	mUseExternMem = false;
}



GrWeightedSamples::GrWeightedSamples(i32_t resolution, r32_t *mem) noexcept {

	mResolution = resolution;
	mMaxResolution = resolution;
	mSamples = mem;
	mWeights = &mem[resolution];
	mUseExternMem = true;
}



GrWeightedSamples::~GrWeightedSamples() noexcept {

	if (!mUseExternMem)
		free(mSamples);
}



gr_err_t GrWeightedSamples::setResolution(i32_t resolution) noexcept {
	
	if (resolution == mResolution)
		return Gr::SUCCESS;		// Nothing changed, simply return

	if (resolution < 1)
		return ERR_RESOLUTION_NOT_ALLOWED;
	
	if (mUseExternMem && resolution > mMaxResolution)
		return ERR_RESOLUTION_NOT_ALLOWED;		// External memory can not grow


	if (resolution <= mMaxResolution) {

		// Requested resolution is lesser than current resolution
		
		mResolution = resolution;
		return Gr::SUCCESS;
	}


	// Memory must grow
	
	gr_err_t errCode = Gr::ERR_NONE;
	
	r32_t *newSamples = nullptr;
	
	if (!mSamples)
		newSamples = (r32_t *)malloc(sizeof(r32_t) * 2 * resolution);
	else
		newSamples = (r32_t *)realloc(mSamples, sizeof(r32_t) * 2 * resolution);

	if (newSamples) {
		mSamples = newSamples;
		mWeights = &newSamples[resolution];
		mResolution = resolution;
		mMaxResolution = resolution;
	}
	else
		errCode = Gr::ERR_MEM_CANT_ALLOCATE;
	
	return errCode;
}



void GrWeightedSamples::clear() noexcept {
	
	Gr::clear(mSamples, mResolution * 2);
}



void GrWeightedSamples::setSample(i32_t index, r32_t value) noexcept {
	
	if (mSamples && index >= 0 && index < mResolution)
		mSamples[index] = value;
}



r32_t GrWeightedSamples::getSample(i32_t index) const noexcept {
	
	return mSamples && index >= 0 && index < mResolution ? mSamples[index] : 0;
}



void GrWeightedSamples::setWeight(i32_t index, r32_t weight) noexcept {
	
	if (mWeights && index >= 0 && index < mResolution)
		mWeights[index] = weight;
}



void GrWeightedSamples::addSample(r32_t value, i32_t index, i32_t resolution) noexcept {
	
	if (mWeights && mSamples && index >= 0 && index < resolution) {

		r32_t t = (r32_t)index / resolution;
		r32_t realIndex = t * mResolution;
		i32_t index1 = std::floor(realIndex);
		i32_t index2 = index1 + 1;
		
		r32_t f2 = realIndex - index1;
		r32_t f1 = 1.0f - f2;

		if (index1 >= 0 && index1 < mResolution) {
			mSamples[index1] += f1 * value;
			mWeights[index1] += f1;
		}

		if (index2 >= 0 && index2 < mResolution) {
			mSamples[index2] += f2 * value;
			mWeights[index2] += f2;
		}
	}
}



void GrWeightedSamples::addWeightedSample(i32_t index, r32_t value, r32_t weight) noexcept {

	if (mSamples && mWeights && index >= 0 && index < mResolution) {
	
		mSamples[index] += value;
		mWeights[index] += weight;
	}
}




r32_t GrWeightedSamples::getWeight(i32_t index) const noexcept {

	return mWeights && index >= 0 && index < mResolution ? mWeights[index] : 0;
}



void GrWeightedSamples::getMinMaxY(r32_t *outMinY, r32_t *outMaxY) const noexcept {

	r32_t min = FLT_MAX;
	r32_t max = -FLT_MAX;

	if (mSamples) {
		r32_t *s = mSamples;
		for (i32_t i = 0; i < mResolution; i++) {
			min = GR_MIN(min, *s);
			max = GR_MAX(max, *s);
			s++;
		}
	}
	
	if (outMinY)
		*outMinY = min;

	if (outMaxY)
		*outMaxY = max;
}



r32_t GrWeightedSamples::lookUp(r32_t t) const noexcept {

	r32_t pos = t * mResolution;
	i32_t index0 = std::floor(pos);
	i32_t index1 = index0 + 1;
	r32_t f1 = pos - index0;
	r32_t f0 = 1.0f - f1;
	
	if (index0 < 0)
		return mSamples[0];
	
	if (index0 >= mResolution)
		return mSamples[mResolution - 1];
	
	if (index0 >= 0 && index0 < mResolution) {
		if (index1 > mResolution - 1)
			return mSamples[mResolution - 1];
		return f0 * mSamples[index0] + f1 * mSamples[index1];
	}
	
	return 0;
}



void GrWeightedSamples::addBezier(const GrBezier &bezier, i32_t bezierResolution) noexcept {

	if (!mSamples)
		return;
	
	for (i32_t i = 0; i <= bezierResolution; i++) {

		GrVec2d sample = bezier.sample((r32_t)i / bezierResolution);
		
		r32_t t = sample.mX * mResolution;
		i32_t index1 = std::floor(t);
		i32_t index2 = index1 + 1;
		r32_t f2 = t - index1;
		r32_t f1 = 1.0f - f2;
		
		if (index1 >= 0 && index1 < mResolution) {
			mSamples[index1] += f1 * sample.mY;
			mWeights[index1] += f1;
		}
		
		if (index2 >= 0 && index2 < mResolution) {
			mSamples[index2] += f2 * sample.mY;
			mWeights[index2] += f2;
		}
	}
}



void GrWeightedSamples::finish() noexcept {

	if (!mSamples)
		return;


	// Normalize

	for (i32_t i = 0; i < mResolution; i++) {
		mSamples[i] = mWeights[i] > 0 ? mSamples[i] /= mWeights[i] : FLT_MAX;
	}


	// Fill missing values

	i32_t n = 0;
	i32_t prevIndex = -1;

	for (i32_t i = 0; i < mResolution; i++) {

		if (mSamples[i] == FLT_MAX) {	// Missing value
			if (n == 0)
				prevIndex = i - 1;
			n++;
		}
		else if (n > 0) {
			r64_t value = mSamples[prevIndex];
			r64_t step = (mSamples[i] - value) / (n + 2);
			for (i32_t j = 0; j < n; j++) {
				value += step;
				mSamples[prevIndex + 1 + j] = value;
			}
		
			n = 0;
			prevIndex = -1;
		}
	}

	if (prevIndex >= 0) {
		for (i32_t i = prevIndex + 1; i < mResolution; i++)
		mSamples[i] = mSamples[prevIndex];
	}
}
