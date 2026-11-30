//
//  GrFreqRange.cpp
//	GrLib
//
//  Created by Roald Christesen on 30.01.18.
//

#include "GrFreqRange.h"



void GrFreqRange::setUpBands(r32_t bandsPerOctave, r32_t startFreq, r32_t endFreq) noexcept {
	
	mBandsPerOctave = GR_IN_RANGE(bandsPerOctave, 0, 1000);

	mBandStartFreq = GR_IN_RANGE(startFreq, 10, 20000);
	mBandEndFreq = GR_IN_RANGE(endFreq, 10, 20000);
	if (mBandStartFreq > mBandEndFreq)
		Gr::swapReal32(mBandStartFreq, mBandEndFreq);
	
	i32_t bandIndex = 0;
	while (bandIndex < 1000) {
		r32_t a = powf(2, 1.0f / bandsPerOctave);
		r32_t cFreq = startFreq * powf(a, bandIndex);
		if (cFreq > endFreq) {
			mBandCount = bandIndex + 1;
			break;
		}
		bandIndex++;
	}
}



bool GrFreqRange::setBand(i32_t index) noexcept {
	
	if (index < 0 || index > mBandCount)
		return false;
	
	r32_t a = powf(2, 1.0f / mBandsPerOctave);
	mCFreq = mBandStartFreq * powf(a, index);
	mLFreq = mCFreq / a;
	mRFreq = mCFreq * a;
	return true;
}



void GrFreqRange::setCenterFreq(r32_t centerFreq, r32_t octaveRange) noexcept {
	
	GR_CLAMP(octaveRange, 0.01f, 10);
	GR_CLAMP(centerFreq, 0.01f, 20000);
	
	r32_t a = powf(2, octaveRange);
	mCFreq = centerFreq;
	mLFreq = a != 0 ? centerFreq / a : 0;
	mRFreq = centerFreq * a;
}
