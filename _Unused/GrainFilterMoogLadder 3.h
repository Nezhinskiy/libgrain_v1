//
//  GrainFilterMoogLadder.h
//	GrainLib
//
//  Created by Roald Christesen on 30.09.16.
//  Copyright (c) 2016 Roald Christesen. All rights reserved.
//

#ifndef __GrainFilterMoogLadder_h__
#define __GrainFilterMoogLadder_h__



#include "GrainTypes.h"
#include "GrainFilter.h"



class GrainFilterMoogLadder : public GrainFilter {

protected:
	real64_t ivFreq = 1000.0;		// Cutoff frequency in Hz
	real64_t ivResonance = 0.0;		// Resonance, 0 - 1
	real64_t ivDrive = 0.5;

	real64_t _iv_p;
	real64_t _iv_q;
	real64_t _iv_state[4], _iv_output;

	static const real64_t gGainTable[];


public:
	GrainFilterMoogLadder(int32_t sampleRate) noexcept;
	~GrainFilterMoogLadder() noexcept;

	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;

	virtual void setFreq(real32_t freq) noexcept { setFreq(freq, ivResonance); }
	virtual void setFreq(real32_t freq, real32_t resonance) noexcept;
	
	virtual void reset() noexcept;
	virtual real32_t processSample(real32_t input) noexcept;
	
	
	void _computeQ() noexcept;
	static inline real64_t _saturate(real64_t input) noexcept;
	static inline real64_t _crossfade( real64_t amount, real64_t a, real64_t b) noexcept;

};



#endif
