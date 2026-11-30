//
//  GrADSR.h
//  GrLib
//
//  Created by Roald Christesen on 30.11.16.
//

#ifndef __GrADSR_h__
#define __GrADSR_h__

#include "GrRefOb.h"
#include "GrFlags.h"
#include "GrAudio.h"



class GrLUT1;
class GrSignal;



/*
 *	GrADSR
 *
 *	Extended ADSR envelope
 *
 ********************************************************************************/



class GrADSR : public GrRefOb {

public:
	
	enum {
		FLAG_USE_DELAY = 0x1 << 0,
		FLAG_USE_ATTACK = 0x1 << 1,
		FLAG_USE_HOLD = 0x1 << 2,
		FLAG_USE_SUSTAIN = 0x1 << 3,
		FLAG_USE_RELEASE = 0x1 << 4,
		FLAG_ONE_SHOT = 0x1 << 5,
		FLAG_ATTACK_CONVEX = 0x1 << 6,

		DURATION_DELAY = 0,
		DURATION_ATTACK,
		DURATION_HOLD,
		DURATION_DECAY,
		DURATION_RELEASE,
		
		DURATION_COUNT
	};
	
	
	enum class EnvStage {
		Delay = 0,
		Attack,
		Hold,
		Decay,
		Sustain,
		Release,
		Exit
	};

	
protected:

	i32_t mSampleRate = 44100;

	r32_t mDurations[DURATION_COUNT] = { 0.0f, 0.0f, 0.0, 0.25f, 0.25f };	// Durations in seconds
	r32_t mSustain = 0.75f;		// Sustain level [0 - 1]
	GrFlags mFlags = FLAG_USE_ATTACK | FLAG_USE_SUSTAIN | FLAG_USE_RELEASE;
	r32_t mFixDuration = -1.0f;
	r32_t mAttackExponent = 1.0f;
	r32_t mSpeed = 1.0f;
	r32_t mAmount = 1.0f;
	i32_t mGateLength = 0;
	bool mMustUpdate = true;


	r32_t mEffectiveDelay = 0.0f;
	r32_t mEffectiveAttack = 0.0f;
	r32_t mEffectiveHold = 0.0f;
	r32_t mEffectiveDecay = 0.0f;
	r32_t mEffectiveRelease = 0.0f;
	
	i32_t mDelaySampleCount = 0;
	i32_t mAttackSampleCount = 0;
	i32_t mHoldSampleCount = 0;
	i32_t mDecaySampleCount = 0;
	i32_t mSustainSampleCount = 0;
	i32_t mReleaseSampleCount = 0;
	i32_t mTotalSampleCount = 0;
	i32_t mRenderedSampleCount = 0;
	
	r64_t mDecayCoef = 1.0;
	r64_t mReleaseCoef = 1.0;

	r32_t mReleaseStartValue = 0.0f;


public:
	GrADSR() noexcept {}
	GrADSR(i32_t sampleRate) noexcept;
	GrADSR(i32_t sampleRate, r32_t delay, r32_t attack, r32_t hold, r32_t decay, r32_t sustain, r32_t release) noexcept;
	~GrADSR() noexcept;
	
	virtual const char *className() const noexcept { return "GrADSR"; }


	i32_t getSampleRate() const noexcept { return mSampleRate; }

	bool isDurationIndex(i32_t index) const noexcept { return index >= 0 && index < DURATION_COUNT; }
	r32_t getDuration(i32_t index) const noexcept { return isDurationIndex(index) ? mDurations[index] : 0; }

	r32_t getDelay() const noexcept { return getDuration(DURATION_DELAY); }
	r32_t getAttack() const noexcept { return getDuration(DURATION_ATTACK); }
	r32_t getHold() const noexcept { return getDuration(DURATION_HOLD); }
	r32_t getDecay() const noexcept { return getDuration(DURATION_DECAY); }
	r32_t getRelease() const noexcept { return getDuration(DURATION_RELEASE); }

	r32_t getSustain() const noexcept { return mSustain; }

	GrFlags getFlags() const noexcept { return mFlags; }
	r32_t getAttackExponent() const noexcept { return mAttackExponent; }
	r32_t getSpeed() const noexcept { return mSpeed; }
	r32_t getAmount() const noexcept { return mAmount; }
	i32_t getGateLength() const noexcept { return mGateLength; }
	
	r32_t getFixDuration() const noexcept { return mFixDuration; }

