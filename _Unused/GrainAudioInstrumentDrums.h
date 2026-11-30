//
//  GrainAudioInstrumentDrums.h
//  GrainLab
//
//  Created by Roald Christesen on 14.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef GrainAudioInstrumentDrums_h
#define GrainAudioInstrumentDrums_h


#include "GrainAudioInstrument.h"
#include "Grain.h"
#include "GrainMem.h"



class GrainAudioBuffer;




class GrainAudioInstrumentDrumsSoundFile
{
public:
	int16_t triggerPitch;		// Pitch that triggers the sound
	int16_t groupID;			// Sounds in same group can´t play together, ie. hihat ...
								// sounds with "groupID" = 0 are always independent
	char *name;
	char *filePath;
};



class GrainAudioInstrumentDrumsSound
{
public:
	int16_t triggerPitch;		// Pitch that triggers the sound
	int16_t groupID;			// Sounds in same group can´t play together, for example hi hat ...
								// sounds with 'groupID' = 0 are always independent
	char *name;
	GrainAudioBuffer *audioBuffer;
	
public:
	GrainAudioInstrumentDrumsSound();
	~GrainAudioInstrumentDrumsSound();

	void init();
	void set(GrainAudioInstrumentDrumsSoundFile *drumSoundFile);
};



class GrainAudioInstrumentDrums : public GrainAudioInstrument
{
public:
	enum
	{
		LOWEST_SOUND_PITCH = 24,
		HIGHEST_SOUND_PITCH = 96,
		SOUND_IN_SET_COUNT = HIGHEST_SOUND_PITCH - LOWEST_SOUND_PITCH + 1
	};
	
private:
	GrainAudioInstrumentDrumsSound sounds[SOUND_IN_SET_COUNT];
	
public:
	GrainAudioInstrumentDrums(int32_t sampleRate);

	
	// Must override these

	virtual grain_err_t render(GrainAudioRenderNote *renderNote, int32_t *outSampleCount);
	virtual void writeLog(const char *name = nullptr, int16_t indent = 0, FILE *stream = stdout);
};


#endif
