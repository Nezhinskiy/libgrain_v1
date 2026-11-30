//
//  GrFilterButterworth.cpp
//  GrLib
//
//  Created by Roald Christesen on 09.06.15.
//

#include "GrFilterButterworth.h"



GrFilterButterworth::GrFilterButterworth(i32_t sampleRate) noexcept : GrFilter(sampleRate) {
	
	setFilterType(FilterType::LowPass);
	reset();
	setFreq(1000);
}



GrFilterButterworth::GrFilterButterworth(i32_t sampleRate, FilterType filterType, r32_t freq) noexcept : GrFilter(sampleRate) {

	setFilterType(filterType);
	reset();
	setFreq(freq);
}



GrFilterButterworth::~GrFilterButterworth() noexcept {
}



const char *GrFilterButterworth::getFilterTypeNamePtr() const noexcept {

	switch (mFilterType) {
		case FilterType::LowPass: return "low pass";
		case FilterType::HighPass: return "high pass";
		case FilterType::BandPass: return "band pass";
		case FilterType::BandStop: return "band stop";
	}

	return "unknown";
}



void GrFilterButterworth::setFilterType(FilterType filterType) noexcept {
	
	mFilterType = filterType;
	
	_mHasRange = false;
	switch (filterType) {
		case FilterType::BandPass:
		case FilterType::BandStop:
			_mHasRange = true;
			break;

		default:
			break;
	}

	mR = 0.0;
	mS = 0.0;
	mA = 0.0;
	mD1 = 0.0;
	mD2 = 0.0;
	mD3 = 0.0;
	mD4 = 0.0;
}



void GrFilterButterworth::setFreq(r32_t freq) noexcept {

	mFreq = Gr::clampReal64(freq, 20.0, 10000.0);
	
	r64_t a = std::tan(_mPiDividedBySampleRate * mFreq);
	r64_t a2 = a * a;

	r64_t s = a2 + a * 2 * M_SIN_45_DEG + 1;

	switch (mFilterType) {

		case FilterType::LowPass:
			mA = a2 / s;
			mD1 = 2.0 * (1.0 - a2) / s;
			mD2 = -(a2 - a * 2 * M_SIN_45_DEG + 1) / s;
			return;

		case FilterType::HighPass:
			mA = 1.0 / s;
			mD1 = 2.0 * (1.0 - a2) / s;
			mD2 = -(a2 - a * 2 * M_SIN_45_DEG + 1 ) / s;
			return;
				
		default:
			break;
	}
}



void GrFilterButterworth::setFreqRange(r32_t lowFreq, r32_t highFreq) noexcept {

	mLowFreq = GR_IN_RANGE(lowFreq, 20.0, 9999.0);
	mHighFreq = GR_IN_RANGE(highFreq, mLowFreq + 1.0, 10000.0);
	

	r64_t p = _mPiDividedBySampleRate * (mHighFreq - mLowFreq);
	
	r64_t a = std::cos(_mPiDividedBySampleRate * (mHighFreq + mLowFreq)) / std::cos(p);
	r64_t a2 = a * a;
	r64_t b = tan(p);
	r64_t b2 = b * b;
	
	r64_t _v1 = b * M_SIN_45_DEG;
	r64_t _v2 = _v1 + _v1;
	r64_t _v3 = a * 4;
	
	r64_t s = 1.0 / (b2 + _v2 + 1.0);
	
	
	switch (mFilterType) {
			
		case FilterType::BandPass:
			mA = b2 * s;
			mD1 = _v3 * (1.0 + _v1) * s;
			mD2 = 2.0 * (b2 - (a2 + a2) - 1.0) * s;
			mD3 = _v3 * (1.0 - _v1) * s;
			mD4 = -(b2 - _v2 + 1.0) * s;
			break;
			
		case FilterType::BandStop:
			mA = s;
			mD1 = _v3 * (1.0 + _v1) * s;
			mD2 = 2.0 * (b2 - (a2 + a2) - 1.0) * s;
			mD3 = _v3 * (1.0 - _v1) * s;
			mD4 = -(b2 - _v2 + 1.0) * s;
			mR = _v3;
			mS = 4.0 * a2 + 2.0;
			break;
			
		default:
			break;
	}
}



void GrFilterButterworth::reset() noexcept {
	
	mW[0] = 0.0;
	mW[1] = 0.0;
	mW[2] = 0.0;
	mW[3] = 0.0;
	mW[4] = 0.0;
}

	
	
r32_t GrFilterButterworth::process(r32_t input) noexcept {
	
	r32_t output;

	switch (mFilterType) {

		case FilterType::LowPass:
			mW[0] = mD1 * mW[1] + mD2 * mW[2] + input;
			output = mA * (mW[0] + (mW[1] + mW[1]) + mW[2]);
			mW[2] = mW[1];
			mW[1] = mW[0];
			break;

		case FilterType::HighPass:
			mW[0] = mD1 * mW[1] + mD2 * mW[2] + input;
			output = mA * (mW[0] - (mW[1] + mW[1]) + mW[2]);
			mW[2] = mW[1];
			mW[1] = mW[0];
			break;
			
		case FilterType::BandPass:
			{
				mW[0] = mD1 * mW[1] + mD2 * mW[2] + mD3 * mW[3] + mD4 * mW[4] + input;
				output = mA * (mW[0] - (mW[2] + mW[2]) + mW[4]);
				mW[4] = mW[3];
				mW[3] = mW[2];
				mW[2] = mW[1];
				mW[1] = mW[0];
			}
			break;
			
		case FilterType::BandStop:
			{
				mW[0] = mD1 * mW[1] + mD2 * mW[2] + mD3 * mW[3] + mD4 * mW[4] + input;
				output = mA * (mW[0] - mR * mW[1] + mS * mW[2]- mR * mW[3] + mW[4]);
				mW[4] = mW[3];
				mW[3] = mW[2];
				mW[2] = mW[1];
				mW[1] = mW[0];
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