	bool isDelayUsed() const noexcept { return mFlags.hasFlag(FLAG_USE_DELAY); }
	bool isAttackUsed() const noexcept { return mFlags.hasFlag(FLAG_USE_ATTACK); }
	bool isHoldUsed() const noexcept { return mFlags.hasFlag(FLAG_USE_HOLD); }
	bool isSustainUsed() const noexcept { return mFlags.hasFlag(FLAG_USE_SUSTAIN); }
	bool isReleaseUsed() const noexcept { return mFlags.hasFlag(FLAG_USE_RELEASE); }
	bool isOneShot() const noexcept { return mFlags.hasFlag(FLAG_ONE_SHOT); }
	bool isAttackConvex() const noexcept { return mFlags.hasFlag(FLAG_ATTACK_CONVEX); }

	bool setSampleRate(i32_t value) noexcept {
		if (value != mSampleRate) {
			mMustUpdate = true;
			mSampleRate = value;
			return true;
		}
		return false;
	}

	bool setDuration(i32_t index, r32_t value) noexcept {
		if (isDurationIndex(index)) {
			if (value < 0)
				value = 0;
			if (value != mDurations[index]) {
				mMustUpdate = true;
				mDurations[index] = value;
				return true;
			}
		}
		return false;
	}


	bool setDelay(r32_t value) noexcept { return setDuration(DURATION_DELAY, value); }
	bool setAttack(r32_t value) noexcept { return setDuration(DURATION_ATTACK, value); }
	bool setHold(r32_t value) noexcept { return setDuration(DURATION_HOLD, value); }
	bool setDecay(r32_t value) noexcept { return setDuration(DURATION_DECAY, value); }
	bool setRelease(r32_t value) noexcept { return setDuration(DURATION_RELEASE, value); }

	bool setSustain(r32_t value) noexcept {
		GR_CLAMP(value, 0, 1);
		if (value != mSustain) {
			mMustUpdate = true;
			mSustain = value;
			return true;
		}
		return false;
	}

	bool setFlags(GrFlags flags) noexcept { return mFlags.set(flags); }

	bool setUseDelay(bool state) noexcept { return mFlags.changeFlags(FLAG_USE_DELAY, state); }
	bool setUseAttack(bool state) noexcept { return mFlags.changeFlags(FLAG_USE_ATTACK, state); }
	bool setUseHold(bool state) noexcept { return mFlags.changeFlags(FLAG_USE_HOLD, state); }
	bool setUseSustain(bool state) noexcept { return mFlags.changeFlags(FLAG_USE_SUSTAIN, state); }
	bool setUseRelease(bool state) noexcept { return mFlags.changeFlags(FLAG_USE_RELEASE, state); }
	bool setOneShot(bool state) noexcept { return mFlags.changeFlags(FLAG_ONE_SHOT, state); }
	void setAttackExponent(r32_t value) noexcept { mAttackExponent = GR_IN_RANGE(value, 1, 10); }
	bool setAttackConvex(bool state) noexcept { return mFlags.changeFlags(FLAG_ATTACK_CONVEX, state); }

	void setSpeed(r32_t value) noexcept {
		GR_CLAMP_MIN(value, FLT_MIN);
		if (value != mSpeed) {
			mSpeed = value;
			mMustUpdate = true;
		}
	}

	void setAmount(r32_t value) noexcept {
		if (value != mAmount) {
			mAmount = value;
			mMustUpdate = true;
		}
	}

	void setGateLength(i32_t gateLength) noexcept {
		if (gateLength != mGateLength) {
			mGateLength = gateLength;
			mMustUpdate = true;
		}
	}

	void setFixDuration(r32_t fixDuration) noexcept { mFixDuration = fixDuration; }
	
	void mustUpdate() noexcept { mMustUpdate = true; }


	const char *getStageName(EnvStage stage) const noexcept;
	i32_t getTotalSampleCount() noexcept { update(); return mTotalSampleCount; }
	i32_t getRenderedSampleCount() noexcept { return mRenderedSampleCount; }

	void update() noexcept;

	gr_err_t fillLUT(GrLUT1 *lut, i32_t length) noexcept;
	gr_err_t fillSignal(GrSignal *signal, i32_t length) noexcept;
	gr_err_t fillData(r32_t *data, i32_t length) noexcept;
};



#endif  /* __GrADSR_h__ */
