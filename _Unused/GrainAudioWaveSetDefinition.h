//
//  GrainAudioWaveSetDefinition.h
//  Grain
//
//  Created by Roald Christesen on 30.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef GrainAudioWaveSetDefinition_h
#define GrainAudioWaveSetDefinition_h



#include "Grain.h"
#include "GrainAudioWaveSoundDefinition.h"



class GrainAudioWaveSetDefinition
{
public:
	enum
	{
		WAVE_DEFINITION_ARRAY_SIZE = 128	// One wave definition for each MIDI pitch from 0 to 127
	};
	
private:
	GrainAudioWaveSoundDefinition waveDefinitionArray[WAVE_DEFINITION_ARRAY_SIZE];

	
public:
	GrainAudioWaveSetDefinition();
	~GrainAudioWaveSetDefinition();
	

	
	// log
	
	void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};


#endif
