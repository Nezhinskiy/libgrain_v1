//
//  GrainAudioInstrumentAdditive.h
//  GrainLab
//
//  Created by Roald Christesen on 06.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef GrainAudioInstrumentAdditive_h
#define GrainAudioInstrumentAdditive_h


#include "GrainAudioInstrument.h"
#include "GrainAudioPartials.h"



class GrainAudioPartials;



class GrainAudioInstrumentAdditive : public GrainAudioInstrument
{
public:
	enum
	{
		PARTIALS_COUNT = 4,
		PARTIALS_RESOLUTION = 1024
	};
	
private:
	GrainAudioPartials *partials[PARTIALS_COUNT];

public:
	GrainAudioInstrumentAdditive(int32_t sampleRate);
	
	
	GrainAudioPartials *getPartials(int32_t index);
	
	
	virtual grain_err_t render(GrainAudioRenderNote *renderNote, int32_t *outSampleCount);
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};


#endif
