//
//  GrTapTempo.h
//  GrLib
//
//  Created by Roald Christesen on 17.06.19.
//  Copyright (c) 2019 Roald Christesen. All rights reserved.
//

#ifndef __GrTapTempo_h__
#define __GrTapTempo_h__

#include "Gr.h"
#include "GrTimeStamp.h"
#include <math.h>



class GrTapTempo {
	
protected:
	i32_t mIndex = 0;
	GrTimeStamp mTimeStamp[4];
	GrTimeStamp mThreshold;
	r32_t mBPM = 120.0f;
	

public:
	GrTapTempo() noexcept : GrTapTempo(120.0f, 5.0f) {}
	GrTapTempo(r32_t bpm, r32_t threshold) noexcept {

		mBPM = bpm < 0.000001f ? 0.000001f : bpm;
		for (i32_t i = 0; i < 4; i++)
			mTimeStamp[i] = 0;
		mThreshold.setSeconds(threshold);
	}
		
	
	i32_t tap(GrTimeStamp &timeStamp) noexcept {
			
		r64_t seconds = 0.0;
		i32_t n = 0;
		GrTimeStamp ts1 = mTimeStamp[mIndex] = timeStamp;

		for (i32_t i = 1; i < 4; i++) {
			GrTimeStamp ts2 = _getTimeStamp(-i);
			if (ts2 == ts1)
				break;
			GrTimeStamp tDiff = (ts1 - ts2);
			if (tDiff > mThreshold)
				break;
			seconds += tDiff.seconds();
			n++;
			ts1 = ts2;
		}
		
		mIndex = (mIndex + 1) & 0x3;
		if (n < 1 || seconds <= 0.0)
			return 0;
		
		mBPM = 1.0 / (seconds / n) * 60.0;
		return n;
	}
		
	
	r32_t getBPM() noexcept { return mBPM; }

	GrTimeStamp _getTimeStamp(i32_t index) noexcept { return mTimeStamp[(mIndex + index) & 0x3]; }
};



#endif
