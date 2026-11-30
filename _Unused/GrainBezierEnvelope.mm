//
//  GrainBezierEnvelope.mm
//  GrainOne
//
//  Created by Roald Christesen on 29.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#include "GrainBezierEnvelope.h"

#include "Grain.h"
#include "GrainLog.h"
#include "GrainAudio.h"
#include "GrainLUT1.h"
#include "GrainBezier.h"



GrainBezierEnvelope::GrainBezierEnvelope()
	: GrainRefOb()
{
	curve = new GrainBezierCurve();

	attackTime = 0.0f;
	decayTime = 2.0f;
	releaseTime = 0.5f;
	
	amplitudeMode = false;
	releaseValue = 0.0f;
	minOutput = 0.0f;
	maxOutput = 1.0f;


	attackFlag = false;
	decayFlag = false;
	releaseFlag = false;

	attackLUT = new GrainLUT1(2048);		// TODO: Resolution ok?
	decayLUT = new GrainLUT1(2048);			// TODO: Resolution ok?
	releaseLUT = new GrainLUT1(2048);		// TODO: Resolution ok?

	
	_curveModificationCount = 0;
	_mustUpdateLUTs = true;
}



GrainBezierEnvelope::~GrainBezierEnvelope()
{
	delete curve;
	delete attackLUT;
	delete decayLUT;
	delete releaseLUT;
}



void GrainBezierEnvelope::initAmplitudeEnvelope()
{
	amplitudeMode = true;
	minOutput = 0.0f;
	maxOutput = 1.0f;
	
	curve->setMode(GrainBezierCurve::MODE_ADSR_ENVELOPE);
	curve->addPoint(GrainVec2(0, 0), 0, 0.1f, 0, 0.1f, GrainBezier::CONTINUITY_SMOOTH2,
					GrainBezierCurvePoint::STATUS_FIXED_X | GrainBezierCurvePoint::STATUS_UNDELETABLE);
	curve->addPoint(GrainVec2(0.33f, 1), 0, 0.1f, -90, 1.0f, GrainBezier::CONTINUITY_CORNER,
					GrainBezierCurvePoint::STATUS_DECAY | GrainBezierCurvePoint::STATUS_UNDELETABLE);
	curve->addPoint(GrainVec2(0.66f, 0), 0, 0.1f, 0, 0.1f, GrainBezier::CONTINUITY_SMOOTH2,
					GrainBezierCurvePoint::STATUS_SUSTAIN | GrainBezierCurvePoint::STATUS_UNDELETABLE);
	curve->addPoint(GrainVec2(1, 0), 0, 0.1f, 0, 0.1f, GrainBezier::CONTINUITY_SMOOTH2,
					GrainBezierCurvePoint::STATUS_FIXED_X | GrainBezierCurvePoint::STATUS_UNDELETABLE);
	curve->setLimits(0.001, 1.0 - 0.001, -1, 1);
	curve->setFitWithZeroLine(true);
}



void GrainBezierEnvelope::initPitchEnvelope()
{
	amplitudeMode = false;
	minOutput = -1.0f;
	maxOutput = 1.0f;

	curve->setMode(GrainBezierCurve::MODE_ADSR_ENVELOPE);
	curve->addPoint(GrainVec2(0, 0), 0, 0.1f, 0, 0.1f, GrainBezier::CONTINUITY_LINEAR,
					GrainBezierCurvePoint::STATUS_FIXED_X | GrainBezierCurvePoint::STATUS_UNDELETABLE);
	curve->addPoint(GrainVec2(0.33f, 0), 0, 0.1f, 0, 1.0f, GrainBezier::CONTINUITY_LINEAR,
					GrainBezierCurvePoint::STATUS_DECAY | GrainBezierCurvePoint::STATUS_UNDELETABLE);
	curve->addPoint(GrainVec2(0.66f, 0), 0, 0.1f, 0, 0.1f, GrainBezier::CONTINUITY_LINEAR,
					GrainBezierCurvePoint::STATUS_SUSTAIN | GrainBezierCurvePoint::STATUS_UNDELETABLE);
	curve->addPoint(GrainVec2(1, 0), 0, 0.1f, 0, 0.1f, GrainBezier::CONTINUITY_LINEAR,
					GrainBezierCurvePoint::STATUS_FIXED_X | GrainBezierCurvePoint::STATUS_UNDELETABLE);
	curve->setLimits(0.001, 1.0 - 0.001, -24, 24);
	curve->setFitWithZeroLine(true);
}



