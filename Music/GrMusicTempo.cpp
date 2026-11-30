//
//  GrMusicTempo.cpp
//  GrLib
//
//  Created by Roald Christesen on 18.07.15.
//

#include "GrMusicTempo.h"



GrMusicTempo::GrMusicTempo(r64_t pos, r32_t length, GrFix bpm) noexcept : GrMusicItem(0, pos, length) {

	mBPM = bpm;
	mSmoothness = 1.0f;
	mCenter = 0.5f;
}



GrMusicTempo::~GrMusicTempo() noexcept {
}



r32_t GrMusicTempo::getItemRelativePosFromTimingLUTIndex(i32_t timingLUTIndex) const noexcept {
	
	if (timingLUTIndex <= mTimingLUTStartIndex)
		return 0.0f;
	
	if (timingLUTIndex >= mTimingLUTEndIndex)
		return 1.0f;
	
	r64_t itemStartPos = mPos;
	r64_t itemEndPos = mPos + mLength;
	r64_t timingPos = (r64_t)(timingLUTIndex) / mTimingLUTResolution;

	return (r32_t)(timingPos - itemStartPos) / (itemEndPos - itemStartPos);
}



void GrMusicTempo::updateTimingLUTValues(i32_t timingLUTResolution) noexcept {
	
	mTimingLUTResolution = timingLUTResolution;
	mTimingLUTStartIndex = (i32_t)std::round(mPos * timingLUTResolution);
	mTimingLUTEndIndex = (i32_t)std::round((mPos + mLength) * timingLUTResolution);
}


