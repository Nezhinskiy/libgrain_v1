//
//  GrRGBLUT1.cpp
//  GrLib
//
//  Created by Roald Christesen on 05.02.14.
//

#include "GrRGBLUT1.h"
#include "GrGradient.h"



GrRGBLUT1::GrRGBLUT1(i32_t resolution) noexcept {

	GR_CLAMP(resolution, MIN_RESOLUTION, MAX_RESOLUTION);

	mResolution = mMaxResolution = 0;
	setResolution(resolution);
}



GrRGBLUT1::~GrRGBLUT1() noexcept {

	free(mSamples);
}



bool GrRGBLUT1::setResolution(i32_t resolution) noexcept {

	GR_CLAMP(resolution, MIN_RESOLUTION, MAX_RESOLUTION);

	if (resolution <= mMaxResolution) {
		mResolution = resolution;
		mMaxIndex = resolution - 1;
	}
	else {

		// Reallocation necessary
		
		i32_t newMaxResolution = GR_IN_RANGE(resolution, MIN_RESOLUTION, MAX_RESOLUTION);
		GrRGB *newSamples = (GrRGB *)realloc(mSamples, sizeof(GrRGB) * newMaxResolution);
		
		if (!newSamples)
			return false;

		for (i32_t i = 0; i < newMaxResolution; i++)
			new (&newSamples[i]) GrRGB();

		mSamples = newSamples;
		mResolution = resolution;
		mMaxResolution = newMaxResolution;
		mMaxIndex = resolution - 1;
	}
	
	return true;
}



bool GrRGBLUT1::shrink() noexcept {

	GrRGB *newSamples = (GrRGB *)realloc(mSamples, sizeof(GrRGB) * mResolution);
	if (!newSamples)
		return false;
	
	mSamples = newSamples;
	mMaxResolution = mResolution;
	
	return true;
}



void GrRGBLUT1::updateByGradient(GrGradient *gradient) noexcept {

	if (!gradient)
		return;

	if (gradient->stopCount() == 1) {
		
		GrRGBA color;
		gradient->colorAtIndex(0, color);
		GrRGB *d = mSamples;
		for (i32_t i = 0; i < mResolution; i++) {
			*d = color;
			d++;
		}
	}
	else if (gradient->stopCount() > 1) {

		i32_t subResolution = 10;

		GrRGB color;
		GrRGB *d = mSamples;

		r32_t lutPos = 0;
		r32_t lutStep = 1.0f / mMaxIndex;
		r32_t lutSubStep = lutStep / subResolution;
		
		for (i32_t i = 0; i < mResolution; i++) {

			lutPos = (r32_t)i / mMaxIndex;
			color.black();

			for (i32_t j = 0; j < subResolution; j++) {
				GrRGBA sampleColor;
				gradient->lookUpColor(lutPos, sampleColor);
				color += sampleColor;
				lutPos += lutSubStep;
			}

			color *= 1.0f / subResolution;
			*d = color;
			d++;
		}
	}
	
	smooth();
}



void GrRGBLUT1::smooth() noexcept {

	if (mResolution < 3)
		return;

	GrRGB *c0 = &mSamples[1];
	GrRGB *c1 = &mSamples[2];
	GrRGB temp0 = mSamples[0];
	for (i32_t i = 1; i < mResolution - 1; i++) {

		GrRGB temp1 = *c1;

		c0->mData[0] = (temp0.mData[0] + c0->mData[0] + c1->mData[0]) / 3;
		c0->mData[1] = (temp0.mData[1] + c0->mData[1] + c1->mData[1]) / 3;
		c0->mData[2] = (temp0.mData[2] + c0->mData[2] + c1->mData[2]) / 3;

		temp0 = temp1;
		c0++; c1++;
	}
}



void GrRGBLUT1::lookUp(r32_t pos, GrRGB &outColor) const noexcept {

	if (pos < 0) {
		outColor = mSamples[0];
		return;
	}

	if (pos > 1) {
		outColor = mSamples[mResolution - 1];
		return;
	}
	
	i32_t index = (i32_t)(pos * mResolution);
	if (index >= mResolution - 1) {
		outColor = mSamples[mResolution - 1];
		return;
	}
	
	outColor.setBlend(mSamples[index], mSamples[index + 1], pos * mResolution - index);
}

