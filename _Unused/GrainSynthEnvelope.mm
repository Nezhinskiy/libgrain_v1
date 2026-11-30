//
//  GrainSynthEnvelope.mm
//  GrainOne
//
//  Created by Roald Christesen on 09.09.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#include "GrainSynthEnvelope.h"

#include "Grain.h"
#include "GrainApp.h"
#include "GrainLog.h"
#include "GrainAudio.h"
#include "GrainLUT1.h"
#include "GrainBezier.h"



GrainSynthEnvelope::GrainSynthEnvelope()
	: GrainRefOb()
{
	initParameters();
}



GrainSynthEnvelope::~GrainSynthEnvelope()
{
}



void GrainSynthEnvelope::initParameters()
{
	times[TIME_DELAY] = 0.0f;
	times[TIME_INITAL] = 0.0f;
	times[TIME_ATTACK] = 0.1f;
	times[TIME_HOLD] = 0.0f;
	times[TIME_DECAY] = 0.3f;
	times[TIME_RELEASE] = 0.5f;

	levels[LEVEL_INITIAL] = 0.0f;
	levels[LEVEL_ATTACK1] = 0.0f;
	levels[LEVEL_ATTACK2] = 1.0f;
	levels[LEVEL_SUSTAIN] = 0.6f;
	levels[LEVEL_RELEASE] = 0.0f;
	
	curveScales[CURVE_INITIAL] = 1.0f;
	curveScales[CURVE_ATTACK] = 1.0f;
	curveScales[CURVE_DECAY] = 1.0f;
	curveScales[CURVE_RELEASE] = 1.0f;

	curveExponents[CURVE_INITIAL] = 1.0f;
	curveExponents[CURVE_ATTACK] = 1.0f;
	curveExponents[CURVE_DECAY] = 1.0f;
	curveExponents[CURVE_RELEASE] = 1.0f;
	
	minGateSampleCount = 0;

	fadeInSampleCount = 0;
	fadeOutSampleCount = 0;
}



real32_t GrainSynthEnvelope::getTime(int32_t index)
{
	return index < 0 || index >= TIME_COUNT ? 0.0f : times[index];
}



real32_t GrainSynthEnvelope::getLevel(int32_t index)
{
	return index < 0 || index >= LEVEL_COUNT ? 0.0f : levels[index];
}



real32_t GrainSynthEnvelope::getCurveScale(int32_t index)
{
	return index < 0 || index >= CURVE_COUNT ? 1.0f : curveScales[index];
}



real32_t GrainSynthEnvelope::getCurveExponent(int32_t index)
{
	return index < 0 || index >= CURVE_COUNT ? 1.0f : curveExponents[index];
}



void GrainSynthEnvelope::setCurve(int32_t index, real32_t time, real32_t scale, real32_t exponent)
{
	int32_t timeIndex = 0;
	switch (index)
	{
		case CURVE_INITIAL:	timeIndex = TIME_INITAL;	break;
		case CURVE_ATTACK:	timeIndex = TIME_ATTACK;	break;
		case CURVE_DECAY:	timeIndex = TIME_DECAY;		break;
		case CURVE_RELEASE:	timeIndex = TIME_RELEASE;	break;
		default:
			return;
	}
	
	setTime(timeIndex, time);
	setCurveScale(index, scale);
	setCurveExponent(index, exponent);
}



void GrainSynthEnvelope::setTime(int32_t index, real32_t value)
{
	if (index >= 0 && index < TIME_COUNT)
		times[index] = value < 0.0f ? 0.0f : value;
}



void GrainSynthEnvelope::setLevel(int32_t index, real32_t value)
{
	if (index >= 0 && index < LEVEL_COUNT)
		levels[index] = value;
}



void GrainSynthEnvelope::setCurveScale(int32_t index, real32_t value)
{
	if (index >= 0 && index < CURVE_COUNT)
		curveScales[index] = Grain::clampReal32(value, -1.0f, 1.0f);
}



void GrainSynthEnvelope::setCurveExponent(int32_t index, real32_t value)
{
	if (index >= 0 && index < CURVE_COUNT)
		curveExponents[index] = Grain::clampReal32(value, 0.1f, 10.0f);
}



void GrainSynthEnvelope::setTimes(real32_t delayTime, real32_t initialTime, real32_t attackTime, real32_t holdTime, real32_t decayTime, real32_t releaseTime)
{
	setDelayTime(delayTime);
	setInitialTime(initialTime);
	setAttackTime(attackTime);
	setHoldTime(holdTime);
	setDecayTime(decayTime);
	setReleaseTime(releaseTime);
}



void GrainSynthEnvelope::setLevels(real32_t initialLevel, real32_t attack1Level, real32_t attack2Level, real32_t sustainLevel, real32_t releaseLevel)
{
	setInitialLevel(initialLevel);
	setAttack1Level(attack1Level);
	setAttack2Level(attack2Level);
	setSustainLevel(sustainLevel);
	setReleaseLevel(releaseLevel);
}



