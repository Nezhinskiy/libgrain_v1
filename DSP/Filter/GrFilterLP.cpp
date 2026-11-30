//
//  GrFilterLP.cpp
//  GrLib
//
//  Created by Roald Christesen on 09.09.15.
//

#include "GrFilterLP.h"
#include "GrAudio.h"



GrFilterLP::GrFilterLP(i32_t sampleRate) noexcept : GrFilter(sampleRate) {

	_mHasResonance = true;
	setFreq(8000.0f);
	reset();
}



GrFilterLP::~GrFilterLP() noexcept {
}



void GrFilterLP::setFreq(r32_t freq, r32_t resonance) noexcept {

	mFreq = GR_IN_RANGE(freq, 20.0f, 15000.0f);
	mResonance = GR_IN_RANGE(resonance, 0.0f, 1.0f);

	r64_t c = (mFreq + mFreq) / mSampleRate;
	_m_p = c * (1.8 - 0.8 * c);
	_m_k = 2.0 * std::sin(c * M_PI * 0.5) - 1.0;
	r64_t t1 = (1.0 - _m_p) * 1.386249;
	r64_t t2 = 12.0 + t1 * t1;
	r64_t t1_6 = 6.0 * t1;
	
	_m_q = mResonance * (t2 + t1_6) / (t2 - t1_6) * 0.65;
}



void GrFilterLP::reset() noexcept {
	
	memset(_m_stage, 0, sizeof(_m_stage));
	memset(_m_delay, 0, sizeof(_m_delay));
}



r32_t GrFilterLP::process(r32_t input) noexcept {

	r64_t x = input - _m_q * _m_stage[3];
	
	
	// Four cascaded one-pole filters (bilinear transform)
	
	_m_stage[0] = x * _m_p + _m_delay[0] * _m_p - _m_k * _m_stage[0];
	_m_stage[1] = _m_stage[0] * _m_p + _m_delay[1] * _m_p - _m_k * _m_stage[1];
	_m_stage[2] = _m_stage[1] * _m_p + _m_delay[2] * _m_p - _m_k * _m_stage[2];
	_m_stage[3] = _m_stage[2] * _m_p + _m_delay[3] * _m_p - _m_k * _m_stage[3];
	
	
	// Clipping band-limited sigmoid

	_m_stage[3] -= (_m_stage[3] * _m_stage[3] * _m_stage[3]) / 6.0;
	
	_m_delay[0] = x;
	_m_delay[1] = _m_stage[0];
	_m_delay[2] = _m_stage[1];
	_m_delay[3] = _m_stage[2];

    if (mInverted) {
        return -_m_stage[3];
    }
    else {
        return _m_stage[3];
    }
}
