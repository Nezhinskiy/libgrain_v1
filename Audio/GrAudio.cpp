//
//  GrAudio.cpp
//  GrLib
//
//  Created by Roald Christesen on 28.03.14.
//

#include "GrAudio.h"
#include "GrRGB.h"
#include "GrHSV.h"
#include "GrVec2.h"
#include "GrLUT1.h"
#include "GrLUT2.h"
#include "GrSignal.h"

#include <math.h>



/*
 *	GrAudio
 *
 ********************************************************************************/


// Static class variables

const r64_t GrAudio::gEnvelopeMinLevel = 0.00001;
GrLUT1 *GrAudio::gAmplitudeFromLevelLUT = nullptr;
GrLUT1 *GrAudio::gReleaseLUT = nullptr;
GrLUT1 *GrAudio::gReleaseDurationLUT = nullptr;



void GrAudio::_init() noexcept {

    
	// Compute gAmplitudeFromLevelLUT
	
	{
		i32_t resolution = 1024;
		gAmplitudeFromLevelLUT = new GrLUT1(resolution);
		for (i32_t i = 0; i < resolution; i++) {
			gAmplitudeFromLevelLUT->setValueAtIndex(GrAudio::amplitudeFromLevel((r64_t)i / (resolution - 1)), i);
		}
	}

	
	// Compute gReleaseLUT
	
	{

		i32_t resolution = 4096;
		gReleaseLUT = new GrLUT1(resolution);
		r64_t f = GrSignal::releaseCoef(1, 0, GrAudio::gEnvelopeMinLevel, resolution, 1);
		r64_t v = 1;
		for (i32_t i = 0; i < resolution; i++) {
			gReleaseLUT->setValueAtIndex(v, i);
			v *= f;
		}

		r32_t offset = gReleaseLUT->getValueAtIndex(resolution - 1);
		r32_t scale = 1.0 + offset;
		for (i32_t i = 0; i < resolution; i++) {
			gReleaseLUT->setValueAtIndex((gReleaseLUT->getValueAtIndex(i) - offset) * scale, i);
		}
	
		gReleaseLUT->setValueAtIndex(1, 0);
		gReleaseLUT->setValueAtIndex(0, resolution - 1);
	}
	
	
	// Compute gReleaseDurationLUT

	{
		i32_t lutResolution = 4096;
		gReleaseDurationLUT = new GrLUT1(lutResolution);

		r64_t f = GrSignal::releaseCoef(1, 0, GrAudio::gEnvelopeMinLevel, 44100);
		r64_t v = 1;
		r64_t threshold = 1;
		i32_t length = 44100;
		i32_t lutIndex = lutResolution - 1;

		do {
			if (v <= threshold) {
				gReleaseDurationLUT->setValueAtIndex((r32_t)length / 44100, lutIndex);
				lutIndex--;
				threshold -= 1.0 / (lutResolution - 1);
			}

			v *= f;
			length--;
		} while (v > FLT_EPSILON && lutIndex >= 0);

		gReleaseDurationLUT->setValueAtIndex(1, 0);
	}
}



void GrAudio::_exit() noexcept{
}



/*
 *	Note
 *
 ********************************************************************************/


r32_t GrAudio::durationForNote(r32_t bpm, r32_t length) noexcept {

	//	Returns the duration for a musical note
	//	The maximum duration is 360000 seconds ~ 100 hours
	//
	//	bpm		- Beats per minute
	//	length	- Note length in beats
	
	if (length < FLT_MIN)
		return 0;
	
	if (bpm < FLT_MIN)
		return 360000;		// 100 hours
	
	return Gr::clampReal32(length * 60 / bpm, 0, 360000);
}



r32_t GrAudio::samplesNeededForNote(i32_t sampleRate, r32_t bpm, r32_t length) noexcept {
	return (r32_t)sampleRate * durationForNote(bpm, length);
}



/*
 *	Level, Amplitude, Dezibel
 *
 ********************************************************************************/


r64_t GrAudio::dezibelFromAmplitude(r64_t amplitude) noexcept {

	if (amplitude < 0.0)
		return -FLT_MAX;

	r64_t d = 20.0 * std::log10(amplitude);
	return d < -FLT_MAX ? -FLT_MAX : d;
}



r64_t GrAudio::levelFromAmplitude(r64_t amplitude) noexcept {
	
	return std::pow(2, dezibelFromAmplitude(amplitude) / 10.0);
}



r64_t GrAudio::amplitudeFromDezibel(r64_t dezibel) noexcept {

	return std::pow(10.0, dezibel / 20.0);
}

	
	
