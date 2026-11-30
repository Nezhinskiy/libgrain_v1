//
//  GrainMusicStepper.h
//  Grain
//
//  Created by Roald Christesen on 03.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#ifndef GrainMusicStepper_h
#define GrainMusicStepper_h

#include "Grain.h"
#include "GrainTypes.h"
#include "GrainMusicNote.h"



class GrainAudioScoreSegment;



class GrainMusicStepperPos
{
public:
	int32_t bar;
	int32_t beat;
	real32_t distance;

public:
	void reset();
	void set(int32_t bar, int32_t beat, real32_t distance);
};



class GrainMusicStepper
{
public:
	enum
	{
		MAX_CHORD_SIZE = 32
	};
	
public:
	GrainAudioScoreSegment *scoreSegment;
	
	GrainMusicStepperPos currPos;
	GrainMusicStepperPos prevPos;

	int16_t layer;
	
	real32_t prevFreq;
	int16_t prevTicks;
	int16_t prevUnits;
	uint8_t prevVelocity;
	real32_t prevLength;
	
	int32_t rememberedBar;
	int32_t rememberedBeat;
	real64_t rememberedDistance;
	
	int32_t chordNoteCount;
	real32_t chordNoteFreq[MAX_CHORD_SIZE];

	real32_t posOffset;		// Can bring the notes before or after the precise timing
	bool posNoiseActive;
	real32_t posNoiseMin;
	real32_t posNoiseMax;
	real32_t posLimitMin;
	real32_t posLimitMax;

	bool freqNoiseActive;
	bool freqNoiseReflectMode;
	real32_t freqNoiseMin;
	real32_t freqNoiseMax;
	
	real32_t velocityScale;
	real32_t referenceFreq;

	
public:
	GrainMusicStepper();
	
	void reset(real32_t referenceFreq = 440.0f);

	void setReferenceFreq(real32_t freq);
	void setLayer(int16_t layer);
	
	void setPosOffset(real32_t offset);
	void clearPosOffset();
	void activatePosNoise();
	void deactivatePosNoise();
	void setPosNoise(real32_t noiseMin, real32_t noiseMax, real32_t limitMin, real32_t limitMax);

	void activateFreqNoise();
	void deactivateFreqNoise();
	void setFreqNoise(real32_t noiseMin, real32_t noiseMax);
	
	void setVelocity(real32_t velocity);

	
	void step(int16_t ticks, int16_t units);

	void addFreq(int16_t ticks, int16_t units, real32_t freq, uint8_t velocity, real32_t length);
	void addNote(int16_t ticks, int16_t units, int16_t note, int16_t oct, uint8_t velocity, real32_t length);
	void addNote(int16_t ticks, int16_t units, GrainMusicNote musicNote, uint8_t velocity, real32_t length);
	void addPitch(int16_t ticks, int16_t units, real32_t pitch, uint8_t velocity, real32_t length);

	void addSame(int16_t ticks, int16_t units, uint8_t velocity, real32_t length);
	void addSame(int16_t ticks, int16_t units, real32_t length);
	void addSame(uint8_t velocity, real32_t length);
	void addSame();
	void addShifted(int16_t ticks, int16_t units, real32_t shift, uint8_t velocity, real32_t length);
	void addShifted(int16_t ticks, int16_t units, real32_t shift, real32_t length);
	void addShifted(real32_t shift, uint8_t velocity, real32_t length);
	void addShifted(real32_t shift, uint8_t velocity);
	void addShifted(real32_t shift);

	void addVoiceFreq(real32_t freq, uint8_t velocity, real32_t length);
	void addVoiceNote(int16_t note, int16_t octave, uint8_t velocity, real32_t length);
	void addVoiceNote(int16_t note, int16_t octave, uint8_t velocity);
	void addVoiceNote(int16_t note, int16_t octave);
	void addVoicePitch(real32_t pitch, uint8_t velocity, real32_t length);

	void addVoiceShifted(real32_t shift, uint8_t velocity, real32_t length);
	void addVoiceShifted(real32_t shift, uint8_t velocity);
	void addVoiceShifted(real32_t shift);

	void addRandomChordNote(int16_t ticks, int16_t units, uint8_t velocity, real32_t length);

	void pause(int16_t ticks, int16_t units);
	void repeat(int32_t n);
	
	real32_t random(real32_t min, real32_t max) { return Grain::random(min, max); }
	real32_t random(real32_t max) { return Grain::random(max); }
	real32_t random() { return Grain::random(); }
	int32_t randomInt(int32_t min, int32_t max) { return Grain::randomInt32(min, max); }
	int32_t randomInt(int32_t max) { return Grain::randomInt32(max); }
	
	void clearChord();
	void addChordFreq(real32_t freq);
	void addChordNote(GrainMusicNote musicNote);
	void addChordNote(int16_t note, int16_t octave);
	void addChordPitch(int32_t pitch);
	void addChordPitch(real32_t pitch);

	real32_t getChordNoteFreq(int32_t index);
	real32_t randomChordNoteFreq();

	GrainMusicStepperPos rememberPos();
	void gotoPos(GrainMusicStepperPos);
	bool posLessThan(GrainMusicStepperPos pos, int32_t bar, int32_t beat);

};


#endif