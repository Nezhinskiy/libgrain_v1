//
//  GrFreqRange.h
//	GrLib
//
//  Created by Roald Christesen on 30.01.18.
//

#ifndef __GrFreqRange_h__
#define __GrFreqRange_h__

#include "Gr.h"



class GrFreqRange {
	
protected:
	r32_t mBandsPerOctave = 2.0f;
	i32_t mBandCount = 11;
	r32_t mBandStartFreq = 20.0f;
	r32_t mBandEndFreq = 20000.0f;
	
	r32_t mLFreq = 100.0f;		// Left
	r32_t mCFreq = 1000.0f;		// Center
	r32_t mRFreq = 5000.0f;		// Right

public:
	GrFreqRange() noexcept {}
	GrFreqRange(r32_t leftFreq, r32_t centerFreq, r32_t rightFreq) noexcept {
		mLFreq = leftFreq;
		mCFreq = centerFreq;
		mRFreq = rightFreq;
	}
	
	
	i32_t getBandCount() const noexcept { return mBandCount; }
	r32_t getLeftFreq() const noexcept { return mLFreq; }
	r32_t getCenterFreq() const noexcept { return mCFreq; }
	r32_t getRightFreq() const noexcept { return mRFreq; }
	
	
	void set(r32_t leftFreq, r32_t centerFreq, r32_t rightFreq) noexcept {
		mLFreq = leftFreq; mCFreq = centerFreq; mRFreq = rightFreq;
	}

	void setUpBands(r32_t bandsPerOctave, r32_t startFreq, r32_t endFreq) noexcept;
	bool setBand(i32_t index) noexcept;
	
	void setBandsPerOctave(r32_t bandsPerOctave) noexcept { mBandsPerOctave = bandsPerOctave; }
	void setCenterFreq(r32_t centerFreq, r32_t octaveRange) noexcept;
};



#endif  /* __GrFreqRange_h__ */
