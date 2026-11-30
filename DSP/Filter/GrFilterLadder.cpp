//
//  GrFilterLadder.cpp
//  GrLib
//
//  Created by Roald Christesen on 30.09.16.
//

#include "GrFilterLadder.h"
#include "GrAudio.h"



GrFilterLadder::GrFilterLadder(i32_t sampleRate) noexcept : GrFilter(sampleRate) {

	_mHasResonance = true;

	mDrive = 0.0f;
	mSampleRate = sampleRate;

	_m_ipi = 4.0 * std::atan(1.0);
	
	setFreq(1000.0f, 0.0f); 	// normalized cutoff frequency

	reset();
}



GrFilterLadder::~GrFilterLadder() noexcept {
}



void GrFilterLadder::setFreq(r32_t freq, r32_t resonance) noexcept {

	mFreq = GR_IN_RANGE(freq, 10.0f, 12000.0f);

	_m_kf =  mFreq / mSampleRate;
	_m_kfc = _m_kf * 0.5;


	// Frequency & amplitude correction

	_m_kfcr = 1.8730 * (_m_kfc * _m_kfc * _m_kfc) + 0.4955 * (_m_kfc * _m_kfc) - 0.6490 * _m_kfc + 0.9988;
	_m_kacr = -3.9364 * (_m_kfc * _m_kfc) + 1.8409 * _m_kfc + 0.9968;
	_m_k2vg = _m_i2v * (1.0 - std::exp(-2 * _m_ipi * _m_kfcr * _m_kf)); 	// Filter tuning
	
	mResonance = GR_IN_RANGE(resonance, 0.0f, 1.0f) * 0.8f;     // Filter becomes unstable above 0.8
}



void GrFilterLadder::reset() noexcept {

	_m_az1 = 0.0;
	_m_az2 = 0.0;
	_m_az3 = 0.0;
	_m_az4 = 0.0;
	_m_az5 = 0.0;
	_m_ay4 = 0.0;
	_m_amf = 0.0;
}



r32_t GrFilterLadder::process(r32_t input) noexcept {
	
	// Cascade of 4 1st order sections
	
	_m_ay1 = _m_az1 + _m_k2vg * (std::tanh((input - 4 * mResonance * _m_amf * _m_kacr) / _m_i2v) - std::tanh(_m_az1 / _m_i2v));
	_m_az1 = _m_ay1;
	_m_ay2 = _m_az2 + _m_k2vg * (std::tanh(_m_ay1 / _m_i2v) - std::tanh(_m_az2 / _m_i2v));
	_m_az2 = _m_ay2;
	_m_ay3 = _m_az3 + _m_k2vg * (std::tanh(_m_ay2 / _m_i2v) - std::tanh(_m_az3 / _m_i2v));
	_m_az3 = _m_ay3;
	_m_ay4 = _m_az4 + _m_k2vg * (std::tanh(_m_ay3 / _m_i2v) - std::tanh(_m_az4 / _m_i2v));
	_m_az4 = _m_ay4;

	
	// 1/2-sample delay for phase compensation

	_m_amf = (_m_ay4 + _m_az5) * 0.5;
	_m_az5 = _m_ay4;
	

	// Oversampling

	_m_ay1 = _m_az1 + _m_k2vg * (std::tanh((input - 4 * mResonance * _m_amf * _m_kacr) / _m_i2v) - std::tanh(_m_az1 / _m_i2v));
	_m_az1 = _m_ay1;
	_m_ay2 = _m_az2 + _m_k2vg * (std::tanh(_m_ay1 / _m_i2v) - std::tanh(_m_az2 / _m_i2v));
	_m_az2 = _m_ay2;
	_m_ay3 = _m_az3 + _m_k2vg * (std::tanh(_m_ay2 / _m_i2v) - std::tanh(_m_az3 / _m_i2v));
	_m_az3 = _m_ay3;
	_m_ay4 = _m_az4 + _m_k2vg * (std::tanh(_m_ay3 / _m_i2v) - std::tanh(_m_az4 / _m_i2v));
	_m_az4 = _m_ay4;
	_m_amf = (_m_ay4 + _m_az5) * 0.5;
	_m_az5 = _m_ay4;

	return _m_amf;
}

