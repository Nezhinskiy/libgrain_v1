//
//  GrFilterAllPass.cpp
//  GrLib
//
//  Created by Roald Christesen on 16.09.15.
//

#include "GrFilterAllPass.h"
#include "GrAudio.h"



GrFilterAllPass::GrFilterAllPass(i32_t sampleRate) noexcept : GrFilter(sampleRate) {

	setFreq(8000.0f);
	setFeedback(1.0f, false);
    setStageCount(2);
	setInverted(false);

	reset();
}



GrFilterAllPass::~GrFilterAllPass() noexcept {
}



void GrFilterAllPass::setFreq(r32_t freq) noexcept {
    
    mFreq = Gr::clampReal32(freq, 10.0f, _mNyquistFreq);
	r32_t a = (M_PI * mFreq) / mSampleRate;
	_mCoef = (1.0f - a) / (1.0f + a);
}



void GrFilterAllPass::setStageCount(i32_t stageCount) noexcept {
	
	mStageCount = Gr::clampInt32(stageCount, 2, 10) & (~0x1);   // Must be an even number!
}



void GrFilterAllPass::setFeedback(r32_t amount, bool phaseInverted) noexcept {

	mFeedbackAmount = amount;
	mFeedbackPhaseInverted = phaseInverted;

	_mFeedbackF = phaseInverted ? -amount : amount;
	_mFeedbackFlag = amount > FLT_MIN;
}



void GrFilterAllPass::reset() noexcept {

	for (i32_t i = 0; i < 10; i++) {
		_mLx[i] = 0.0f;
		_mLy[i] = 0.0f;
	}
}



r32_t GrFilterAllPass::process(r32_t input) noexcept {

	r32_t value = input;
	r32_t output;
	

    if (_mFeedbackFlag) {
        value += _mFeedbackF * _mLy[mStageCount - 1];
    }
	
	for (i32_t i = 1; i < mStageCount; i++) {
		_mLy[i] = _mCoef * (_mLy[i] + value) - _mLx[i];
		_mLx[i] = value;
		value = _mLy[i];
	}

    if (mInverted) {
        output = input - _mLy[1];
    }
    else {
        output = input + _mLy[1];
    }

    // return GR_IS_NAN(output) ? 0.0f : output;    // Todo: Eventually check for NaN?

    return output;
}