void GrainBezierEnvelope::_updateLUTs()
{
	if (curve != nullptr)
	{
		if (curve->_modificationCount > _curveModificationCount)	// Update only when necessary
		{
			attackFlag = curve->fillEnvelopeAttackLUT(attackLUT);
			decayFlag = curve->fillEnvelopeDecayLUT(decayLUT);
//			releaseFlag = curve->fillEnvelopeReleaseLUT(releaseLUT);	// TODO: ...

			_curveModificationCount = curve->_modificationCount;
		}
	}
}



grain_err_t GrainBezierEnvelope::fillLUT(
	int32_t sampleRate,
	int32_t gateSampleCount,
	real32_t timeScale,
	real32_t valueScale,
	real32_t releaseValue,
	GrainLUT1 *outLUT)
{
	if (outLUT == nullptr)
		return Grain::ERR_NULL_DATA;


	real32_t attackSec = getAttackTime() * timeScale;
	int32_t attackSampleCount = round(attackSec * sampleRate);
	int32_t attackEndSampleIndex = attackSampleCount;
	
	real32_t decaySec = getDecayTime() * timeScale;
	int32_t decaySampleCount = round(decaySec * sampleRate);
	int32_t decayEndSampleIndex = attackSampleCount + decaySampleCount;
	
	real32_t releaseSec = getReleaseTime() * timeScale;
	int32_t releaseSampleCount = (int32_t)(releaseSec * sampleRate);

	int32_t totalSampleCount = gateSampleCount + releaseSampleCount;
	

	grain_err_t errCode = outLUT->setResolution(totalSampleCount);
	if (errCode)
		return errCode;

	real32_t *d = outLUT->getSamplesPtr();
	if (d == nullptr)
		return Grain::ERR_NULL_DATA;

	outLUT->clear();
	
	_updateLUTs();

	real64_t releaseMultiplier = 0.0;
	bool releaseMultiplierInitialized = false;

	
	Grain::clampInt32(&attackEndSampleIndex, 0, gateSampleCount - 1);
	Grain::clampInt32(&decayEndSampleIndex, 0, gateSampleCount - 1);
	
	
	bool attackPhase = true;
	bool decayPhase = false;


	real32_t f = 0.0f;
	real32_t v = 0.0f;
	int32_t sampleIndex = 0;
	
	for (sampleIndex = 0; sampleIndex < totalSampleCount; sampleIndex++)
	{
		if (sampleIndex < attackEndSampleIndex)
		{
			f = (real32_t)sampleIndex / attackSampleCount;
			v = attackLUT->lookUp(f) * valueScale;
		}
		else if (sampleIndex < decayEndSampleIndex)
		{
			if (!decayPhase)
			{
				attackPhase = false;
				decayPhase = true;
			}
			
			f = (real32_t)(sampleIndex - attackSampleCount) / decaySampleCount;
			v = decayLUT->lookUp(f) * valueScale;
		}
		else
		{
			if (decayPhase)
				decayPhase = false;
			
			if (sampleIndex >= gateSampleCount)
			{
				if (!releaseMultiplierInitialized)
				{
					if (amplitudeMode)
						releaseMultiplier = GrainAudio::envelopeMultiplier(1.0, 0.0f, sampleRate, releaseSec);
					else
						releaseMultiplier = GrainAudio::envelopeMultiplier(v, releaseValue, sampleRate, releaseSec);
					releaseMultiplierInitialized = true;
				}
				
				v *= releaseMultiplier;
				if (amplitudeMode && v <= 0.001f)
					break;
			}
		}
		
		if (v < minOutput)
			*d = minOutput;
		else if (v > maxOutput)
			*d = maxOutput;
		else
			*d = v;
		d++;
//		outLUT->setValueAtIndex(v, sampleIndex);
	}

	int32_t sampleCount = sampleIndex;
	if (sampleCount < outLUT->getResolution())
		outLUT->setResolution(sampleCount);

	
	return Grain::SUCCESS;
}




void GrainBezierEnvelope::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainBezierEnvelope");
	indent++;

	GrainLog(stream, indent, "attackTime: %f msec., attackFlag: %d\n", attackTime, attackFlag);
	GrainLog(stream, indent, "decayTime: %f msec., decayFlag: %d\n", decayTime, decayFlag);
	GrainLog(stream, indent, "releaseTime: %f msec., releaseFlag: %d\n", releaseTime, releaseFlag);
}


