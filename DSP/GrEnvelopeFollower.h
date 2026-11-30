//
//  GrEnvelopeFollower.h
//  GrLib
//
//  Created by Roald Christesen on 22.05.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrEnvelopeFollower_h__
#define __GrEnvelopeFollower_h__

#include "GrRefOb.h"



class GrSignal;
class GrFilter;



class GrEnvelopeFollower : public GrRefOb {

protected:
	i32_t mSampleRate = 44100;
	r32_t mAttackTime = 0.005f;			// Seconds
	r32_t mReleaseTime = 0.05f;			// Seconds
	i32_t mDataLength = 0;
	r32_t *mData = nullptr;
	i32_t mEnvelopeLength = 0;
	
	GrSignal *mDataA = nullptr;


public:
	GrEnvelopeFollower(i32_t sampleRate, i32_t bufferLength) noexcept;
	~GrEnvelopeFollower() noexcept;
	

	i32_t getSampleRate() const noexcept { return mSampleRate; }
	r32_t getAttackTime() const noexcept { return mAttackTime; }
	r32_t getReleaseTime() const noexcept { return mReleaseTime; }
	r32_t getValue(i32_t index) const noexcept;

	void setSampleRate(i32_t sampleRate) noexcept { mSampleRate = Gr::clampInt32(sampleRate, 1, INT32_MAX); }
	void setAttackTime(r32_t time) noexcept { mAttackTime = MAX(time, 0.0001f); }
	void setReleaseTime(r32_t time) noexcept { mReleaseTime = MAX(time, 0.0001f); }
	

	gr_err_t growIfNeeded(i32_t length) noexcept;
	
	gr_err_t compute(GrSignal *signal, i32_t channel, i32_t offset, i32_t length) noexcept;
	r32_t normalize() noexcept;
	gr_err_t applyFilter(GrFilter *filter) noexcept;
};



#endif
