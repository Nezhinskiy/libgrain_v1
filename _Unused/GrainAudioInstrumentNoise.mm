//
//  GrainAudioInstrumentNoise.mm
//  Grain
//
//  Created by Roald Christesen on 25.04.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#include "GrainAudioInstrumentNoise.h"

#include "Grain.h"
#include "GrainLog.h"
#include "GrainAudio.h"
#include "GrainMusicRenderNote.h"
#include "GrainMusicNote.h"
#include "GrainAudioBuffer.h"
#include "GrainAudioWave.h"
#include "GrainPartials.h"
#include "GrainBezier.h"



GrainAudioInstrumentNoise::GrainAudioInstrumentNoise(int32_t sampleRate) noexcept : GrainAudioInstrument(sampleRate) {
}




void GrainAudioInstrumentNoise::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrainAudioInstrument::writeLog(name ? name : "GrainAudioInstrumentNoise", indent, stream);
}



grain_err_t GrainAudioInstrumentNoise::render(const GrainMusicRenderNote *renderNote, int32_t *outSampleCount) noexcept {

	grain_err_t errCode = GrainAudioInstrument::render(renderNote, outSampleCount);
	if (errCode)
		return errCode;
	
//	GrainMusicRenderSegmentNote *rsNote = renderNote->getRenderSegmentNote();

	
	// TODO: transform timing to Score

	int32_t sampleRate = ivRenderBuffer->getSampleRate();
//	real32_t freqScale = renderNote->getFreqScale();
//	real32_t minFreq = renderNote->getMinFreq();


	
	int64_t samplesNeeded = renderNote->getSamplesNeeded();
//	int64_t samplesNeededToNextNote = renderNote->getSamplesNeededToNextNote();
	int32_t bufferLength = (int32_t)samplesNeeded + 4 * sampleRate;	// 4 sec. extra

//	printf("samplesNeeded: %lld, samplesNeededToNextNote: %lld, bufferLength: %d\n",
//		   samplesNeeded, samplesNeededToNextNote, bufferLength);
//	printf("note->ivVelocity: %f\n", note->ivVelocity);
	
	if (ivRenderBuffer->growIfNeeded(bufferLength))
		return ERR_UNABLE_TO_GROW_RENDER_BUFFER;

//	GrainLUT1 *pitchLUT = renderNote->getPitchLUT();
//	pitchLUT->setResolution(bufferLength);


	ivRenderBuffer->clear();
	


	// Fill with noise

	real64_t aMultiplier = GrainAudio::envelopeCoef(1.0, 0.0, sampleRate, 0.1f);
	real64_t a = GrainAudio::amplitudeFromLevel(renderNote->getVelocity());
	
	real32_t *p = ivRenderBuffer->getDataPtrReal32();
	for (int32_t i = 0; i < samplesNeeded; i++) {
		*p++ = Grain::whiteNoise() * a;
		a *= aMultiplier;
	}
	

	*outSampleCount = (int32_t)samplesNeeded;

	return Grain::ERR_NONE;
}


