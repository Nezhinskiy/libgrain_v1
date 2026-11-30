//
//  GrMusicSection.cpp
//  GrLib
//
//  Created by Roald Christesen on 18.07.15.
//

#include "GrMusicSection.h"



GrMusicSection::GrMusicSection(i32_t barCount, i16_t beatCount, i16_t beatType) noexcept {

	mBarCount = GR_MAX(barCount, 1);
	mBeatCount = GR_MAX(beatCount, 1);
	mBeatType = GR_MAX(beatType, 2);

	mLength = (i32_t)((i64_t)mBarCount * 64 * mBeatCount / mBeatType);
}


