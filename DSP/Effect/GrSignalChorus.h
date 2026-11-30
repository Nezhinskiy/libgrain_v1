//
//  GrSignalChorus.h
//  GrLib
//
//  Created by Roald Christesen on 13.09.15.
//

#ifndef __GrSignalChorus_h__
#define __GrSignalChorus_h__

#include "GrSignalEffect.h"



class GrLUT1;



class GrSignalChorus : public GrSignalEffect {

public:
	enum {
		MACHINE_STATE_LOW_IN = 0,
		MACHINE_STATE_LOW,
		MACHINE_STATE_HIGH_IN,
		MACHINE_STATE_HIGH
	};


private:
	r32_t mPitchCenter = 0.0f;			// Center in cent
	r32_t mPitchRange = 1.0f;			// Range in cent
	r32_t mModulationRate = 5.0f;		// Modulation rate in Hz
	r32_t mDelayTime = 10.0f;			// Millisecond
	r32_t mDelayAmount = 0.15f;			// [0 - 1]

	
public:
	GrSignalChorus() noexcept {}
	~GrSignalChorus() noexcept {}

	void setPitchCenter(r32_t center) noexcept;
	void setPitchRange(r32_t range) noexcept;
	void setModulationRate(r32_t value) noexcept;
	
	void applyToChannel(GrSignal *signal, i32_t channel, i32_t startIndex, i32_t endIndex) noexcept;
};



#endif  /* __GrSignalChorus_h__ */
