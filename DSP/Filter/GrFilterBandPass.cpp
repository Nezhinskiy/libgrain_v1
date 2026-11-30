//
//  GrFilterBandPass.cpp
//  GrLib
//
//  Created by Roald Christesen on 07.09.17.
//

#include "GrFilterBandPass.h"



GrFilterBandPass::GrFilterBandPass(i32_t sampleRate) noexcept : GrFilter(sampleRate) {
	
	setFilterType(FilterType::BandPass1);
	reset();
	setFreq(100.0f, 200.0f);
}



GrFilterBandPass::GrFilterBandPass(i32_t sampleRate, FilterType filterType, r32_t lowFreq, r32_t highFreq) noexcept : GrFilter(sampleRate) {

	setFilterType(filterType);
	reset();
	setFreqRange(lowFreq, highFreq);
}



GrFilterBandPass::~GrFilterBandPass() noexcept {
}



const char *GrFilterBandPass::getFilterTypeNamePtr() const noexcept {

	switch (mFilterType) {
		case FilterType::BandPass1: return "band pass 1";
	}

	return "unknown";
}



void GrFilterBandPass::setFilterType(FilterType filterType) noexcept {
	
	_mHasRange = true;
	mFilterType = filterType;
	reset();
}



void GrFilterBandPass::setFreqRange(r32_t lowFreq, r32_t highFreq) noexcept {

	mLowFreq = GR_IN_RANGE(lowFreq, 20.0, 9999.0);
	mHighFreq = GR_IN_RANGE(highFreq, mLowFreq + 1, 10000.0);
	

	switch (mFilterType) {
			
		case FilterType::BandPass1:
			{
				r64_t bw = (mHighFreq - mLowFreq);
				r64_t cf = bw * 0.5 + mLowFreq;
				r64_t ny = mSampleRate * 0.49;
				if (cf < 20.0)
					cf = 20;
				else if (cf > ny)
					cf = ny;
	
				_m_b2 = std::exp(-2 * _mPiDividedBySampleRate * bw);
				_m_b1 = (-4.0 * _m_b2) / (1.0 + _m_b2) * std::cos(M_TAU * cf / mSampleRate);
				_m_a1 = 1.0 - std::sqrt(_m_b2);
			}
			break;
			
			
		default:
			break;
	}
}



void GrFilterBandPass::reset() noexcept {

	_m_x1 = _m_x2 = _m_y1 = _m_y2 = 0.0;
}



r32_t GrFilterBandPass::process(r32_t input) noexcept {
	
	r32_t output = input;

	switch (mFilterType) {

		case FilterType::BandPass1:
			{
				r64_t temp = (_m_a1 * input) - (_m_a1 * _m_x2) - (_m_b1 * _m_y1) - (_m_b2 * _m_y2);
				_m_x2 = _m_x1;
				_m_x1 = input;
				_m_y2 = _m_y1;
				_m_y1 = temp;
				output = temp;
			}
			break;
	}

    if (mInverted) {
        return input - output;
    }
    else {
        return output;
    }
}


