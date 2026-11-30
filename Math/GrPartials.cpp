//
//  GrPartials.cpp
//  GrLib
//
//  Created by Roald Christesen on 24.03.14.
//

#include "GrPartials.h"

#include "Gr.h"
#include "GrAudio.h"
#include "GrFreqRange.h"
#include "GrLUT1.h"
#include "GrBezier.h"
#include "GrBezierValueCurve.h"
#include "GrFFT.h"



GrPartials::GrPartials(i32_t resolution) noexcept : GrRefOb() {
		
	mResolution = resolution;

	mDataSize = (size_t)resolution * sizeof(r32_t) * 2;
	mAmplitudeData = (r32_t *)malloc(mDataSize);
	mPhaseData = &mAmplitudeData[resolution];
	mUseExternMem = false;

	clear();
}



GrPartials::GrPartials(i32_t resolution, r32_t *mem) noexcept {

	mResolution = resolution;
	
	mDataSize = sizeof(r32_t) * mResolution * 2;
	mAmplitudeData = mem;
	mPhaseData = &mAmplitudeData[resolution];
	mUseExternMem = true;
	
	clear();
}



GrPartials::GrPartials(const GrPartials &partials) noexcept : GrRefOb() {

	mResolution = partials.mResolution;
	mAmplitudeData = (r32_t *)malloc(sizeof(r32_t) * mResolution * 2);
	mPhaseData = &mAmplitudeData[mResolution];

	for (i32_t i = 0; i < mResolution; i++) {
		mAmplitudeData[i] = partials.mAmplitudeData[i];
		mPhaseData[i] = partials.mPhaseData[i];
	}

	mUseExternMem = false;
}



GrPartials::~GrPartials() noexcept {

	if (!mUseExternMem)
		free(mAmplitudeData);
}



void GrPartials::partialAtIndex(i32_t index, r32_t &outAmplitude, r32_t &outPhase) const noexcept {

	if (isPartial(index)) {
		outAmplitude = mAmplitudeData[index];
		outPhase = mPhaseData[index];
	}
}



r32_t GrPartials::amplitudeAtIndex(i32_t index) const noexcept {

	return isPartial(index) ? mAmplitudeData[index] : 0;
}



r32_t GrPartials::amplitudeLerpAtIndex(r32_t index) const noexcept {

    if (index <= 0)
        return mAmplitudeData[0];
    if (index >= (mResolution - 1))
        return mAmplitudeData[mResolution - 1];

    i32_t i0 = (i32_t)index;
    i32_t i1 = i0 + 1;
    r32_t f1 = index - i0;
    r32_t f0 = 1.0f - f1;

    return mAmplitudeData[i0] * f0 + mAmplitudeData[i1] * f1;
}



r32_t GrPartials::amplitudeLerpNormalizedAtIndex(r32_t t) const noexcept {

    return amplitudeLerpAtIndex(t * (mResolution - 1));
}



void GrPartials::scaleAmplitudeAtIndex(i32_t index, r32_t scale) noexcept {
	
	if (isPartial(index))
		mAmplitudeData[index] *= scale;
}



r32_t GrPartials::phaseAtIndex(i32_t index) const noexcept {
	
	return isPartial(index) ? mPhaseData[index] : 0;
}



r32_t GrPartials::valueAtIndex(i32_t index, i16_t mode) const noexcept {
	
	return isPartial(index) ? (mode == MODE_AMPLITUDE ? mAmplitudeData[index] : mPhaseData[index]) : 0;
}



void GrPartials::clear() noexcept {
	
	if (hasData()) {
		for (i32_t i = 0; i < mResolution; i++) {
			mAmplitudeData[i] = 0;
			mPhaseData[i] = 0;
		}
	}
}



void GrPartials::clearAmplitudes() noexcept {
	
	setAmplitudes(0);
}



void GrPartials::setAmplitudes(r32_t value) noexcept {
	
	if (hasData()) {
		for (i32_t i = 0; i < mResolution; i++) {
			mAmplitudeData[i] = value;
		}
	}
}



void GrPartials::clearPhases() noexcept {
	
	setPhases(0);
}



void GrPartials::setPhases(r32_t value) noexcept {
	
	if (hasData()) {
		for (i32_t i = 0; i < mResolution; i++) {
			mAmplitudeData[i] = value;
		}
	}
}



void GrPartials::sawtooth() noexcept {
	
	if (hasData()) {
		mAmplitudeData[0] = 0;
		mPhaseData[0] = 0;
		for (i32_t i = 1; i < mResolution; i++) {
			mAmplitudeData[i] = 1.0f / i;
			mPhaseData[i] = 0;
		}
	}
}



void GrPartials::square() noexcept {
	
	if (hasData()) {
		mAmplitudeData[0] = 1;
		mPhaseData[0] = 0;
		for (i32_t i = 1; i < mResolution; i++) {
			mAmplitudeData[i] = i % 2 ? 1 / i : 0;
			mPhaseData[i] = 0;
		}
	}
}



void GrPartials::setValueAtIndex(i32_t index, r32_t value, i16_t mode) noexcept {
	
	if (mode == MODE_AMPLITUDE)
		setAmplitudeAtIndex(index, value);
	else
		setPhaseAtIndex(index, value);
}