r64_t GrAudio::levelFromDezibel(r64_t dezibel) noexcept {
		
	return std::pow(2.0, dezibel / 10.0);
}



r64_t GrAudio::dezibelFromLevel(r64_t level) noexcept {

	if (level < 0.0)
		return -FLT_MAX;
	else {
		r64_t d = std::log2(level) * 10.0;
		return d < -FLT_MAX ? -FLT_MAX : d;
	}
}



r64_t GrAudio::amplitudeFromLevel(r64_t level) noexcept {

	if (level < 0.0)
		return 0.0;
	else {
		r64_t dezibel = std::log2(level) * 10.0;
		return std::pow(10, dezibel / 20.0);
	}
}

	
	
r32_t GrAudio::amplitudeFromLevelLUT(r64_t level) noexcept {

	if (level < 0.0)
		return 0.0;
	if (level > 1.0)
		return amplitudeFromLevel(level);
	else
		return gAmplitudeFromLevelLUT->lookUp(level);
}



/*
 *	Frequency, Pitch
 *
 ********************************************************************************/

	
r32_t GrAudio::freqFromPitch(r32_t pitch, r32_t referenceFreq) noexcept {

	return (r32_t)(referenceFreq * std::pow(2, (pitch - 69) / 12));
}



r32_t GrAudio::freqFromPitchAndOctave(r32_t pitch, i32_t octave, r32_t referenceFreq) noexcept {

	return (r32_t)(referenceFreq * std::pow(2, (pitch - 69 + octave * 12) / 12));
}



r32_t GrAudio::pitchFromFreq(r32_t freq, r32_t referenceFreq) noexcept {

	return (r32_t)(69.0 + 12.0 * std::log(freq / referenceFreq) / M_LN2);
}



i32_t GrAudio::pitchClass(r32_t pitch) noexcept {

	return GrAudio::pitchClass((i32_t)std::round(pitch));
}



i32_t GrAudio::pitchClass(i32_t pitch) noexcept {

	i32_t pitchClass = pitch - (((i32_t)(pitch - PITCH_A) / 12) * 12);
	if (pitchClass < PITCH_A)
		pitchClass += 12;
	return pitchClass - PITCH_A;
}



i32_t GrAudio::noteClassFromPitch(r32_t pitch) noexcept {
	return GrAudio::noteClassFromPitch((i32_t)std::round(pitch));
}



i32_t GrAudio::noteClassFromPitch(i32_t pitch) noexcept {

	i32_t noteClass = GrAudio::pitchClass(pitch) - 3;
	return noteClass < 0 ? noteClass + 12 : noteClass;
}



bool GrAudio::samePitchClass(i32_t pitch, i32_t referencePitch) noexcept {
	return pitchClass(pitch) == pitchClass(referencePitch);
}



bool GrAudio::pitchIsBlackKey(i32_t pitch) noexcept {

	switch (GrAudio::pitchClass(pitch)) {
		case PITCH_CLASS_A:
		case PITCH_CLASS_B:
		case PITCH_CLASS_C:
		case PITCH_CLASS_D:
		case PITCH_CLASS_E:
		case PITCH_CLASS_F:
		case PITCH_CLASS_G:
			return false;
	}
	
	return true;
}



bool GrAudio::pitchIsWhiteKey(i32_t pitch) noexcept {
	return !GrAudio::pitchIsBlackKey(pitch);
}



i32_t GrAudio::pitchCountBlackKeys(i32_t lowPitch, i32_t highPitch) noexcept {

	i32_t n = 0;
	for (i32_t pitch = lowPitch; pitch <= highPitch; pitch++) {
		if (pitchIsBlackKey(pitch))
			n++;
	}

	return n;
}



void GrAudio::getPitchString(r32_t pitch, bool centFlag, i32_t strSize, char *outStr) noexcept {

	static const char *classNames[12] = { "A", "Bb", "B", "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#" };

	if (outStr) {
		i32_t iPitch = (i32_t)std::roundf(pitch);
		i32_t pitchClass = GrAudio::pitchClass(iPitch);
		i32_t octave = (iPitch) / 12 - 1;

		r32_t cent = GrAudio::pitchIntervalAsCent(iPitch, pitch);
		i32_t iCent = (i32_t)std::roundf(cent);

		if (centFlag && iCent != 0)
			snprintf(outStr, strSize, "%s %d  %+d", classNames[pitchClass], octave, iCent);
		else
			snprintf(outStr, strSize, "%s %d", classNames[pitchClass], octave);
	}
}



