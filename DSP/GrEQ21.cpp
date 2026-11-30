//
//  GrEQ21.mm
//	GrLib
//
//  Created by Roald Christesen on 30.01.18.
//  Copyright 2018 Roald Christesen. All rights reserved.
//

#include "GrEQ21.h"
#include "GrFreqRange.h"



i32_t GrEQ21::gFrequencies[] = {
	20, 28, 40, 57, 80, 113, 160, 226, 320, 453, 640, 905, 1250, 1768, 2500, 3536, 5000, 7071, 10000, 14142, 20000
};



GrEQ21::GrEQ21() noexcept {
	
	for (i32_t i = 0; i < BAND_COUNT; i++)
		mLevels[i] = 1.0;
}



void GrEQ21::setLevel(i32_t bandIndex, r32_t level) noexcept {
	
	if (isBandIndex(bandIndex))
		mLevels[bandIndex] = level;
}



void GrEQ21::addLevel(i32_t bandIndex, r32_t level) noexcept {
	
	if (isBandIndex(bandIndex))
		mLevels[bandIndex] += level;
}



void GrEQ21::mulLevel(i32_t bandIndex, r32_t level) noexcept {
	
	if (isBandIndex(bandIndex))
		mLevels[bandIndex] *= level;
}



void GrEQ21::add(const GrEQ21 &eq) noexcept {
	
	for (i32_t i = 0; i < BAND_COUNT; i++) {
		mLevels[i] += eq.mLevels[i];
	}
}



void GrEQ21::mul(const GrEQ21 &eq) noexcept {
	
	for (i32_t i = 0; i < BAND_COUNT; i++) {
		mLevels[i] *= eq.mLevels[i];
	}
}



void GrEQ21::getFreqRange(i32_t bandIndex, GrFreqRange &outFreqRange) noexcept {
	
	if (bandIndex <= 0) {
		outFreqRange.set(0.0f, gFrequencies[1], gFrequencies[2]);
	}
	else if (bandIndex >= LAST_BAND_INDEX) {
		outFreqRange.set(gFrequencies[LAST_BAND_INDEX - 1], gFrequencies[LAST_BAND_INDEX], 40000.0f);
	}
	else {
		outFreqRange.set(gFrequencies[bandIndex - 1], gFrequencies[bandIndex], gFrequencies[bandIndex + 1]);
	}
}