void GrainSynthEnvelope::setMinGateAtState(int32_t state, int32_t sampleRate)
{
	Grain::clampInt32(&state, STATE_DELAY, STATE_DECAY);

	int32_t n = 0;
	switch (state)
	{
		case STATE_DELAY: n = TIME_DELAY + 1; break;
		case STATE_INITIAL: n = TIME_INITAL + 1; break;
		case STATE_ATTACK: n = TIME_ATTACK + 1; break;
		case STATE_HOLD: n = TIME_HOLD + 1; break;
		case STATE_DECAY: n = TIME_DECAY + 1; break;
	}

	real32_t duration = 0.0f;
	for (int32_t i = 0; i < n; i++)
		duration += times[i];
	
	minGateSampleCount = duration * sampleRate;
}



grain_err_t GrainSynthEnvelope::fillLUT(int32_t sampleRate, int32_t gateSampleCount, real32_t timeScale, GrainLUT1 *outLUT)
{
	if (outLUT == nullptr || sampleRate < 1)
		return Grain::ERR_NULL_DATA;
	
	if (gateSampleCount < minGateSampleCount)
		gateSampleCount = minGateSampleCount;
	
	if (gateSampleCount < 0 || timeScale <= 0.0f)
	{
		outLUT->setResolution(0);
		return Grain::SUCCESS;
	}

//	printf("GrainSynthEnvelope\n");
//	printf("   sampleRate: %d\n", sampleRate);
//	printf("   gateSampleCount: %d\n", gateSampleCount);
//	printf("   timeScale: %f\n", timeScale);

	// Adjust resolution of 'outLUT' to be big enough
	// Some extra buffer for the release
	
	int32_t releaseSampleCount = (int32_t)(times[TIME_RELEASE] * timeScale * sampleRate);
	int32_t maxSampleCount = gateSampleCount + releaseSampleCount;

//	printf("   releaseSampleCount: %d\n", releaseSampleCount);
//	printf("   maxSampleCount: %d\n", maxSampleCount);

	grain_err_t errCode = outLUT->setResolution(maxSampleCount);
	if (errCode)
		return Grain::ERR_MEM_CANT_ALLOCATE;

	int32_t gateIndex = gateSampleCount - 1;
	real32_t currLevel = levels[LEVEL_INITIAL];


	// Step through the envelope states

	GrainLUT1 *envelopeLUT = GrainApp::getEnvelopeLUT();
	if (envelopeLUT == nullptr)
		return Grain::ERR_FATAL;

	
	GrainLUT1EnvelopeInfo envelopeInfo;
	
	int32_t stateLength[7];
	stateLength[0] = (int32_t)(times[TIME_DELAY] * timeScale * sampleRate);
	stateLength[1] = (int32_t)(times[TIME_INITAL] * timeScale * sampleRate);
	stateLength[2] = (int32_t)(times[TIME_ATTACK] * timeScale * sampleRate);
	stateLength[3] = (int32_t)(times[TIME_HOLD] * timeScale * sampleRate);
	stateLength[4] = (int32_t)(times[TIME_DECAY] * timeScale * sampleRate);
	stateLength[5] = gateSampleCount - (stateLength[0] + stateLength[1] + stateLength[2] + stateLength[3] + stateLength[4]);
	if (stateLength[5] < 0)
		stateLength[5] = 0;
	stateLength[6] = (int32_t)(times[TIME_RELEASE] * timeScale * sampleRate);
	

	real32_t stateLevel[7];
	stateLevel[0] = levels[LEVEL_INITIAL];
	stateLevel[1] = levels[LEVEL_ATTACK1];
	stateLevel[2] = levels[LEVEL_ATTACK2];
	stateLevel[3] = levels[LEVEL_ATTACK2];
	stateLevel[4] = levels[LEVEL_SUSTAIN];
	stateLevel[5] = levels[LEVEL_SUSTAIN];
	stateLevel[6] = levels[LEVEL_RELEASE];

	real32_t *d = outLUT->getSamplesPtr();
	int32_t sampleIndex = 0;
	int32_t curveIndex = 0;

	
	// All states exclusive release

	for (int32_t stateIndex = 0; stateIndex < 6; stateIndex++)
	{
//		printf("   stateIndex: %d\n", stateIndex);

		int32_t stateSampleCount = stateLength[stateIndex];
//		printf("   stateSampleCount: %d\n", stateSampleCount);

		if (stateSampleCount > 0)
		{
			int32_t endIndex = sampleIndex + stateSampleCount - 1;
			if (endIndex > gateIndex)
				endIndex = gateIndex;
			
//			printf("   endIndex: %d\n", endIndex);
			if (stateIndex == STATE_DELAY ||
				stateIndex == STATE_HOLD ||
				stateIndex == STATE_SUSTAIN)
			{
//				printf("   fill begin at sampleIndex: %d\n", sampleIndex);
				d = outLUT->getSamplesPtrAt(sampleIndex);
				for (; sampleIndex <= endIndex; sampleIndex++)
					*d++ = currLevel;
//				printf("   fill done at sampleIndex: %d\n", sampleIndex);
			}
			else
			{
//				printf("   curve begin at sampleIndex: %d\n", sampleIndex);

				envelopeInfo.setUp(currLevel, stateLevel[stateIndex], curveScales[curveIndex], curveExponents[curveIndex]);
				curveIndex++;

				d = outLUT->getSamplesPtrAt(sampleIndex);
				for (int32_t i = 0; sampleIndex <= endIndex; sampleIndex++, i++)
				{
					currLevel = envelopeLUT->envelopeLookUp(&envelopeInfo, (real32_t)i / stateSampleCount);
					*d++ = currLevel;
				}
//				printf("   curve end at sampleIndex: %d\n", sampleIndex);
			}
			
			if (sampleIndex > gateIndex)
			{
//				printf("   break at sampleIndex: %d\n", sampleIndex);
				break;
			}
		}
	}


	// Release state
	
	int32_t stateIndex = 6;
	if (stateLength[stateIndex] > 0)
	{
//		printf("Release state\n");
		envelopeInfo.setUp(currLevel, stateLevel[stateIndex], curveScales[CURVE_RELEASE], curveExponents[CURVE_RELEASE]);
			
		int32_t stateSampleCount = stateLength[stateIndex];
		int32_t endIndex = sampleIndex + stateSampleCount - 1;
		
//		printf("stateSampleCount: %d\n", stateSampleCount);
//		printf("endIndex: %d\n", endIndex);
		
		if (endIndex >= outLUT->getResolution())
		{
			grain_err_t errCode = outLUT->setResolution(endIndex + 1);
			if (errCode)
				return Grain::ERR_MEM_CANT_ALLOCATE;
		}

		
		d = outLUT->getSamplesPtrAt(sampleIndex);
		for (int32_t i = 0; sampleIndex <= endIndex; sampleIndex++, i++)
		{
			*d++ = envelopeLUT->envelopeLookUp(&envelopeInfo, (real32_t)i / stateSampleCount);
		}
		
//		printf("sampleIndex: %d\n", sampleIndex);
	}


	int32_t lutResolution = sampleIndex;
	outLUT->setResolution(lutResolution);
	
//	printf("lutResolution: %d\n", outLUT->getResolution());

	// Fade in
	
	if (fadeInSampleCount > 0)
	{
		int32_t n = Grain::clampInt32(fadeInSampleCount, 0, lutResolution / 4);
		real32_t *d = outLUT->getSamplesPtrAt(0);
		for (int32_t i = 0; i < n; i++)
		{
			real64_t f = (real64_t)i / n;
			f = 1.0 - 0.5 * (cos(f * M_PI) + 1.0);
			*d *= f;
			d++;
		}
	}

	// Fade out
	
	if (fadeOutSampleCount > 0)
	{
		int32_t n = Grain::clampInt32(fadeOutSampleCount, 0, lutResolution / 4);

		real32_t *d = outLUT->getSamplesPtrAt(outLUT->getResolution() - n);
		for (int32_t i = 0; i < n; i++)
		{
			real64_t f = (real64_t)i / n;
			f = 0.5 * (cos(f * M_PI) + 1.0);
			*d *= f;
			d++;
		}
	}

	
	return Grain::SUCCESS;
}