r32_t GrPartials::maxAmplitude() const noexcept {

	r32_t max = 0;
	
	for (i32_t i = 0; i < mResolution; i++) {
		r32_t a = mAmplitudeData[i];
		if (a > max)
			max = a;
	}

	return max;
}



void GrPartials::setPartialAtIndex(i32_t index, r32_t amplitude, r32_t phase) noexcept {
	
	if (isPartial(index)) {
		setAmplitudeAtIndex(index, amplitude);
		setPhaseAtIndex(index, phase);
	}
}



void GrPartials::setPartialsInRange(i32_t startIndex, i32_t endIndex, r32_t amplitude, r32_t phase) noexcept {
	
    startIndex = Gr::clampInt32(startIndex, 0, mResolution - 1);
    endIndex = Gr::clampInt32(endIndex, startIndex, mResolution - 1);

	for (i32_t i = startIndex; i <= endIndex; i++) {
		setAmplitudeAtIndex(i, amplitude);
		setPhaseAtIndex(i, phase);
	}
}



void GrPartials::setAllPartials(r32_t amplitude, r32_t phase) noexcept {
	
	for (i32_t i = 0; i < mResolution; i++) {
		setAmplitudeAtIndex(i, amplitude);
		setPhaseAtIndex(i, phase);
	}
}



void GrPartials::setAmplitudeAtIndex(i32_t index, r32_t value) noexcept {
	
	if (isPartial(index))
		mAmplitudeData[index] = value;
}



void GrPartials::setAmplitudesInRange(i32_t startIndex, i32_t endIndex, r32_t value) noexcept {
	
    startIndex = Gr::clampInt32(startIndex, 0, mResolution - 1);
    endIndex = Gr::clampInt32(endIndex, startIndex, mResolution - 1);

	for (i32_t i = startIndex; i <= endIndex; i++)
		mAmplitudeData[i] = value;
}



void GrPartials::setAllAmplitudes(r32_t value) noexcept {
	
	for (i32_t i = 0; i < mResolution; i++)
		mAmplitudeData[i] = value;
}



void GrPartials::setAllAmplitudes(const r32_t *values) noexcept {
	
	if (values) {
		for (i32_t i = 0; i < mResolution; i++)
			mAmplitudeData[i] = values[i];
	}
}



void GrPartials::addAmplitudeAtIndex(i32_t index, r32_t value) noexcept {
	
	if (isPartial(index))
		mAmplitudeData[index] = mAmplitudeData[index] + value;
}



void GrPartials::setPhaseAtIndex(i32_t index, r32_t value) noexcept {
	
	if (isPartial(index))
		mPhaseData[index] = Gr::wrappedReal32(value, -M_PI, M_PI);
}



void GrPartials::rotatePhaseAtIndex(i32_t index, r32_t amount) noexcept {
	
	if (isPartial(index))
		mPhaseData[index] = Gr::wrappedReal32(mPhaseData[index] + amount, -M_PI, M_PI);
}



void GrPartials::setPhasesInRange(i32_t startIndex, i32_t endIndex, r32_t value) noexcept {
	
    startIndex = Gr::clampInt32(startIndex, 0, mResolution - 1);
    endIndex = Gr::clampInt32(endIndex, startIndex, mResolution - 1);
	value = Gr::wrappedReal32(value, -M_PI, M_PI);

	for (i32_t i = startIndex; i <= endIndex; i++)
		mPhaseData[i] = value;
}



void GrPartials::setAllPhases(r32_t value) noexcept {
	
    value = Gr::clampReal32(value, -M_PI, M_PI);

	for (i32_t i = 0; i < mResolution ; i++)
		mPhaseData[i] = value;
}



bool GrPartials::set(const GrPartials *partials) noexcept {
	
    if (partials) {
        i32_t n = GR_MIN(mResolution, partials->mResolution);
        for (i32_t i = 0; i < n; i++) {
            mAmplitudeData[i] = partials->mAmplitudeData[i];
            mPhaseData[i] = partials->mPhaseData[i];
        }
        
        return true;
    }
    else
        return false;
}



inline void complex_mult(r32_t ar, r32_t ai, r32_t br, r32_t bi, r32_t &outR, r32_t &outI) {
	
	outR =  (ar * br) + (ai * bi * -1.0);
	outI =  ar * bi + ai * br;
}



bool GrPartials::mul(const GrPartials *partials) noexcept {
	
    if (partials) {
        i32_t n = GR_MIN(mResolution, partials->mResolution);
        for (i32_t i = 0; i < n; i++)
            mAmplitudeData[i] *= partials->mAmplitudeData[i];
        return true;
    }
    else
        return false;
}



