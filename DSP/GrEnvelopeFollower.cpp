//
//  GrEnvelopeFollower.mm
//  GrLib
//
//  Created by Roald Christesen on 22.05.14.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#include "GrEnvelopeFollower.h"
#include "GrSignal.h"
#include "GrRingBuffer.h"
#include "GrFilter.h"



GrEnvelopeFollower::GrEnvelopeFollower(i32_t sampleRate, i32_t bufferLength) noexcept : GrRefOb() {

	mSampleRate = sampleRate;

	growIfNeeded(bufferLength);
}



GrEnvelopeFollower::~GrEnvelopeFollower() noexcept {

	free(mData);
}



r32_t GrEnvelopeFollower::getValue(i32_t index) const noexcept {

	return index < 0 || index >= mDataLength ? 0.0f : mData[index];
}



gr_err_t GrEnvelopeFollower::growIfNeeded(i32_t length) noexcept {
	
	if (length > mDataLength) {

		r32_t *newData = (r32_t *)realloc(mData, length * sizeof(r32_t));
		if (!newData)
			return Gr::ERR_MEM_CANT_ALLOCATE;
		
		mData = newData;
		mDataLength = length;
	}

	return Gr::SUCCESS;
}



gr_err_t GrEnvelopeFollower::compute(GrSignal *signal, i32_t channel, i32_t offset, i32_t length) noexcept {

	gr_err_t result = Gr::SUCCESS;


	try {
		
		if (!signal)
			GR_THROW(Gr::ERR_NULL_DATA);

		if (!signal->hasChannel(channel))
			GR_THROW(Gr::ERR_AUDIO_CHANNEL_OUT_OF_RANGE);

		if (!signal->dataTypeIsReal32())
			GR_THROW(Gr::ERR_UNSUPPORTED_DATA_TYPE);

		mEnvelopeLength = signal->clampOffsetAndLength(offset, length);
		if (mEnvelopeLength < 1)
			GR_THROW(Gr::SUCCESS);
		
		gr_err_t errCode = growIfNeeded(mEnvelopeLength);
		if (errCode)
			GR_THROW(errCode);


		r64_t attackCoef = exp(log(0.01) / (mAttackTime * mSampleRate));
		r64_t releaseCoef = exp(log(0.01) / (mReleaseTime * mSampleRate));
		r64_t envelope = 0.0f;
		
		r32_t *s = signal->getDataPtrReal32(channel, offset);
		size_t sStep = signal->getSampleStep();
		for (i32_t i = 0; i < length; i++) {
			
			r32_t sample = *s;
			r64_t v = sample < 0.0f ? -sample : sample;	// fabsf(sampleValue);
		 	if (v > envelope)
				mData[i] = envelope = attackCoef * (envelope - v) + v;
			else
				mData[i] = envelope = releaseCoef * (envelope - v) + v;
			s += sStep;
		}
		
		return Gr::SUCCESS;
	}
	catch (gr_err_t excValue) {
		
		result = excValue;
	}
	

	return result;
}



r32_t GrEnvelopeFollower::normalize() noexcept {

	r32_t max = 0.0f;
	r32_t *p = mData;
	for (i32_t i = 0; i < mEnvelopeLength; i++) {
		if (*p > max)
			max = *p;
		p++;
	}
	
	if (max > FLT_EPSILON) {
		r32_t scale = 1.0f / max;
		r32_t *p = mData;
		for (i32_t i = 0; i < mEnvelopeLength; i++) {
			*p *= scale;
			p++;
		}
	}
	
	return max;
}



gr_err_t GrEnvelopeFollower::applyFilter(GrFilter *filter) noexcept {

	if (!mData)
		return Gr::ERR_NO_DATA;

	if (!filter)
		return Gr::ERR_BAD_ARGS;

	r32_t *p = mData;
	for (i32_t i = 0; i < mEnvelopeLength; i++) {
		*p = filter->process(*p);
		p++;
	}
	
	return Gr::SUCCESS;
}


