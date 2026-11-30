//
//  GrainAudioInstrumentWave.mm
//  GrainLab
//
//  Created by Roald Christesen on 18.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//


#include "GrainAudioInstrumentWave.h"

#include "Grain.h"
#include "GrainLog.h"
#include "GrainAudio.h"
#include "GrainMusicRenderNote.h"
#include "GrainMusicNote.h"
#include "GrainAudioBuffer.h"
#include "GrainAudioWave.h"
#include "GrainBezier.h"
#include "GrainPartials.h"
#include "GrainBezier.h"
#include "GrainApp.h"
#include "GrainFilterButterworth.h"
#include "GrainFilterAllPass.h"
#include "GrainFilterSynthLP.h"



GrainAudioInstrumentWave::GrainAudioInstrumentWave(int32_t sampleRate) noexcept : GrainAudioInstrument(sampleRate) {

	for (int32_t i = 0; i < MAX_WAVE_COUNT; i++)		// Initialize 'wavePtrArray'
		ivWavePtrArray[i] = nullptr;

//	_initSaw1();
	_initSin1();

	ivPitchADSR = new GrainBezierCurve();
	ivAmplitudeADSR = new GrainBezierCurve();
	ivFilterFreqADSR = new GrainBezierCurve();
	ivFilterResonanceADSR = new GrainBezierCurve();
	ivLFO1FreqADSR = new GrainBezierCurve();
	ivLFO1DepthADSR = new GrainBezierCurve();
	ivLFO2FreqADSR = new GrainBezierCurve();
	ivLFO2DepthADSR = new GrainBezierCurve();

	ivPitchADSR->addPoint(0, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivPitchADSR->addPoint(1, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivAmplitudeADSR->addPoint(0, 1, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivAmplitudeADSR->addPoint(1, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivFilterFreqADSR->addPoint(0, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivFilterFreqADSR->addPoint(1, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivFilterResonanceADSR->addPoint(0, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivFilterResonanceADSR->addPoint(1, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivLFO1FreqADSR->addPoint(0, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivLFO1FreqADSR->addPoint(1, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivLFO1DepthADSR->addPoint(0, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivLFO1DepthADSR->addPoint(1, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivLFO2FreqADSR->addPoint(0, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivLFO2FreqADSR->addPoint(1, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivLFO2DepthADSR->addPoint(0, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);
	ivLFO2DepthADSR->addPoint(1, 0, 0, 0, 0, 0, GrainBezier::Continuity::Linear);

	ivPitchLUT = new GrainLUT1(44100);		// TODO: ????
	ivAmplitudeLUT = new GrainLUT1(44100);	// TODO: ????
	ivFilterFreqLUT = new GrainLUT1(44100);	// TODO: ????
	ivFilterResonanceLUT = new GrainLUT1(44100);	// TODO: ????
	ivLFO1FreqLUT = new GrainLUT1(44100);	// TODO: ????
	ivLFO1DepthLUT = new GrainLUT1(44100);	// TODO: ????
	ivLFO2FreqLUT = new GrainLUT1(44100);	// TODO: ????
	ivLFO2DepthLUT = new GrainLUT1(44100);	// TODO: ????

	
	ivKeyTrackingCurve = new GrainBezierCurve();
	ivKeyTrackingCurve->setMode(GrainBezierCurve::Mode::Standard);
	ivKeyTrackingCurve->addPoint(0, 1.5f, 0, 0.1f, 0, 0.1f,
								 GrainBezier::Continuity::Smooth2, GrainBezierCurvePoint::STATUS_FIXED_END);
	ivKeyTrackingCurve->addPoint(0.3f, 1, 0, 0.1f, 0, 0.1f, GrainBezier::Continuity::Smooth2);
	ivKeyTrackingCurve->addPoint(1, 0.1f, 0, 0.1f, 0, 0.1f,
								 GrainBezier::Continuity::Smooth2, GrainBezierCurvePoint::STATUS_FIXED_END);
	ivKeyTrackingCurve->setLimits(0.001f, 1.0f - 0.001f, 0.1f, 10.0f);
}



GrainAudioInstrumentWave::~GrainAudioInstrumentWave() noexcept {

	for (int32_t i = 0; i < ivWaveCount; i++)
		delete ivWavePtrArray[i];
	
	GRAIN_RELEASE(ivPitchADSR);
	GRAIN_RELEASE(ivAmplitudeADSR);
	GRAIN_RELEASE(ivFilterFreqADSR);
	GRAIN_RELEASE(ivFilterResonanceADSR);
	GRAIN_RELEASE(ivLFO1FreqADSR);
	GRAIN_RELEASE(ivLFO1DepthADSR);
	GRAIN_RELEASE(ivLFO2FreqADSR);
	GRAIN_RELEASE(ivLFO2DepthADSR);

	delete ivPitchLUT;
	delete ivAmplitudeLUT;
	delete ivFilterFreqLUT;
	delete ivFilterResonanceLUT;
	delete ivLFO1FreqLUT;
	delete ivLFO1DepthLUT;
	delete ivLFO2FreqLUT;
	delete ivLFO2DepthLUT;
}



void GrainAudioInstrumentWave::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrainAudioInstrument::writeLog(name ? name : "GrainAudioInstrumentWave", indent, stream);
}



grain_err_t GrainAudioInstrumentWave::addWave(int32_t resolution, int32_t *outIndex) noexcept {
	
	if (outIndex)
		*outIndex = -1;

	if (ivWaveCount >= MAX_WAVE_COUNT)
		return Grain::ERR_SPECIFIC;
	

	GrainAudioWave *wave = new GrainAudioWave(resolution, ivSampleRate);
	if (!wave)
		return Grain::ERR_MEM_CANT_ALLOCATE;
	
	ivWavePtrArray[ivWaveCount] = wave;

	if (outIndex)
		*outIndex = ivWaveCount;

	ivWaveCount++;
	
	return Grain::SUCCESS;
}



GrainAudioWave *GrainAudioInstrumentWave::getWave(int32_t index) const noexcept {
	return index >= 0 && index < ivWaveCount ? ivWavePtrArray[index] : nullptr;
}



void GrainAudioInstrumentWave::setAttackTime(real32_t time) noexcept {

//	amplitudeADSR->setAttackTime(time);
//	pitchADSR->setAttackTime(time);
}



void GrainAudioInstrumentWave::setDecayTime(real32_t time) noexcept {

//	amplitudeADSR->setDecayTime(time);
//	pitchADSR->setDecayTime(time);
}



void GrainAudioInstrumentWave::setReleaseTime(real32_t time) noexcept {

//	amplitudeADSR->setReleaseTime(time);
//	pitchADSR->setReleaseTime(time);
}



grain_err_t GrainAudioInstrumentWave::render(const GrainMusicRenderNote *renderNote, int32_t *outSampleCount) noexcept {

	grain_err_t errCode = GrainAudioInstrument::render(renderNote, outSampleCount);
	if (errCode)
		return errCode;

	real32_t amplitude = (real32_t)GrainAudio::amplitudeFromLevel(renderNote->getVelocity());
	real32_t notePitch = renderNote->getPitch();
	real32_t noteFreq = GrainAudio::freqFromPitch(notePitch);
	int32_t noteSampleCount = renderNote->getSamplesNeeded();

	printf("amplitude: %f, pitch: %f, freq: %f, sampleCount: %d\n", amplitude, notePitch, noteFreq, noteSampleCount);
	

	GrainLUT1 *renderNotePitchLUT = renderNote->getPitchLUT();


	real32_t timeScale = 1.0f;
	if (ivKeyTrackingCurve) {
		ivKeyTrackingCurve->_updateWeightedSamples(128);
		timeScale = ivKeyTrackingCurve->lookUp(notePitch / 127.0f, 128);	// TODO: Resolution OK?
	}
	printf("timeScale: %f\n", timeScale);


	
	// Amplitude envelope/LUT must be computed first
	if (ivAmplitudeADSR)
		ivAmplitudeADSR->fillLUT(ivAmplitudeLUT);
//	errCode = amplitudeADSR->fillLUT(ivSampleRate, noteSampleCount, timeScale, amplitude, 0.0f, ivAmplitudeLUT);
//	if (errCode)
//		return errCode;
	

	// Now, renderSampleCount can be computed

	int32_t renderSampleCount = ivAmplitudeLUT->getResolution();
	if (renderNote->hasNextNote())
		Grain::clampInt32(renderSampleCount, 0, renderNote->getSamplesNeededToNextNote());

	
	// All other envelopes can be computed now
	
	ivPitchADSR->fillLUT(ivPitchLUT);
//	errCode = pitchADSR->fillLUT(this->sampleRate, renderSampleCount, timeScale, 1.0f, 0.0f, pitchLUT);
//	if (errCode)
//		return errCode;


	ivFilterFreqADSR->fillLUT(ivFilterFreqLUT);
//	errCode = filterFreqADSR->fillLUT(sampleRate, renderSampleCount, timeScale, 1.0f, 1.0f, filterFreqLUT);
//	if (errCode)
//		return errCode;

	ivFilterResonanceADSR->fillLUT(ivFilterResonanceLUT);
//	errCode = filterResonanceADSR->fillLUT(sampleRate, renderSampleCount, timeScale, 1.0f, 0.0f, filterResonanceLUT);
//	if (errCode)
//		return errCode;

/*	errCode = lfo1FreqADSR->fillLUT(sampleRate, renderSampleCount, timeScale, lfo1FreqLUT);
	if (errCode)
		return errCode;

	errCode = lfo1DepthADSR->fillLUT(sampleRate, renderSampleCount, timeScale, lfo1DepthLUT);
	if (errCode)
		return errCode;

	errCode = lfo2FreqADSR->fillLUT(sampleRate, renderSampleCount, timeScale, lfo2FreqLUT);
	if (errCode)
		return errCode;

	errCode = lfo2DepthADSR->fillLUT(sampleRate, renderSampleCount, timeScale, lfo2DepthLUT);
	if (errCode)
		return errCode;
*/




	if (ivRenderBuffer->growIfNeeded(renderSampleCount))
		return ERR_UNABLE_TO_GROW_RENDER_BUFFER;
	
//	renderBuffer->clear();


	renderNotePitchLUT->setResolution(renderSampleCount);
	if (renderNotePitchLUT->getResolution() < renderSampleCount)
		return ERR_PITCH_BUFFER_IS_TO_SHORT;
	

	
	real64_t v = 0.0;
	real32_t p = 0.0f;


	GrainAudioWaveLookUpInfo wavelookUpInfo(ivSampleRate);


	real32_t *d = ivRenderBuffer->getDataPtrReal32();
	real32_t *pitchSample = renderNotePitchLUT->getSamplesPtr();
	real32_t waveStepScale = 1.0 / ivSampleRate;

	real32_t currPitch = FLT_MAX;
	real64_t freq = 1.0;

	real32_t f = 1.0f;

	
	int32_t waveSampleCountArray[800];	// TODO

	for (int32_t i = 0; i < ivWaveTableSize; i++)
		waveSampleCountArray[i] = (int32_t)(0.001 * ivWaveTableDurationArray[i] * ivSampleRate);


	int32_t waveIndex = 1;
	int32_t waveCountDown = waveSampleCountArray[0];
	int32_t waveSampleCount = waveCountDown;
//	printf("waveCountDown: %d\n", waveCountDown);

	int32_t index0 = ivWaveTableIndexArray[0];
	int32_t index1 = ivWaveTableIndexArray[1];

//	printf("pitch: %f\n", note->getPitch());


	int32_t sampleIndex = 0;
	for (sampleIndex = 0; sampleIndex < renderSampleCount; sampleIndex++) {

		v = ivAmplitudeLUT->getValueAtIndex(sampleIndex);
		
		p = *pitchSample + ivPitchLUT->getValueAtIndex(sampleIndex);
		if (p < 0.1f)
			p = 0.1f;
		else if (p > 136.0f)	// TODO: Why 136? Highest pitch near max frequency?
			p = 136.0f;

		if (p != currPitch) {
			freq = GrainAudio::freqFromPitch(p);
			currPitch = p;
			wavelookUpInfo.ivStep = waveStepScale * freq;
		}

		wavelookUpInfo.ivPitch = p;
		real32_t v0 = ivWavePtrArray[index0]->lookUp(wavelookUpInfo);
		real32_t v1 = ivWavePtrArray[index1]->lookUp(wavelookUpInfo);
		wavelookUpInfo.stepForward();
		
		f = (real32_t)waveCountDown / waveSampleCount;
		*d = f * v0 + (1.0 - f) * v1;
		*d *= v;

		d++;
		pitchSample++;
		
		if (--waveCountDown < 0) {
			index0 = ivWaveTableIndexArray[waveIndex];
			waveCountDown = waveSampleCount = waveSampleCountArray[waveIndex];
//			printf("waveCountDown: %d at sampleIndex: %d\n", waveCountDown, sampleIndex);

			waveIndex++;
			if (waveIndex >= ivWaveTableSize)
				waveIndex = ivWaveTableLoopIndex;

			index1 = ivWaveTableIndexArray[waveIndex];
		}
	}



	// Filter

	real32_t *s = ivRenderBuffer->getDataPtrReal32();
	int32_t sStep = ivRenderBuffer->getSampleStep();
	
	

	// TODO: ....

	GrainFilterSynthLP filter(ivSampleRate);

	filter.setSampleRate(ivRenderBuffer->getSampleRate());
	filter.reset();

	printf("velocity: %f\n", renderNote->getVelocity());
	real32_t pl = GrainAudio::pitchFromFreq(100.0f);
	real32_t ph = GrainAudio::pitchFromFreq(20000.0f);
	real32_t pp = GRAIN_LERP(pl, ph, renderNote->getVelocity());
	

	for (int32_t i = 0; i < sampleIndex; i++)
	{
		real32_t filterPitch = ivFilterFreqLUT->getValueAtIndex(i) * pp;
		real32_t filterFreq = GrainAudio::freqFromPitch(filterPitch);
		real32_t filterResonance = ivFilterResonanceLUT->getValueAtIndex(i);
		Grain::clampReal32(filterFreq, 10.0, 20000.0);
		Grain::clampReal32(filterResonance);

		filter.setFreq(filterFreq, filterResonance);

		*s = filter.processSample(*s);
		s += sStep;
	}
	


	// Avoid clicks at the start and the tail of the sound
	
	int32_t fadeSampleCount = 10;
	ivRenderBuffer->fadeIn(0, fadeSampleCount);
	ivRenderBuffer->fadeOut(sampleIndex - fadeSampleCount, sampleIndex - 1);

	
	
	if (outSampleCount != nullptr)
		*outSampleCount = sampleIndex;

	
	return Grain::ERR_NONE;
}



void GrainAudioInstrumentWave::_initSin1() {

	ivWaveTableSize = 14;

	ivWaveTableIndexArray[0] = 0;
	ivWaveTableIndexArray[1] = 1;
	ivWaveTableIndexArray[2] = 2;
	ivWaveTableIndexArray[3] = 3;
	ivWaveTableIndexArray[4] = 4;
	ivWaveTableIndexArray[5] = 5;
	ivWaveTableIndexArray[6] = 6;
	ivWaveTableIndexArray[7] = 7;
	ivWaveTableIndexArray[8] = 8;
	ivWaveTableIndexArray[9] = 9;
	ivWaveTableIndexArray[10] = 10;
	ivWaveTableIndexArray[11] = 9;
	ivWaveTableIndexArray[12] = 8;
	ivWaveTableIndexArray[13] = 7;

	ivWaveTableDurationArray[0] = 20;
	ivWaveTableDurationArray[1] = 40;
	ivWaveTableDurationArray[2] = 60;
	ivWaveTableDurationArray[3] = 70;
	ivWaveTableDurationArray[4] = 80;
	ivWaveTableDurationArray[5] = 90;
	ivWaveTableDurationArray[6] = 80;
	ivWaveTableDurationArray[7] = 70;
	ivWaveTableDurationArray[8] = 100;
	ivWaveTableDurationArray[9] = 100;
	ivWaveTableDurationArray[10] = 100;
	ivWaveTableDurationArray[11] = 100;
	ivWaveTableDurationArray[12] = 100;
	ivWaveTableDurationArray[13] = 100;

	ivWaveTableLoopIndex = 7;
	ivWaveTableLoopMode = LOOP_MODE_FORWARD;


	for (int32_t i = 0; i < ivWaveTableSize; i++)
	{
		int32_t waveIndex;
		addWave(4096, &waveIndex);
		
		GrainAudioWave *wave = getWave(waveIndex);
		if (wave != nullptr)
		{
			wave->clear(1);

			wave->addSine(1, 1, 0.0f, 1.0f);
			int32_t n = 32;
			for (int32_t j = Grain::randomInt32(2, 24); j < n; j++) {
				if (Grain::random() > 0.8)
					wave->addSine(1, j, 0.0f, Grain::random());
			}

			wave->highVersions(1, 127, 6);
			
			wave->normalizeAll();
			wave->finalize();
		}
	}
}



void GrainAudioInstrumentWave::_initSaw1() {

	const char *files[] = {
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/Korg MS 20 Mini Saw Single Wave.aiff",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/moog_m043_saw.aiff",

		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/moog sub phatty saw 1.aiff",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/moog sub phatty saw 2.aiff",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/moog sub phatty saw 3.aiff",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/moog sub phatty saw 4.aiff",

		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_hvoice/AKWF_hvoice_0003.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_hvoice/AKWF_hvoice_0006.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_hvoice/AKWF_hvoice_0011.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_hvoice/AKWF_hvoice_0015.wav",

		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/Arp Omni Bass.aiff",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/moog sub phatty saw 4.aiff",

		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/PPG.aiff",
		
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_0001/AKWF_0002.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_0001/AKWF_0019.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_0001/AKWF_0032.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_0001/AKWF_0039.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_0001/AKWF_0044.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_0001/AKWF_0050.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_0001/AKWF_0067.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_0001/AKWF_0076.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_0001/AKWF_0087.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_0001/AKWF_0092.wav",
	 
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_aguitar/AKWF_aguitar_0001.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_aguitar/AKWF_aguitar_0002.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_aguitar/AKWF_aguitar_0003.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_aguitar/AKWF_aguitar_0004.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_aguitar/AKWF_aguitar_0005.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_aguitar/AKWF_aguitar_0006.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_aguitar/AKWF_aguitar_0007.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_aguitar/AKWF_aguitar_0008.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_aguitar/AKWF_aguitar_0009.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_aguitar/AKWF_aguitar_0010.wav",
		
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_ebass/AKWF_ebass_0001.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_ebass/AKWF_ebass_0005.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_ebass/AKWF_ebass_0010.wav",
		"/Users/roaldchristesen/Documents/Test Data/Musik/Waveforms/AKWF/AKWF_ebass/AKWF_ebass_0012.wav",
	};


	ivWaveTableSize = 14;

	ivWaveTableDurationArray[0] = 20;
	ivWaveTableDurationArray[1] = 300;
	ivWaveTableDurationArray[2] = 400;
	ivWaveTableDurationArray[3] = 600;
	ivWaveTableDurationArray[4] = 1050;
	ivWaveTableDurationArray[5] = 150;
	ivWaveTableDurationArray[6] = 100;
	ivWaveTableDurationArray[7] = 100;
	ivWaveTableDurationArray[8] = 100;
	ivWaveTableDurationArray[9] = 100;
	ivWaveTableDurationArray[10] = 100;
	ivWaveTableDurationArray[11] = 100;
	ivWaveTableDurationArray[12] = 100;
	ivWaveTableDurationArray[13] = 100;

	for (int32_t i = 0; i < ivWaveTableSize; i++) {
		ivWaveTableIndexArray[i] = i;	// Grain::random(13);
		ivWaveTableDurationArray[i] = 100 + i * 50;
	}

	ivWaveTableLoopIndex = 1;
	ivWaveTableLoopMode = LOOP_MODE_FORWARD;
	
	
	for (int32_t i = 0; i < ivWaveTableSize; i++) {

		int32_t waveIndex;
		addWave(4096, &waveIndex);


		GrainAudioWave *wave = getWave(waveIndex);
		if (wave) {

			GrainAudioBuffer *waveFromFile = GrainAudioBuffer::createFromFile(files[i], GrainDataType::Real32);
			waveFromFile->writeLog();
			
			GrainPos sPos(0.0);
			sPos.setStep((real64_t)waveFromFile->getSampleCount() / 4096);

			real32_t data[4096];
			for (int32_t i = 0; i < 4096; i++) {
				data[i] = waveFromFile->getInterpolatedRingBufferValue(0, sPos);
				sPos.stepForward();
			}

			wave->addSamples(1, data);
			wave->addSamples(40, data);
//			wave->clear(1);
//			wave->addSaw(1);
//			wave->clear(40);
//			wave->addSaw(40);
			wave->highVersions(40, 127, 6);
			wave->normalizeAll();
			wave->finalize();
		}
	}
}