bool GrPartials::complexMultiply(const GrPartials *partials) noexcept {

    if (partials) {
        r32_t *ar = mAmplitudeData;
        r32_t *ai = mPhaseData;
        r32_t *br = partials->mAmplitudeData;
        r32_t *bi = partials->mPhaseData;
        
        i32_t n = GR_MIN(mResolution, partials->mResolution);
        for (i32_t i = 0; i < n; i++) {
            r32_t rr =  (ar[i] * br[i]) + (ai[i] * bi[i] * -1.0);
            r32_t ri =  ar[i] * bi[i] + ai[i] * br[i];
            ar[i] = rr;
            ai[i] = ri;
        }
        
        return true;
    }
    else
        return false;
}



bool GrPartials::add(const GrPartials *partials) noexcept {
	
    if (partials) {
        i32_t n = GR_MIN(mResolution, partials->mResolution);
        for (i32_t i = 0; i < n; i++)
            mAmplitudeData[i] += partials->mAmplitudeData[i];
        
        return true;
    }
    else
        return false;
}



bool GrPartials::octaveUp() noexcept {

	// TODO: ... test!

	for (i32_t i = mResolution - 1; i > 1; i--) {
		if (!(i % 2)) {
			i32_t j = i / 2;
			mAmplitudeData[i] = mAmplitudeData[j];
			mPhaseData[i] = mPhaseData[j];
		}
		else {
			mAmplitudeData[i] = 0;
			mPhaseData[i] = 0;
		}
	}

	mAmplitudeData[1] = 0;
	mPhaseData[1] = 0;
	
	return true;
}



bool GrPartials::interpolate(i32_t firstIndex, i32_t lastIndex, i16_t mode) noexcept {

	if (firstIndex < 0 || firstIndex > mResolution || lastIndex < 0 || lastIndex > mResolution)
		return false;

	if (firstIndex > lastIndex)
		Gr::swapInt32(firstIndex, lastIndex);
		
	r32_t firstValue = valueAtIndex(firstIndex, mode);
	r32_t lastValue = valueAtIndex(lastIndex, mode);

	for (i32_t i = firstIndex + 1; i < lastIndex; i++) {
		r32_t f = (r32_t)(i - firstIndex) / (lastIndex - firstIndex);
		r32_t v = firstValue + f * (lastValue - firstValue);
		setValueAtIndex(i, v, mode);
	}

	return true;
}



void GrPartials::normalizeAmplitude() noexcept {

	r32_t max = maxAmplitude();

	if (max > FLT_MIN) {
		r32_t f = 1.0f / max;
	
		for (i32_t i = 0; i < mResolution; i++)
			mAmplitudeData[i] *= f;
	}
}



void GrPartials::setByFreqRange(const GrFreqRange &freqRange, i32_t sampleRate, r32_t amount) noexcept {

	r64_t rootFreq = (r64_t)sampleRate / mResolution / 2;
	r64_t highFreq = rootFreq * (mResolution - 1);

	r64_t lPos = Gr::freqToPos(freqRange.getLeftFreq(), rootFreq, highFreq, 0, 1);
	r64_t cPos = Gr::freqToPos(freqRange.getCenterFreq(), rootFreq, highFreq, 0, 1);
	r64_t rPos = Gr::freqToPos(freqRange.getRightFreq(), rootFreq, highFreq, 0, 1);
	

	// Create LUT on stack
	
	i32_t lutLength = 1024;
	r32_t lutMem[GrLUT1::getMemLength(lutLength)];
	GrLUT1 lut(lutLength, lutMem);

	lut.setBezierValues(GrBezier::SegmentMode::SCurve, 0, 1, (r32_t)lPos, (r32_t)cPos, 1024, 0.1f);
	lut.setBezierValues(GrBezier::SegmentMode::SCurve, 1, 0, (r32_t)cPos, (r32_t)rPos, 1024, 0.1f);

	setAmplitudeAtIndex(0, 0);

	for (i32_t i = 1; i < mResolution; i++) {
		r64_t freq = rootFreq * i;
		r64_t pos = Gr::freqToPos(freq, rootFreq, highFreq, 0, 1);
		r32_t value = lut.lookUp((r32_t)pos);
		setAmplitudeAtIndex(i, GrAudio::amplitudeFromLevel(value * amount));
//		setAmplitude(i, value * amount);	// TODO: Which one is correct?
	}
}



void GrPartials::setByBezierValueCurve(GrBezierValueCurve *bezierValueCurve, i32_t sampleRate, r32_t amount, r32_t shift) noexcept {
	
    if (!bezierValueCurve)
        return;
    
    r64_t rootFreq = (r64_t)sampleRate / mResolution / 2;
    r64_t highFreq = rootFreq * (mResolution - 1);

    setAmplitudeAtIndex(0, 0);

    for (i32_t i = 1; i < mResolution; i++) {
        r64_t freq = rootFreq * i;
        freq = GrAudio::freqFromPitch(GrAudio::pitchFromFreq(freq) + shift);
        r64_t pos = Gr::freqToPos(freq, rootFreq, highFreq, 0, 1);
        r32_t value = bezierValueCurve->lookUp(pos, 1024);
        setAmplitudeAtIndex(i, GrAudio::amplitudeFromLevel(value * amount));
//		setAmplitude(i, value * amount);	// TODO: Which one is correct?
    }
}



void GrPartials::setByEQ21(const GrEQ21 &eq) noexcept {
	
    
    
	// TODO: Implement
}

