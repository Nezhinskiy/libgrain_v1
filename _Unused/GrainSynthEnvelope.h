//
//  GrainSynthEnvelope.h
//  GrainLib
//
//  Created by Roald Christesen on 09.09.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef GrainSynthEnvelope_h
#define GrainSynthEnvelope_h



#include "GrainMem.h"
#include "Grain.h"
#include "GrainRefOb.h"



class GrainLUT1;
class GrainBezierCurve;



/*
 *	GrainSynthEnvelope
 *
 *	Envelope with delay, initial, attack, hold, decay, sustain and release
 *
 ********************************************************************************/

class GrainSynthEnvelope : public GrainRefOb
{
public:
	enum
	{
		STATE_DELAY = 0,
		STATE_INITIAL,
		STATE_ATTACK,
		STATE_HOLD,
		STATE_DECAY,
		STATE_SUSTAIN,
		STATE_RELEASE
	};
	
	enum
	{
		TIME_DELAY = 0,
		TIME_INITAL,
		TIME_ATTACK,
		TIME_HOLD,
		TIME_DECAY,
		TIME_RELEASE,
		
		TIME_COUNT
	};

	enum
	{
		LEVEL_INITIAL = 0,
		LEVEL_ATTACK1,
		LEVEL_ATTACK2,
		LEVEL_SUSTAIN,
		LEVEL_RELEASE,
		
		LEVEL_COUNT
	};

	enum
	{
		CURVE_INITIAL = 0,
		CURVE_ATTACK,
		CURVE_DECAY,
		CURVE_RELEASE,
		
		CURVE_COUNT
	};

	
private:
	real32_t times[TIME_COUNT];
	real32_t levels[LEVEL_COUNT];
	real32_t curveScales[CURVE_COUNT];
	real32_t curveExponents[CURVE_COUNT];
	
	int32_t minGateSampleCount;
	int32_t fadeInSampleCount;
	int32_t fadeOutSampleCount;

	
public:
	GrainSynthEnvelope();
	~GrainSynthEnvelope();
	
	
	void initParameters();

	real32_t getTime(int32_t index);
	real32_t getLevel(int32_t index);
	real32_t getCurveScale(int32_t index);
	real32_t getCurveExponent(int32_t index);
	
	real32_t getFadeInSampleCount() { return fadeInSampleCount; }
	real32_t getFadeOutSampleCount() { return fadeOutSampleCount; }

	void setTime(int32_t index, real32_t value);
	void setLevel(int32_t index, real32_t value);
	void setCurveScale(int32_t index, real32_t value);
	void setCurveExponent(int32_t index, real32_t value);
	void setCurve(int32_t index, real32_t time, real32_t scale, real32_t exponent);

	void setDelayTime(real32_t value) { setTime(TIME_DELAY, value); }
	void setInitialTime(real32_t value) { setTime(TIME_INITAL, value); }
	void setAttackTime(real32_t value) { setTime(TIME_ATTACK, value); }
	void setHoldTime(real32_t value) { setTime(TIME_HOLD, value); }
	void setDecayTime(real32_t value) { setTime(TIME_DECAY, value); }
	void setReleaseTime(real32_t value) { setTime(TIME_RELEASE, value); }
	
	void setTimes(real32_t delayTime, real32_t initialTime, real32_t attackTime, real32_t holdTime, real32_t decayTime, real32_t releaseTime);

	void setInitialLevel(real32_t value) { setLevel(LEVEL_INITIAL, value); }
	void setAttack1Level(real32_t value) { setLevel(LEVEL_ATTACK1, value); }
	void setAttack2Level(real32_t value) { setLevel(LEVEL_ATTACK2, value); }
	void setSustainLevel(real32_t value) { setLevel(LEVEL_SUSTAIN, value); }
	void setReleaseLevel(real32_t value) { setLevel(LEVEL_RELEASE, value); }

	void setLevels(real32_t initialLevel, real32_t attack1Level, real32_t attack2Level, real32_t sustainLevel, real32_t releaseLevel);
	
	void setInitalCurve(real32_t time, real32_t scale, real32_t exponent) { setCurve(CURVE_INITIAL, time, scale, exponent); }
	void setAttackCurve(real32_t time, real32_t scale, real32_t exponent) { setCurve(CURVE_ATTACK, time, scale, exponent); }
	void setDecayCurve(real32_t time, real32_t scale, real32_t exponent) { setCurve(CURVE_DECAY, time, scale, exponent); }
	void setReleaseCurve(real32_t time, real32_t scale, real32_t exponent) { setCurve(CURVE_RELEASE, time, scale, exponent); }

	void setMinGateSampleCount(int32_t minGateSampleCount) { this->minGateSampleCount = minGateSampleCount; }
	void setMinGateAtState(int32_t state, int32_t sampleRate);

	void setFade(int32_t fadeIn, int32_t fadeOut) { fadeInSampleCount = fadeIn; fadeOutSampleCount = fadeOut; }


	grain_err_t fillLUT(int32_t sampleRate, int32_t gateSampleCount, real32_t timeScale, GrainLUT1 *outLUT);



	// log
	
	void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};


#endif
