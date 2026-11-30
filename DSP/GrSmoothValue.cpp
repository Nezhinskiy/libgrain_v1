//
//  GrSmoothValue.cpp
//  GrLib
//
//  Created by Roald Christesen on 17.06.19.
//  Copyright (c) 2019 Roald Christesen. All rights reserved.
//

#include "GrSmoothValue.h"

#include <math.h>




GrSmoothValue::GrSmoothValue(r64_t value, r64_t duration, r64_t fps, r64_t smoothTime, ValueMode valueMode) noexcept {
	
	if (valueMode == ValueMode::Logarithmic)
		value = log(value);
	
	mSmoothedValue = mCurrentValue = mOutValue = mStartValue = mEndValue = value;
	mDuration = duration;
	mFPS = fps;
	mDelta = mDeltaPerSec = 0.0;
	mValueMode = valueMode;

	setSmoothTime(smoothTime);
}



void GrSmoothValue::setValue(r64_t value) noexcept {
	
	setValue(value, mDuration);
}



void GrSmoothValue::setValue(r64_t value, r64_t duration) noexcept {
	
	if (mValueMode == ValueMode::Logarithmic)
		value = log(value);
	
	mStartValue = mCurrentValue;
	mEndValue = value;
	mDuration = duration;
	mDelta = value - mStartValue;
	mDeltaPerSec = mDelta / duration;
}



r64_t GrSmoothValue::getValue(r64_t step) noexcept {
	
	mCurrentValue += mDeltaPerSec * step;
	
	if (mEndValue > mStartValue && mCurrentValue > mEndValue)
		mCurrentValue = mEndValue;
	else if (mEndValue < mStartValue && mCurrentValue < mEndValue)
		mCurrentValue = mEndValue;
	
	mOutValue = _process(mCurrentValue);
	return getValue();
}



r64_t GrSmoothValue::getValue() noexcept {
	
	return mValueMode == ValueMode::Logarithmic ? exp(mOutValue) : mOutValue;
}



void GrSmoothValue::setSmoothTime(r64_t smoothTime) noexcept {
	
	_mA = exp(-M_TAU / (smoothTime * mFPS));
	_mB = 1.0 - _mA;
}



r64_t GrSmoothValue::_process(r64_t value) noexcept {
	
	mSmoothedValue = mSmoothedValue * _mA + value * _mB;
	return mSmoothedValue;
}

