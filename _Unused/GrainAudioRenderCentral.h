//
//  GrainAudioRenderCentral.h
//  Grain
//
//  Created by Roald Christesen on 18.05.16.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef __GrainAudioRenderCentral_h__
#define __GrainAudioRenderCentral_h__


#include "GrainRefOb.h"
#include "GrainLUT1.h"
#include "GrainAudioTuning.h"



class GrainMusicRenderSegment;



class GrainAudioRenderCentral : public GrainRefOb {
	
public:
	enum {
		ERR_UNABLE_TO_ALLOCATE_PITCH_LUT = Grain::ERR_SPECIFIC,
		ERR_UNABLE_TO_SET_PITCH_LUT_RESOLUTION,
		ERR_UNABLE_TO_ALLOCATE_AMPLITUDE_LUT,
		ERR_UNABLE_TO_SET_AMPLITUDE_LUT_RESOLUTION,
	};

private:


public:
	GrainAudioRenderCentral() noexcept;
	virtual ~GrainAudioRenderCentral() noexcept;
	
	
	virtual const char *getClassName() const noexcept { return "GrainAudioRenderCentral"; }
	virtual int32_t getClassID() const noexcept { return (int32_t)GrainClassID::GrainAudioRenderCentral; }
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout) const noexcept;


	// Get
	
	// Set
};



#endif