void GrainSynthEnvelope::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainSynthEnvelope");
	indent++;


	GrainLog(stream, indent, "delayTime %f sec.\n", times[TIME_DELAY]);
	GrainLog(stream, indent, "initalTime %f sec.\n", times[TIME_INITAL]);
	GrainLog(stream, indent, "attackTime %f sec.\n", times[TIME_ATTACK]);
	GrainLog(stream, indent, "holdTime %f sec.\n", times[TIME_HOLD]);
	GrainLog(stream, indent, "decayTime %f sec.\n", times[TIME_DECAY]);
	GrainLog(stream, indent, "releaseTime %f sec.\n", times[TIME_RELEASE]);

	GrainLog(stream, indent, "initialLevel %f\n", levels[LEVEL_INITIAL]);
	GrainLog(stream, indent, "attack1Level %f\n", levels[LEVEL_ATTACK1]);
	GrainLog(stream, indent, "attack2Level %f\n", levels[LEVEL_ATTACK2]);
	GrainLog(stream, indent, "sustainLevel %f\n", levels[LEVEL_SUSTAIN]);
	GrainLog(stream, indent, "releaseLevel %f\n", levels[LEVEL_RELEASE]);

	GrainLog(stream, indent, "minGateSampleCount %d\n", minGateSampleCount);

	GrainLog(stream, indent, "fadeInSampleCount %d\n", fadeInSampleCount);
	GrainLog(stream, indent, "fadeOutSampleCount %d\n", fadeOutSampleCount);
}


