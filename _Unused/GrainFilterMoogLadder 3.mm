//
//  GrainFilterMoogLadder.mm
//  GrainLib
//
//  Created by Roald Christesen on 30.09.16.
//  Copyright (c) 2015 Roald Christesen. All rights reserved.
//

#include "GrainFilterMoogLadder.h"
#include "Grain.h"
#include "GrainLog.h"
#include "GrainAudio.h"



const real64_t GrainFilterMoogLadder::gGainTable[] = {
	
	0.999969, 0.990082, 0.980347, 0.970764, 0.961304, 0.951996, 0.94281,  0.933777,
	0.924866, 0.916077, 0.90741,  0.898865, 0.890442, 0.882141, 0.873962, 0.865906,
	0.857941, 0.850067, 0.842346, 0.834686, 0.827148, 0.819733, 0.812378, 0.805145,
	0.798004, 0.790955, 0.783997, 0.77713,  0.770355, 0.763672, 0.75708 , 0.75058,
	0.744141, 0.737793, 0.731537, 0.725342, 0.719238, 0.713196, 0.707245, 0.701355,
	0.695557, 0.689819, 0.684174, 0.678558, 0.673035, 0.667572, 0.66217,  0.65686,
	0.651581, 0.646393, 0.641235, 0.636169, 0.631134, 0.62619,  0.621277, 0.616425,
	0.611633, 0.606903, 0.602234, 0.597626, 0.593048, 0.588531, 0.584045, 0.579651,
	0.575287, 0.570953, 0.566681, 0.562469, 0.558289, 0.554169, 0.550079, 0.546051,
	0.542053, 0.538116, 0.53421,  0.530334, 0.52652,  0.522736, 0.518982, 0.515289,
	0.511627, 0.507996, 0.504425, 0.500885, 0.497375, 0.493896, 0.490448, 0.487061,
	0.483704, 0.480377, 0.477081, 0.473816, 0.470581, 0.467377, 0.464203, 0.46109,
	0.457977, 0.454926, 0.451874, 0.448883, 0.445892, 0.442932, 0.440033, 0.437134,
	0.434265, 0.431427, 0.428619, 0.425842, 0.423096, 0.42038,  0.417664, 0.415009,
	0.412354, 0.409729, 0.407135, 0.404572, 0.402008, 0.399506, 0.397003, 0.394501,
	0.392059, 0.389618, 0.387207, 0.384827, 0.382477, 0.380127, 0.377808, 0.375488,
	0.37323,  0.370972, 0.368713, 0.366516, 0.364319, 0.362122, 0.359985, 0.357849,
	0.355713, 0.353607, 0.351532, 0.349457, 0.347412, 0.345398, 0.343384, 0.34137,
	0.339417, 0.337463, 0.33551,  0.333588, 0.331665, 0.329773, 0.327911, 0.32605,
	0.324188, 0.322357, 0.320557, 0.318756, 0.316986, 0.315216, 0.313446, 0.311707,
	0.309998, 0.308289, 0.30658,  0.304901, 0.303223, 0.301575, 0.299927, 0.298309,
	0.296692, 0.295074, 0.293488, 0.291931, 0.290375, 0.288818, 0.287262, 0.285736,
	0.284241, 0.282715, 0.28125,  0.279755, 0.27829,  0.276825, 0.275391, 0.273956,
	0.272552, 0.271118, 0.269745, 0.268341, 0.266968, 0.265594, 0.264252, 0.262909,
	0.261566, 0.260223, 0.258911, 0.257599, 0.256317, 0.255035, 0.25375
};



GrainFilterMoogLadder::GrainFilterMoogLadder(int32_t sampleRate) noexcept : GrainFilter(sampleRate) {

	setFreq(1000.0f, 0.0f); 	// normalized cutoff frequency
	reset();
}



GrainFilterMoogLadder::~GrainFilterMoogLadder() noexcept {
}



void GrainFilterMoogLadder::writeLog(const char *name, int16_t indent, FILE *stream) const noexcept {
	
	GrainFilter::writeLog(name ? name : "GrainFilterMoogLadder", indent, stream);
	indent++;
	
	GrainLog log(stream, indent + 1);
	log.real32("ivFreq", ivFreq);
	log.real32("ivResonance", ivResonance);
	log.real32("ivDrive", ivDrive);
}



void GrainFilterMoogLadder::setFreq(real32_t freq, real32_t resonance) noexcept {

	GRAIN_CLAMP(freq, 30.0f, 18000.0f);
	GRAIN_CLAMP(resonance, 0.0f, 1.0f);

	if (freq != ivFreq || resonance != ivResonance) {
		
		ivFreq = freq;
		ivResonance = resonance;
		
		// Setting pole coefficient based on frequency
		
		real64_t fc = (ivFreq + ivFreq) / ivSampleRate;
		real64_t x2 = fc * fc;
		real64_t x3 = fc * x2;
		
		
		// Cubic fit by DFL, not 100% accurate but better than nothing ...
		
		_iv_p = -0.69346 * x3 - 0.59515 * x2 + 3.2937 * fc - 1.0072;
		
		_computeQ();
	}
}



void GrainFilterMoogLadder::reset() noexcept {

	memset(_iv_state, 0, sizeof(_iv_state));
	_iv_p = 0.0;
	_iv_q = 0.0;
	_iv_output = 0.0;
}



real32_t GrainFilterMoogLadder::processSample(real32_t input) noexcept {
	
	_iv_output = 0.25 * (input - _iv_output); 	// Negative feedback
		
	for (int32_t pole = 0; pole < 4; pole++) {
		
		real64_t temp = _iv_state[pole];
		_iv_output = _iv_output + _iv_p * (_iv_output - temp);
//		_iv_output = _saturate(_iv_output + _iv_p * (_iv_output - temp));
		_iv_state[pole] = _iv_output;
		_iv_output = _iv_output + temp;
//		_iv_output = _saturate(_iv_output + temp);
	}

	real64_t lp = _iv_output;	// Lowpass signal
	
//	real64_t hp = input - _iv_output;	// Highpass signal
//	real64_t bandpass = 3 * _iv_state[2] - lp; 	// Bandpass signal (got this one from paul kellet)
	
	_iv_output *= _iv_q;	// Scale the feedback
	
	return lp;
}



void GrainFilterMoogLadder::_computeQ() noexcept {
	
	if (ivResonance < FLT_EPSILON) {
		_iv_q = 0.0;
	}
	else {
		real64_t ix = _iv_p * 99;
		int64_t ixInt = (int64_t)floor(ix);
		GRAIN_CLAMP(ixInt, -99, 98);
		real64_t ixFrac = ix - ixInt;
		_iv_q = ivResonance * _crossfade(ixFrac, gGainTable[ixInt + 99], gGainTable[ixInt + 100]);
	}
}



real64_t GrainFilterMoogLadder::_saturate(real64_t input) noexcept {
	
	// Clamp without branching

	#define _limit 0.95
	real64_t x1 = fabs(input + _limit);
	real64_t x2 = fabs(input - _limit);
	return 0.5 * (x1 - x2);
	#undef _limit
}



real64_t GrainFilterMoogLadder::_crossfade(real64_t amount, real64_t a, real64_t b) noexcept {

	return (1.0 - amount) * a + amount * b;
}



