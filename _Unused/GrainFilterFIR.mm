//
//  GrainFilterFIR.mm
//  GrainLib
//
//  Created by Roald Christesen on 09.06.15.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "GrainFilterFIR.h"
#include "Grain.h"
#include "GrainAudio.h"
#include "GrainRingBuffer.h"



GrainFilterFIR::GrainFilterFIR(int32_t tapCount) : GrainFilter() {

	ivFilterType = FilterType::Undefined;

	Grain::clampInt32(&tapCount, 3, INT32_MAX);

	ivTapCount = Grain::clampInt32(tapCount, 3, INT32_MAX);
	ivCenter = ivTapCount / 2;

	ivWindowType = Grain::WINDOW_TYPE_HANNING;
	ivWindowBeta = 0.0f;
	
	ivValid = false;

	ivCoefData = (real32_t *)calloc(ivTapCount * 3, sizeof(real32_t));	// Allocate memory for 3 equal sized buffers
	if (!ivCoefData) {
		ivRingBuffer = nullptr;
		ivWindowCoef = nullptr;
	}
	else {
		ivWindowCoef = ivCoefData ? &ivCoefData[tapCount] : nullptr;
		ivRingBuffer = new GrainRingBuffer(tapCount, ivCoefData ? &ivCoefData[tapCount * 2] : nullptr);

		setWindow(Grain::WINDOW_TYPE_HANNING, 0.0f);
	}
}



GrainFilterFIR::~GrainFilterFIR() {
	free(ivCoefData);
}



void GrainFilterFIR::_validate() {
	
	ivValid = false;

	if (!ivCoefData || !ivRingBuffer || !ivWindowCoef || ivWindowType < 0 || ivWindowType >= Grain::WINDOW_TYPE_COUNT)
		return;
	
	ivValid = true;
}



grain_err_t GrainFilterFIR::setWindow(int16_t windowType, real32_t beta) {
	ivValid = false;

	if (windowType < 0 ||
		windowType >= Grain::WINDOW_TYPE_COUNT)
		return Grain::ERR_BAD_ARGS;

	if (ivTapCount < 3 || !ivWindowCoef)
		return Grain::ERR_SPECIFIC;
	

	ivWindowType = windowType;
	ivWindowBeta = beta;

		
	// "alpha" = 0.0f to prevent a flat top on the window
	// "unityGain" = false to prevent the window gain from getting set to unity

	Grain::window(ivTapCount, 		// windowSize
				  ivWindowType, 	// windowType
				  0.0f, 			// alpha
				  beta,				// beta
				  false,			// unityGain
				  ivWindowCoef);	// outCoef

	_validate();

	return Grain::SUCCESS;
}



void GrainFilterFIR::setCoefficients(const real32_t *coefficients) {

	if (ivCoefData) {
		if (coefficients)
			Grain::copyReal32(ivCoefData, coefficients, ivTapCount);
		else
			Grain::clearReal32(ivCoefData, ivTapCount);
	}
}



bool GrainFilterFIR::setUp(FilterType filterType, real32_t freq, real32_t bandWidth) {

	//	Set up the filter
	//
	//	filterType	- One of 'FilterType::...'
	//	freq		-
	//	bandWith	- The bandWith for bandpass and notch filter types, in number of octaves
	//	windowType	-
	//	winBeta		-
	
	//	1. Calculates the impulse response for a rectangular window
	//	2. Applies the windowing function of choice to the impulse response
	

	if (ivSampleRate < 1)
		return false;

	if (filterType < FilterType::First || filterType > FilterType::Last)
		return false;


	ivFilterType = filterType;

	real32_t omegaC = freq / ivSampleRate * 2.0;
	real32_t argOffset = -(real32_t)(ivTapCount - 1) / 2.0f;


	switch (ivFilterType) {

		case FilterType::LowPass:
			for (int32_t i = 0; i < ivTapCount; i++) {
				real32_t arg = argOffset + i;
				ivCoefData[i] = omegaC * Grain::sinc(omegaC * arg * M_PI);
			}
			break;
			
		case FilterType::HighPass:
			if (ivTapCount % 2) {
				// Odd tap counts
				for (int32_t i = 0; i < ivTapCount; i++) {
					real32_t arg = argOffset + i;
					ivCoefData[i] = Grain::sinc(arg * M_PI) - omegaC * Grain::sinc(omegaC * arg * M_PI);
				}
			}
			else {
				// Even tap counts
				for (int32_t i = 0; i < ivTapCount; i++) {
					real32_t arg = argOffset + i;
					if (arg == 0.0f)
						ivCoefData[i] = 0.0f;
					else
						ivCoefData[i] = cos(omegaC * arg * M_PI) / M_PI / arg + cos(arg * M_PI);
				}
			}
			break;

		case FilterType::BandPass:
			{
				real32_t pitch = GrainAudio::pitchFromFreq(freq);
				real32_t lowFreq = GrainAudio::freqFromPitch(pitch - bandWidth * 6.0f);		// 6 semitones per octave
				real32_t highFreq = GrainAudio::freqFromPitch(pitch + bandWidth * 6.0f);

				real32_t omegaLow = lowFreq / ivSampleRate * 2.0;
				real32_t omegaHigh = highFreq / ivSampleRate * 2.0;
				for (int32_t i = 0; i < ivTapCount; i++) {
					real32_t arg = argOffset + i;
					if (arg == 0.0f)
						ivCoefData[i] = 0.0f;
					else
						ivCoefData[i] = (cos(omegaLow * arg * M_PI) - cos(omegaHigh * arg * M_PI)) / M_PI / arg;
				}
			}
			break;

		case FilterType::Notch:
			{
				// If NumTaps is even for Notch filters, the response at Pi is attenuated

				real32_t pitch = GrainAudio::pitchFromFreq(freq);
				real32_t lowFreq = GrainAudio::freqFromPitch(pitch - bandWidth * 6.0f);		// 6 semitones per octave
				real32_t highFreq = GrainAudio::freqFromPitch(pitch + bandWidth * 6.0f);
			
				real32_t omegaLow = lowFreq / ivSampleRate * 2.0;
				real32_t omegaHigh = highFreq / ivSampleRate * 2.0;
				for (int32_t i = 0; i < ivTapCount; i++) {
					real32_t arg = argOffset + i;
					ivCoefData[i] = Grain::sinc(arg * M_PI) - omegaHigh * Grain::sinc(omegaHigh * arg * M_PI) - omegaLow * Grain::sinc(omegaLow * arg * M_PI);
				}
			}
			break;
			
		default:
			return false;
	}

	Grain::scaleReal32(ivCoefData, ivTapCount, ivWindowCoef);

	_validate();
	
	return true;
}



void GrainFilterFIR::reset() {
	if (ivValid) {
		ivRingBuffer->clear();
		ivRingBuffer->setReadPos(0);
		ivRingBuffer->setWritePos(ivCenter);
	}
}



real32_t GrainFilterFIR::processSample(real32_t input) {

	if (!ivValid)
		return input;
	
	ivRingBuffer->write(input);

	real32_t output = 0.0f;
	for (int32_t i = 0; i < ivTapCount; i++) {
		output += ivRingBuffer->read() * ivCoefData[i];
	}

	ivRingBuffer->skipRead();
	
	return output;
}
