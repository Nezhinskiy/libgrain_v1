//
//  GrainBezierEnvelope.h
//  GrainLib
//
//  Created by Roald Christesen on 29.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef GrainBezierEnvelope_h
#define GrainBezierEnvelope_h



#include "GrainMem.h"
#include "Grain.h"
#include "GrainRefOb.h"



class GrainLUT1;
class GrainBezierCurve;



/*
 *	GrainBezierEnvelope
 *
 *	Envelope defined by a bezier curve, with adjustable attack, decay and release times
 *
 ********************************************************************************/

class GrainBezierEnvelope : public GrainRefOb
{
	friend class GrainBezierCurve;
	
private:
	GrainBezierCurve *curve;

	real32_t attackTime;	// Attack time in sec.
	real32_t decayTime;		// Decay time in sec.
	real32_t releaseTime;	// Release time in sec.

	bool amplitudeMode;
	real32_t releaseValue;
	real32_t minOutput;
	real32_t maxOutput;
	
	bool attackFlag;
	bool decayFlag;
	bool releaseFlag;

	GrainLUT1 *attackLUT;
	GrainLUT1 *decayLUT;
	GrainLUT1 *releaseLUT;

	int64_t _curveModificationCount;
	bool _mustUpdateLUTs;

	
public:
	GrainBezierEnvelope();
	~GrainBezierEnvelope();

	
	void initAmplitudeEnvelope();
	void initPitchEnvelope();

	GrainBezierCurve *getCurve() { return curve; }

	real32_t getAttackTime() { return attackTime; }
	real32_t getDecayTime() { return decayTime; }
	real32_t getReleaseTime() { return releaseTime; }
	bool getAmplitudeMode() { return amplitudeMode; }
	real32_t getReleaseValue() { return releaseValue; }

	void setAttackTime(real32_t time) { attackTime = time; }
	void setDecayTime(real32_t time) { decayTime = time; }
	void setReleaseTime(real32_t time) { releaseTime = time; }
	void setAmplitudeMode(bool mode) { amplitudeMode = mode; }
	void setReleaseValue(real32_t value) { releaseValue = value; }


	GrainLUT1 *getAttackLUT() { return attackLUT; }
	GrainLUT1 *getDecayLUT() { return decayLUT; }
	GrainLUT1 *getReleaseLUT() { return releaseLUT; }

	void _updateLUTs();

	
	
	grain_err_t fillLUT(int32_t sampleRate, int32_t gateSampleCount, real32_t timeScale, real32_t valueScale, real32_t releaseValue, GrainLUT1 *outLUT);



	// log
	
	void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};


#endif
