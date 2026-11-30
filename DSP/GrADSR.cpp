//
//  GrADSR.cpp
//  GrLib
//
//  Created by Roald Christesen on 30.11.16.
//

#include "GrADSR.h"
#include "GrLUT1.h"
#include "GrSignal.h"
#include "GrAudio.h"



GrADSR::GrADSR(i32_t sampleRate) noexcept : GrRefOb() {
	
	mSampleRate = sampleRate;
}



GrADSR::GrADSR(i32_t sampleRate, r32_t delay, r32_t attack, r32_t hold, r32_t decay, r32_t sustain, r32_t release) noexcept : GrRefOb() {

	mSampleRate = sampleRate;
	mDurations[DURATION_DELAY] = delay;
	mDurations[DURATION_ATTACK] = attack;
	mDurations[DURATION_HOLD] = hold;
	mDurations[DURATION_DECAY] = decay;
	mDurations[DURATION_RELEASE] = release;

	mSustain = sustain;
}



GrADSR::~GrADSR() noexcept {
}



const char *GrADSR::getStageName(EnvStage stage) const noexcept {
	
	static const char *stageNames[] = { "Delay", "Attack", "Hold", "Decay", "Sustain", "Release", "Exit" };
	return ((i32_t)stage >= 0 && stage <= EnvStage::Exit) ? stageNames[(i32_t)stage] : "Unknown";
}



void GrADSR::update() noexcept {

	if (mMustUpdate) {

		mEffectiveDelay = isDelayUsed() ? mDurations[DURATION_DELAY] : 0;
		mEffectiveAttack = isAttackUsed() ? mDurations[DURATION_ATTACK] : 0;
		mEffectiveHold = isHoldUsed() ? mDurations[DURATION_HOLD] : 0;
		mEffectiveDecay = mDurations[DURATION_DECAY];
		mEffectiveRelease = isReleaseUsed() ? mDurations[DURATION_RELEASE] : mEffectiveDecay;

		r32_t sustain = isSustainUsed() ? mSustain : 0;

		if (isOneShot()) {
			sustain = 0;
			mGateLength = INT_MAX;
		}


		if (mFixDuration > FLT_EPSILON) {
			sustain = 0;
			mGateLength = INT_MAX;
			r32_t totalSeconds = mEffectiveDelay + mEffectiveAttack + mEffectiveHold + mEffectiveDecay;
			if (totalSeconds > FLT_EPSILON) {
				r32_t f = mFixDuration / totalSeconds;
				mEffectiveDelay *=f;
				mEffectiveAttack *=f;
				mEffectiveHold *=f;
				mEffectiveDecay *=f;
			}
		}
		
		mEffectiveDelay *= mSpeed;
		mEffectiveAttack *= mSpeed;
		mEffectiveHold *= mSpeed;
		mEffectiveDecay *= mSpeed;
		mEffectiveRelease *= mSpeed;

		mDelaySampleCount = mEffectiveDelay * mSampleRate;
		mAttackSampleCount = 0;
		mHoldSampleCount = 0;
		mDecaySampleCount = 0;
		mSustainSampleCount = 0;
		mReleaseSampleCount = 0;
		
		
		mDecayCoef = GrSignal::releaseCoef(1, 0, GrAudio::gEnvelopeMinLevel, mSampleRate, mEffectiveDecay);
		if (isReleaseUsed())
			mReleaseCoef = GrSignal::releaseCoef(1, 0, GrAudio::gEnvelopeMinLevel, mSampleRate, mEffectiveRelease);
		else
			mReleaseCoef = mDecayCoef;


		r64_t effectiveDecaySampleCount = GrSignal::releaseLength(1, sustain, GrAudio::gEnvelopeMinLevel, mDecayCoef);


        // Find the stage, where the note is released
	
		EnvStage stage = EnvStage::Delay;
		i32_t gateRest = mGateLength;
		mReleaseStartValue = 0;

		if (gateRest > mDelaySampleCount) {
			gateRest -= mDelaySampleCount;
			mAttackSampleCount = mEffectiveAttack * mSampleRate;
			if (mAttackSampleCount > 0 && gateRest <= mAttackSampleCount) {
				stage = EnvStage::Attack;
				r64_t e = isAttackConvex() ? mAttackExponent : 1.0 / mAttackExponent;
				mReleaseStartValue = std::pow((r64_t)gateRest / mAttackSampleCount, e);
				mAttackSampleCount = gateRest;
			}
			else {
				gateRest -= mAttackSampleCount;
				mHoldSampleCount = mEffectiveHold * mSampleRate;
				if (gateRest <= mHoldSampleCount) {
					stage = EnvStage::Hold;
					mReleaseStartValue = 1;
					mHoldSampleCount = gateRest;
				}
				else {
					gateRest -= mHoldSampleCount;
					mDecaySampleCount = effectiveDecaySampleCount;
					if (gateRest <= mDecaySampleCount) {
						stage = EnvStage::Decay;
						
						mReleaseStartValue = GrSignal::releaseValue(1, mDecayCoef, gateRest);
						mDecaySampleCount = gateRest;
					}
					else {
						gateRest -= mDecaySampleCount;
						if (!isSustainUsed() || gateRest < 1 || sustain < FLT_MIN) {
							stage = EnvStage::Release;
						}
						else {
							stage = EnvStage::Sustain;
							mReleaseStartValue = sustain;
							mSustainSampleCount = gateRest;
						}
					}
				}
			}
		}

		
		mReleaseSampleCount = (i32_t)GrSignal::releaseLength(mReleaseStartValue, 0, GrAudio::gEnvelopeMinLevel, mReleaseCoef);

		mTotalSampleCount = mDelaySampleCount + mAttackSampleCount + mHoldSampleCount + mDecaySampleCount + mSustainSampleCount + mReleaseSampleCount;
			
		mMustUpdate = false;
	}
}



