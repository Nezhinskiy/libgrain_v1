//
//  GrLevelCurve.mm
//  GrLib
//
//  Created by Roald Christesen on 28.12.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//

#include "GrLevelCurve.h"
#include "GrBezier.h"
#include "GrVec2.h"



GrLevelCurve::GrLevelCurve() {
	reset();
}



GrLevelCurve::~GrLevelCurve() {
}



void GrLevelCurve::reset() {
	
	mY0 = 0.0f;
	mX1 = 0.3333f;
	mY1 = 0.3333f;
	mX2 = 0.6667f;
	mY2 = 0.6667f;
	mY3 = 1.0f;
	mAmount = 1.0f;
}



void GrLevelCurve::setCurve(GrLevelCurve *curve) {

	if (!curve)
		reset();
	else
		*this = *curve;
}



GrVec2f GrLevelCurve::getPoint(i32_t index) {

	switch (index) {
		case 0: return GrVec2f(0.0f, mY0);
		case 1: return GrVec2f(mX1, mY1);
		case 2: return GrVec2f(mX2, mY2);
		case 3: return GrVec2f(1.0f, mY3);
	}
	
	return GrVec2f();
}



bool GrLevelCurve::resetPoint(i32_t index) {

	bool modified = false;

	switch (index) {

		case 0:
			modified = mY0 != 0.0f;
			mY0 = 0.0f;
			break;
		case 1:
			modified = mX1 != 0.3333f || mY1 != 0.3333f;
			mX1 = mY1 = 0.3333f;
			break;
		case 2:
			modified = mX2 != 0.6667f || mY2 != 0.6667f;
			mX2 = mY2 = 0.6667f;
			break;
		case 3:
			modified = mY3 != 1.0f;
			mY3 = 1.0f;
			break;
	}

	return modified;
}




/*
 *	GrLevelCurveComputer
 *
 ********************************************************************************/



GrLevelCurveComputer::GrLevelCurveComputer(i32_t resolution) {

	mCurve.reset();
	
	mResolution = GR_MAX(resolution, 64);
	mMaxIndex = mResolution - 1;

	mSamples = (r32_t *)malloc((size_t)mResolution * sizeof(r32_t));
	mAccumulationSamples = nullptr;
	mBezierSamples = (GrVec2f *)malloc((size_t)mResolution * sizeof(GrVec2f));

	mMustUpdateSamples = true;
}



GrLevelCurveComputer::~GrLevelCurveComputer() {

	free(mSamples);
	free(mAccumulationSamples);
	free(mBezierSamples);
}



void GrLevelCurveComputer::setCurve(GrLevelCurve *curve) {

	if (curve)
		mCurve = *curve;
	else
		mCurve.reset();
	
	mMustUpdateSamples = true;
}



void GrLevelCurveComputer::combineCurve(GrLevelCurve *curve) {

	_storeSamplesForAccumulation();

	setCurve(curve);
	_updateSamples();
	_combine();
}



r32_t GrLevelCurveComputer::lookUp(r32_t t) {
	return lookUp(t, mSamples);
}



r32_t GrLevelCurveComputer::lookUp(r32_t t, r32_t *samples) {

	_updateSamples();

	if (t <= 0.0f)
		return samples[0];
	if (t >= 1.0f)
		return samples[mMaxIndex];

	
	r32_t realIndex = t * mMaxIndex;
	int index = (i32_t)realIndex;
	if (index >= mMaxIndex)
		return samples[mMaxIndex];

	
	r32_t f1 = realIndex - index;
	r32_t f0 = 1.0f - f1;

	return f0 * samples[index] + f1 * samples[index + 1];
}



r32_t *GrLevelCurveComputer::buildLUT(r32_t *lut, i32_t resolution) {

	if (resolution < 1)
		return lut;

	if (!lut) {
		lut = (r32_t *)malloc((size_t)resolution * sizeof(r32_t));
		if (!lut)
			return nullptr;
	}
	
	i32_t maxIndex = resolution - 1;

	for (i32_t i = 0; i < resolution; i++)
		lut[i] = lookUp((r32_t)i / maxIndex);
	
	return lut;
}



void GrLevelCurveComputer::_updateSamples() {

	if (!mMustUpdateSamples)
		return;
	
	
	// Update bezier samples

	GrBezier bezier;
	bezier.set(0.0f, mCurve.mY0, mCurve.mX1, mCurve.mY1, mCurve.mX2, mCurve.mY2, 1.0f, mCurve.mY3);
	
	bezier.mPoints[0].mY = bezier.mPoints[0].mX + mCurve.mAmount * (bezier.mPoints[0].mY - bezier.mPoints[0].mX);
	bezier.mPoints[1].mY = bezier.mPoints[1].mX + mCurve.mAmount * (bezier.mPoints[1].mY - bezier.mPoints[1].mX);
	bezier.mPoints[2].mY = bezier.mPoints[2].mX + mCurve.mAmount * (bezier.mPoints[2].mY - bezier.mPoints[2].mX);
	bezier.mPoints[3].mY = bezier.mPoints[3].mX + mCurve.mAmount * (bezier.mPoints[3].mY - bezier.mPoints[3].mX);

	for (i32_t i = 0; i < mResolution; i++) {
		r32_t t = (r32_t)i / mMaxIndex;
		mBezierSamples[i] = bezier.sample(t);
	}

	
	// Update final value samples
	
	for (i32_t i = 0; i < mResolution; i++) {
		r32_t t = (r32_t)i / mMaxIndex;
		mSamples[i] = _bezierLookUp(t);
	}

	mMustUpdateSamples = false;
}



r32_t GrLevelCurveComputer::_bezierLookUp(r32_t t) {

	if (!mBezierSamples)
		return 0.0f;
	
	if (t <= 0.0f)
		return mBezierSamples[0].mY;
	
	if (t >= 1.0f)
		return mBezierSamples[mMaxIndex].mY;
	
	for (i32_t i = 0; i < mResolution - 1; i++) {

		if (t >= mBezierSamples[i].mX && t <= mBezierSamples[i + 1].mX) {

			r32_t length = mBezierSamples[i + 1].mX - mBezierSamples[i].mX;
			r32_t f0 = (t - mBezierSamples[i].mX) / length;
			r32_t f1 = 1.0f - f0;
			
			return f0 * mBezierSamples[i + 1].mY + f1 * mBezierSamples[i].mY;
		}
	}
	
	return mBezierSamples[mMaxIndex].mY;
}



void GrLevelCurveComputer::_storeSamplesForAccumulation() {

	_updateSamples();
	
	if (!mAccumulationSamples)
		mAccumulationSamples = (r32_t *)malloc((size_t)mResolution * sizeof(r32_t));

	memcpy(mAccumulationSamples, mSamples, (size_t)mResolution * sizeof(r32_t));
}



void GrLevelCurveComputer::_combine() {

	for (i32_t i = 0; i < mResolution; i++)
		mSamples[i] = lookUp(mSamples[i], mAccumulationSamples);
}



