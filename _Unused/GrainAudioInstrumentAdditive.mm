//
//  GrainAudioInstrumentAdditive.mm
//  GrainLab
//
//  Created by Roald Christesen on 06.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#include "GrainAudioInstrumentAdditive.h"

#include "Grain.h"
#include "GrainLog.h"
#include "GrainAudio.h"
#include "GrainAudioRenderNote.h"
#include "GrainAudioNote.h"
#include "GrainAudioBuffer.h"
#include "GrainAudioWave.h"
#include "GrainAudioPartials.h"
#include "GrainBezier.h"



GrainAudioInstrumentAdditive::GrainAudioInstrumentAdditive(int32_t sampleRate) : GrainAudioInstrument(sampleRate)
{
	for (int32_t i = 0; i < PARTIALS_COUNT; i++)
	{
		partials[i] = new GrainAudioPartials(PARTIALS_RESOLUTION);
		if (partials[i] == nullptr)
			initErrorCount++;
	}
}




GrainAudioPartials *GrainAudioInstrumentAdditive::getPartials(int32_t index)
{
	return (index < 0 || index > PARTIALS_COUNT) ? nullptr : partials[index];
}



grain_err_t GrainAudioInstrumentAdditive::render(GrainAudioRenderNote *renderNote, int32_t *outSampleCount)
{
	GrainAudioNote *note = renderNote->getNote();
	if (note == nullptr)
		return SERR_NO_NOTE;

	GrainAudioBuffer *renderBuffer = renderNote->getRenderBuffer();
	if (renderBuffer == nullptr)
		return SERR_NO_RENDER_BUFFER;


	int64_t notePos, noteDuration;
	note->getPosAndDuration(&notePos, &noteDuration);

	// TODO: transform timing to Score

	int32_t sampleRate = renderBuffer->getSampleRate();
	real32_t freqScale = renderNote->getFreqScale();
//	real32_t minFreq = renderNote->getMinFreq();

	real64_t tr = 0.0f;	// Grain::random(0.5f, 0.5f);		// Release time

	
	int64_t samplesNeeded = renderNote->getSamplesNeeded();

	
	int32_t bufferLength = (int32_t)samplesNeeded;

	if (renderBuffer->growIfNeeded(bufferLength))
		return SERR_UBABLE_TO_GROW_RENDER_BUFFER;

	renderBuffer->clear();
	
	
	GrainLUT1 *pitchLUT = renderNote->getPitchLUT();
	

	real32_t a = GrainAudio::levelToAmplitude(note->velocity);
	

	// Fill with noise

	uint32_t r = 0;
	int16_t *rp = (int16_t *)&r;

	real32_t *p = renderBuffer->getDataPtrReal32();
/*	for (int32_t i = 0; i < bufferLength; i++)
	{
		r = arc4random();
		*p++ = 0.0000305185094759972f * (real32_t)(*rp) * a;	// White noise
	}
*/
	
	// Fill with sine wave

	if (pitchLUT->getResolution() < bufferLength)
		return SERR_PITCH_BUFFER_IS_TO_SHORT;
	
	
	real64_t tScale = M_TAU / sampleRate;
	
	p = renderBuffer->getDataPtrReal32();
	real32_t *pitchSample = pitchLUT->getSamplesPtr();
	real64_t t = 0.0;
/*	for (int32_t i = 0; i < bufferLength; i++)
	{
		*p++ += sin(t) * a;
		real64_t freq = GrainAudio::freqFromPitch(*pitchSample);
		t += tScale * freq;
		if (t > M_TAU)
			t -= M_TAU;
		pitchSample++;
	}
*/
/*
	if (wave != nullptr)
	{
		p = renderBuffer->getDataPtrReal32();
		pitchSample = pitchLUT->getSamplesPtr();
		real32_t wavePos = 0.0;
		real32_t waveStepScale = 1.0 / sampleRate;
		real32_t aa = a;
		real32_t aaStep = -aa / bufferLength;
		for (int32_t i = 0; i < bufferLength; i++)
		{
			real64_t freq = GrainAudio::freqFromPitch(*pitchSample);
			real32_t waveStep = waveStepScale * freq;
			wave->lookUp(&wavePos, waveStep, p);
			*p *= aa;
			aa += aaStep;
			p++;
			pitchSample++;
		}
	}
*/
	
	
	renderBuffer->fadeOut(0, bufferLength - 50, bufferLength - 1);

	*outSampleCount = bufferLength;

	
	return Grain::ERR_NONE;
}



#pragma mark -
#pragma mark log

void GrainAudioInstrumentAdditive::writeLog(const char *name, int16_t indent, FILE *stream)
{
	GrainLog(stream, indent, "%s\n", name != nullptr ? name : "GrainAudioInstrumentAdditive");
	indent++;
}