gr_err_t GrADSR::fillLUT(GrLUT1 *lut, i32_t length) noexcept {
	
	gr_err_t errCode = Gr::SUCCESS;

	try {
        Gr::exc(!lut, Gr::ERR_NULL_DATA);

		update();

		if (lut->setResolution(mTotalSampleCount) != Gr::SUCCESS)
            Gr::exc(Gr::ERR_MEM_CANT_GROW);
			
		errCode = fillData(lut->getSamplesPtr(), length);
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	
	return errCode;
}



gr_err_t GrADSR::fillSignal(GrSignal *signal, i32_t length) noexcept {

	gr_err_t errCode = Gr::SUCCESS;

	try {
        Gr::exc(!signal, Gr::ERR_NULL_DATA);
			
		update();

		if (signal->growIfNeeded(mTotalSampleCount) != Gr::SUCCESS)
            Gr::exc(Gr::ERR_MEM_CANT_GROW);
			
		errCode = fillData(signal->dataPtrReal32(), length);
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}
	
	return errCode;
}



gr_err_t GrADSR::fillData(r32_t *data, i32_t length) noexcept {

    // TODO: Possible a bug inside here!
    
	gr_err_t errCode = Gr::SUCCESS;

    mRenderedSampleCount = 0;
    if (length < 1)
        return errCode;
    
	try {
		
        Gr::exc(!data, Gr::ERR_NULL_DATA);
			
		r32_t *d = data;
		r32_t currentValue = 0;

		i32_t restLength = length;


		// Delay

		if (mDelaySampleCount > 0) {
			i32_t n = GR_MIN(restLength, mDelaySampleCount);
			Gr::clear(d, n);
			d += mDelaySampleCount;

			mRenderedSampleCount += n;
			restLength -= mDelaySampleCount;
            
            Gr::exc(restLength < 1, Gr::SUCCESS);
		}

		
		// Attack
		
		if (mAttackSampleCount > 0) {
			r64_t t = 0.0;
			r64_t tStep = 1.0 / (mEffectiveAttack * mSampleRate);
			i32_t n = GR_MIN(restLength, mAttackSampleCount);

			if (mAttackExponent > 1.0f + FLT_EPSILON) {
				r64_t e = isAttackConvex() ? mAttackExponent : 1.0 / mAttackExponent;
				for (i32_t i = 0; i < n; i++) {
					*d++ = std::pow(t, e);
					t += tStep;
				}
			}
			else {
				for (i32_t i = 0; i < n; i++) {
					*d++ = t;
					t += tStep;
				}
			}
			currentValue = d[-1];

			mRenderedSampleCount += n;
			restLength -= mAttackSampleCount;

            Gr::exc(restLength < 1, Gr::SUCCESS);
		}
		else
			currentValue = 1;


		// Hold
			
		if (mHoldSampleCount > 0) {
			i32_t n = GR_MIN(restLength, mHoldSampleCount);
			Gr::setReal32(d, n, 1, currentValue);
			d += mHoldSampleCount;

			mRenderedSampleCount += n;
			restLength -= mHoldSampleCount;

            Gr::exc(restLength < 1, Gr::SUCCESS);
		}


		// Decay
			
		if (mDecaySampleCount > 0) {
			r64_t v = currentValue;
			r64_t coef = mDecayCoef;
			i32_t n = GR_MIN(restLength, mDecaySampleCount);
			for (i32_t i = 0; i < n; i++) {
				if (v < GrAudio::gEnvelopeMinLevel) {
					mRenderedSampleCount += i;
                    Gr::exc(Gr::SUCCESS);
				}
				*d++ = v;
				v *= coef;
			}
				
			currentValue = d[-1];
			
			mRenderedSampleCount += n;
			restLength -= mDecaySampleCount;
            
            Gr::exc(restLength < 1, Gr::SUCCESS);
		}
		

		// Sustain

		if (mSustainSampleCount > 0) {
			i32_t n = GR_MIN(restLength, mSustainSampleCount);
			Gr::setReal32(d, n, 1, currentValue);
			d += mSustainSampleCount;
			
			mRenderedSampleCount += n;
			restLength -= mSustainSampleCount;

            Gr::exc(restLength < 1, Gr::SUCCESS);
		}


		// Release
			
		if (mReleaseSampleCount > 0) {
			r64_t v = currentValue;
			r64_t coef = mReleaseCoef;
			i32_t n = GR_MIN(restLength, mReleaseSampleCount);
			for (i32_t i = 0; i < n; i++) {
				if (v < GrAudio::gEnvelopeMinLevel) {
					mRenderedSampleCount += i;
                    Gr::exc(Gr::SUCCESS);
				}
				*d++ = v;
				v *= coef;
			}
			mRenderedSampleCount += n;
		}
	}
	catch (gr_err_t excValue) {
		errCode = excValue;
	}

	
	if (errCode == Gr::SUCCESS) {
        Gr::scaleReal32(data, mRenderedSampleCount, mAmount);
	}


	return errCode;
}