r32_t GrAudio::pitchIntervalAsCent(r32_t pitchA, r32_t pitchB) noexcept {
	
	return freqIntervalAsCent(GrAudio::freqFromPitch(pitchA), GrAudio::freqFromPitch(pitchB));
}



r32_t GrAudio::freqIntervalAsCent(r32_t freqA, r32_t freqB) noexcept {
	
	return (1200.0f * (logf(freqB / freqA) / M_LN2));
}



r32_t GrAudio::shiftetFreqByCent(r32_t freq, r32_t cent) noexcept {
	
	return freq * powf(2, cent * 0.00083333333333f);	// 1 / 100 / 12
}

	
	
r32_t GrAudio::shiftetPitchByCent(r32_t pitch, r32_t cent) noexcept {

	return pitchFromFreq(freqFromPitch(pitch) * powf(2, cent * 0.00083333333333f));		// 1 / 100 / 12
}



r32_t GrAudio::loopFreq(i32_t sampleRate, i32_t sampleCount) noexcept {
	
	return (r32_t)sampleRate / sampleCount;
}



/*
 *	Utilities
 *
 ********************************************************************************/

	
r64_t GrAudio::interauralSampleDelay(i32_t sampleRate, r32_t level) noexcept {

	// Interaural time difference, 660 μs @ 90 degree
	
    level = Gr::clampReal32(level);
	r64_t interauralF = 660.0 / 1000000 * sampleRate;
	
	return interauralF * (1.0 - level);
}
	
	
	
r64_t GrAudio::amplitudeAttenuation(r64_t db, r64_t distance) noexcept {

    return GrAudio::amplitudeFromDezibel(-db * distance / 100);
}



r64_t GrAudio::levelAttenuation(r64_t db, r64_t distance) noexcept {

	return GrAudio::levelFromDezibel(-db * distance / 100);
}

	
	
r64_t GrAudio::dbAttenuation(r64_t db, r64_t distance) noexcept {
		
	return -db * distance / 100;
}




/*
 *	GrAudioLocationSystem
 *
 ********************************************************************************/

	
GrLUT2 *GrAudioLocationSystem::_gQuadraLUT = nullptr;

	

GrAudioLocationSystem::GrAudioLocationSystem() noexcept : GrRefOb() {
		
	setListeningSystem(GrAudioListeningSystem::Stereo);
}

	
	
GrAudioLocationSystem::GrAudioLocationSystem(GrAudioListeningSystem listeningSystem) noexcept : GrRefOb() {

	setListeningSystem(listeningSystem);
}



void GrAudioLocationSystem::setListeningSystem(GrAudioListeningSystem listeningSystem) noexcept {
	
	mListeningSystem = listeningSystem;
	
	if (mListeningSystem == GrAudioListeningSystem::Quadra && !_gQuadraLUT) {
		
		i32_t lutResolution = 64;
		_gQuadraLUT = new GrLUT2(lutResolution, 4);

		for (i32_t yi = 0; yi < lutResolution; yi++) {
			for (i32_t xi = 0; xi < lutResolution; xi++) {
				r32_t levels[4];
				GrVec3d audioPos;
				audioPos.mX = ((r64_t)xi / (lutResolution - 1) - 0.5) * 2;
				audioPos.mY = ((r64_t)yi / (lutResolution - 1) - 0.5) * 2;
				audioPos.mZ = 0.0;
				setAudioPos(audioPos);
				
				for (i32_t c = 0; c < 4; c++)
					levels[c] = getLevel(c);

				_gQuadraLUT->set(xi, yi, levels);
			}
		}
	}
}



bool GrAudioLocationSystem::setByChannelCount(i16_t channelCount) noexcept {
	
	switch (channelCount) {
		case 1: setListeningSystem(GrAudioListeningSystem::Mono); return true;
		case 2: setListeningSystem(GrAudioListeningSystem::Stereo); return true;
		case 4: setListeningSystem(GrAudioListeningSystem::Quadra); return true;
	}

	return false;
}



void GrAudioLocationSystem::_update() noexcept {

	if (!_mMustUpdate)
		return;
	
	for (i32_t i = 0; i < MAX_CHANNEL_COUNT; i++)
		mLevels[i] = 0;


	r32_t cf = 1.0f - mAudioLocation.length();
	r32_t cfInv = 1.0f - cf;

	
	if (mListeningSystem == GrAudioListeningSystem::Mono) {
		// TODO: ...
	}
	else if (mListeningSystem == GrAudioListeningSystem::Stereo) {
		// TODO: ...
	}
	else if (mListeningSystem == GrAudioListeningSystem::Quadra) {

		static GrVec2f v[4] {
			{ -0.707106769085f,  0.707106769085f },
			{  0.707106769085f,  0.707106769085f },
			{  0.707106769085f, -0.707106769085f },
			{ -0.707106769085f, -0.707106769085f }
		};

		r32_t d[4];
		r32_t dMax = 0.0;
		r32_t dMin = FLT_MAX;
		i32_t nearestIndex0 = -1;
		i32_t nearestIndex1 = -1;
				
		for (i32_t i = 0; i < 4; i++) {
			d[i] = v[i].distance(GrVec2f(mAudioLocation.mX, mAudioLocation.mY));
			if (d[i] < 0.00001f) {
				mLevels[i] = 1;
				nearestIndex0 = i;
				return;
			}

			if (d[i] > dMax)
				dMax = d[i];

			if (d[i] < dMin) {
				dMin = d[i];
				nearestIndex0 = i;
			}
		}
		

		dMin = FLT_MAX;
		for (i32_t i = 0; i < 4; i++) {
			if (i != nearestIndex0 && d[i] < dMin) {
				dMin = d[i];
				nearestIndex1 = i;
			}
		}

		if (dMax > 0) {
			for (i32_t i = 0; i < 4; i++)
				d[i] /= dMax;
		}
		

		GrVec3d _p3 = mAudioLocation.locToPos();
		GrVec2d p(_p3.mX, _p3.mY);
		p.setLength(1.0);

		i32_t index0 = 0, index1 = 0, index2 = 0, index3 = 0;
		if ((nearestIndex0 == 0 && nearestIndex1 == 1) || (nearestIndex0 == 1 && nearestIndex1 == 0)) {
			index0 = 0; index1 = 1; index2 = 2; index3 = 3;
		}
		else if ((nearestIndex0 == 1 && nearestIndex1 == 2) || (nearestIndex0 == 2 && nearestIndex1 == 1)) {
			index0 = 1; index1 = 2; index2 = 3; index3 = 0;
			
		}
		else if ((nearestIndex0 == 2 && nearestIndex1 == 3) || (nearestIndex0 == 3 && nearestIndex1 == 2)) {
			index0 = 2; index1 = 3; index2 = 0; index3 = 1;
		}
		else {
			index0 = 3; index1 = 0; index2 = 1; index3 = 2;
		}

		r32_t d1 = cfInv * p.distance(v[index0]);	// + cf * 0.5f;
		r32_t d0 = cfInv * p.distance(v[index1]);	// + cf * 0.5f;
		r32_t sum = d0 + d1;
		if (sum > 0) {
			d0 /= sum;
			d1 /= sum;
		}

		mLevels[index0] = powf(d0, 0.8f) * cfInv;
		mLevels[index1] = powf(d1, 0.8f) * cfInv;
		
		mLevels[index0] += cf * powf(0.25f, 0.8f);
		mLevels[index1] += cf * powf(0.25f, 0.8f);
		mLevels[index2] += cf * powf(0.25f, 0.8f);
		mLevels[index3] += cf * powf(0.25f, 0.8f);
	}
	
	_mMustUpdate = false;

	// TODO: 5.1, 7.1 ...
}



r32_t GrAudioLocationSystem::getLevel(i32_t index) noexcept {

	_update();
	return index >= 0 && index < MAX_CHANNEL_COUNT ? mLevels[index] : 0;
}
	
	
	
void GrAudioLocationSystem::lookUpLevels(r32_t *outLevels) noexcept {
		
	if (mListeningSystem == GrAudioListeningSystem::Quadra) {
		GrVec2f l(mAudioLocation.mX, mAudioLocation.mY);
		GrVec2f pos = l.locToPos();
		pos.mX = (pos.mX + 1.0) * 0.5;
		pos.mY = (pos.mY + 1.0) * 0.5;
		_gQuadraLUT->lookUp(pos, outLevels);
	}
}



GrRGB GrAudioLocationSystem::getColorForLocation(const GrVec2f &location) noexcept {
	
	GrRGB rgb;
	// rgb.setByPosOnCircle(location.mX, location.mY);  // Todo: !!!!
	return rgb;
}



GrRGB GrAudioLocationSystem::getColorForPos(const GrVec2f &pos) noexcept {
	
	return getColorForLocation(pos.posToLoc());
}
