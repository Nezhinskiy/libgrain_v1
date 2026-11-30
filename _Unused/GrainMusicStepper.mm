//
//  GrainMusicStepper.mm
//  Grain
//
//  Created by Roald Christesen on 03.05.15.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#include "GrainMusicStepper.h"
#include "GrainAudioScoreSegment.h"

#include "Grain.h"
#include "GrainTypes.h"
#include "GrainLog.h"
#include "GrainAudio.h"



void GrainMusicStepperPos::reset()
{
	set(0, 0, 0.0f);
}



void GrainMusicStepperPos::set(int32_t bar, int32_t beat, real32_t distance)
{
	this->bar = bar;
	this->beat = beat;
	this->distance = distance;
}



GrainMusicStepper::GrainMusicStepper()
{
	reset();
}


void GrainMusicStepper::reset(real32_t referenceFreq)
{
	scoreSegment = nullptr;

	currPos.reset();
	prevPos.reset();
	
	layer = 0;

	prevFreq = GrainMusicNote(GrainAudio::C, 3).getFreq(referenceFreq);
	prevTicks = 4;
	prevUnits = 4;
	prevVelocity = 100;
	prevLength = 0.75f;
	
	rememberedBar = 0;
	rememberedBeat = 0;
	rememberedDistance = 0.0f;
	
	posOffset = 0.0f;
	posNoiseActive = false;
	posNoiseMin = 0.0f;
	posNoiseMax = 0.2f;
	posLimitMin = 0.0f;
	posLimitMax = 0.2f;
	
	freqNoiseActive = false;
	freqNoiseReflectMode = false;
	freqNoiseMin = 1.007f;
	freqNoiseMin = 1.007f;
	
	velocityScale = 1.0f;
	this->referenceFreq = referenceFreq;

	chordNoteCount = 0;
}



void GrainMusicStepper::setReferenceFreq(real32_t freq)
{
	referenceFreq = freq;
}



void GrainMusicStepper::setLayer(int16_t layer)
{
	if (layer >= GrainAudioScoreSegment::LAYER_MIN && layer <= GrainAudioScoreSegment::LAYER_MAX)
		this->layer = layer;
}



void GrainMusicStepper::setPosOffset(real32_t offset) { posOffset = offset; }
void GrainMusicStepper::clearPosOffset() { posOffset = 0.0f; }
void GrainMusicStepper::activatePosNoise() { posNoiseActive = true; }
void GrainMusicStepper::deactivatePosNoise() { posNoiseActive = false; }


void GrainMusicStepper::setPosNoise(real32_t noiseMin, real32_t noiseMax, real32_t limitMin, real32_t limitMax)
{
	posNoiseMin = noiseMin;
	posNoiseMax = noiseMax;
	posLimitMin = limitMin;
	posLimitMax = limitMax;
}


void GrainMusicStepper::activateFreqNoise() { freqNoiseActive = true; }
void GrainMusicStepper::deactivateFreqNoise() { freqNoiseActive = false; }


void GrainMusicStepper::setFreqNoise(real32_t noiseMin, real32_t noiseMax)
{
	freqNoiseMin = noiseMin;
	freqNoiseMax = noiseMax;
}


void GrainMusicStepper::setVelocity(real32_t velocity) { velocityScale = velocity; }



void GrainMusicStepper::step(int16_t ticks, int16_t units)
{
	if (scoreSegment == nullptr)
		return;


	// Step forward
	
	real64_t rBarStep = (real64_t)ticks / units;
	int64_t iBarStep = (int64_t)rBarStep;
	
	real64_t rBeatStep = (rBarStep - iBarStep) * scoreSegment->getBeatUnit();
	int64_t iBeatStep = (int64_t)rBeatStep;
	
	currPos.bar += iBarStep;
	
	currPos.distance += (real32_t)(rBeatStep - iBeatStep);
	if (currPos.distance >= 1.0)
	{
		int32_t n = (int32_t)currPos.distance;
		currPos.beat += n;
		currPos.distance -= n;
	}
	
	currPos.beat += iBeatStep;
	if (currPos.beat >= scoreSegment->getBeatUnit())
	{
		int32_t n = currPos.beat / scoreSegment->getBeatUnit();
		currPos.bar += n;
		currPos.beat -= n * scoreSegment->getBeatUnit();
	}
}



void GrainMusicStepper::addFreq(int16_t ticks, int16_t units, real32_t freq, uint8_t velocity, real32_t length)
{
	if (scoreSegment == nullptr)
		return;
	
	if (ticks < 1 || units < 1)
		return;
	
	
	GrainAudioNote note;
	
	note.layer = layer;
	
	note.beat = currPos.bar * scoreSegment->getBeatUnit() + currPos.beat;
	note.distance = currPos.distance + posOffset;
	if (posNoiseActive)
	{
		real32_t delta = (real32_t)ticks / units * scoreSegment->getBeatUnit() * random(posNoiseMin, posNoiseMax);
		Grain::clampReal32(&delta, posLimitMin, posLimitMax);
		note.distance += delta;
	}

	note.velocity = (real32_t)velocity * 0.01f * velocityScale;
	note.length = (real32_t)ticks / units * length * scoreSegment->getBeatUnit();	// TODO: bar
	note.freq = freq;
	if (freqNoiseActive)
		note.freq *= random(1.0 / freqNoiseMin, 1.0 * freqNoiseMin);
	
	scoreSegment->addNote(&note);
	
	
	// Set the values as previous note (used for repitations, chords ...)
	
	prevPos = currPos;
	prevTicks = ticks;
	prevUnits = units;
	prevFreq = freq;
	prevVelocity = velocity;
	prevLength = length;

	step(ticks, units);
}



void GrainMusicStepper::addNote(int16_t ticks, int16_t units, int16_t note, int16_t octave, uint8_t velocity, real32_t length)
{
	real32_t freq = GrainMusicNote(note, octave).getFreq(referenceFreq);
	addFreq(ticks, units, freq, velocity, length);
}



void GrainMusicStepper::addNote(int16_t ticks, int16_t units, GrainMusicNote musicNote, uint8_t velocity, real32_t length)
{
	real32_t freq = musicNote.getFreq(referenceFreq);
	addFreq(ticks, units, freq, velocity, length);
}



void GrainMusicStepper::addPitch(int16_t ticks, int16_t units, real32_t pitch, uint8_t velocity, real32_t length)
{
	real32_t freq = GrainMusicNote(pitch).getFreq(referenceFreq);
	addFreq(ticks, units, freq, velocity, length);
}



void GrainMusicStepper::addSame(int16_t ticks, int16_t units, uint8_t velocity, real32_t length)
{
	addFreq(ticks, units, prevFreq, velocity, length);
}

void GrainMusicStepper::addSame(int16_t ticks, int16_t units, real32_t length)
{
	addFreq(ticks, units, prevFreq, prevVelocity, length);
}

void GrainMusicStepper::addSame(uint8_t velocity, real32_t length)
{
	addFreq(prevTicks, prevUnits, prevFreq, velocity, length);
}


void GrainMusicStepper::addSame()
{
	addFreq(prevTicks, prevUnits, prevFreq, prevVelocity, prevLength);
}


void GrainMusicStepper::addShifted(int16_t ticks, int16_t units, real32_t shift, uint8_t velocity, real32_t length)
{
	real32_t freq = GrainAudio::shiftetFreqByCent(prevFreq, shift * 100.0f);
	addFreq(ticks, units, freq, velocity, length);
}


void GrainMusicStepper::addShifted(int16_t ticks, int16_t units, real32_t shift, real32_t length)
{
	addShifted(ticks, units, shift, prevVelocity, length);
}


void GrainMusicStepper::addShifted(real32_t shift, uint8_t velocity, real32_t length)
{
	addShifted(prevTicks, prevUnits, shift, velocity, length);
}


void GrainMusicStepper::addShifted(real32_t shift, uint8_t velocity)
{
	addShifted(prevTicks, prevUnits, shift, velocity, prevLength);
}


void GrainMusicStepper::addShifted(real32_t shift)
{
	addShifted(prevTicks, prevUnits, shift, prevVelocity, prevLength);
}





void GrainMusicStepper::addVoiceFreq(real32_t freq, uint8_t velocity, real32_t length)
{
	currPos = prevPos;
	addFreq(prevTicks, prevUnits, freq, velocity, length);
}



void GrainMusicStepper::addVoiceNote(int16_t note, int16_t octave, uint8_t velocity, real32_t length)
{
	real32_t freq = GrainMusicNote(note, octave).getFreq(referenceFreq);
	addVoiceFreq(freq, velocity, length);
}


void GrainMusicStepper::addVoiceNote(int16_t note, int16_t octave, uint8_t velocity)
{
	real32_t freq = GrainMusicNote(note, octave).getFreq(referenceFreq);
	addVoiceFreq(freq, velocity, prevLength);
}


void GrainMusicStepper::addVoiceNote(int16_t note, int16_t octave)
{
	real32_t freq = GrainMusicNote(note, octave).getFreq(referenceFreq);
	addVoiceFreq(freq, prevVelocity, prevLength);
}



void GrainMusicStepper::addVoicePitch(real32_t pitch, uint8_t velocity, real32_t length)
{
	real32_t freq = GrainAudio::freqFromPitch(pitch);
	addVoiceFreq(freq, prevVelocity, prevLength);
}



void GrainMusicStepper::addVoiceShifted(real32_t shift, uint8_t velocity, real32_t length)
{
	currPos = prevPos;
	real32_t freq = GrainAudio::shiftetFreqByCent(prevFreq, shift * 100.0f);

	real32_t rememberedFreq = prevFreq;
	addVoiceFreq(freq, velocity, length);
	prevFreq = rememberedFreq;
}


void GrainMusicStepper::addVoiceShifted(real32_t shift, uint8_t velocity)
{
	addVoiceShifted(shift, velocity, prevLength);
}


void GrainMusicStepper::addVoiceShifted(real32_t shift)
{
	addVoiceShifted(shift, prevVelocity, prevLength);
}



void GrainMusicStepper::addRandomChordNote(int16_t ticks, int16_t units, uint8_t velocity, real32_t length)
{
	addFreq(ticks, units, randomChordNoteFreq(), velocity, length);
}


void GrainMusicStepper::pause(int16_t ticks, int16_t units)
{
	prevPos = currPos;
	step(ticks, units);
}


void GrainMusicStepper::repeat(int32_t n)
{
	if (n < 1)
		return;

	Grain::clampInt32(&n, 1, 10000);	// TODO: ???
	while (n--)
		addSame();
}


void GrainMusicStepper::clearChord()
{
	chordNoteCount = 0;
}



void GrainMusicStepper::addChordFreq(real32_t freq)
{
	printf("addChordFreq 0\n");

	if (chordNoteCount < MAX_CHORD_SIZE)
	{
		chordNoteFreq[chordNoteCount] = freq;
		chordNoteCount++;
	}
}



void GrainMusicStepper::addChordNote(GrainMusicNote musicNote)
{
	printf("addChordNote 1\n");
	addChordFreq(musicNote.getFreq(referenceFreq));
}



void GrainMusicStepper::addChordNote(int16_t note, int16_t octave)
{
	printf("addChordNote 2\n");
	addChordFreq(GrainMusicNote(note, octave).getFreq(referenceFreq));
}



void GrainMusicStepper::addChordPitch(int32_t pitch)
{
	printf("addChordPitch 3\n");
	addChordFreq(GrainAudio::freqFromPitch(pitch));
}



void GrainMusicStepper::addChordPitch(real32_t pitch)
{
	printf("addChordPitch 4\n");
	addChordFreq(GrainAudio::freqFromPitch(pitch));
}



real32_t GrainMusicStepper::getChordNoteFreq(int32_t index)
{
	return chordNoteFreq[Grain::clampInt32(index, 0, chordNoteCount - 1)];
}



real32_t GrainMusicStepper::randomChordNoteFreq()
{
	return getChordNoteFreq(Grain::randomInt32(chordNoteCount));
}



GrainMusicStepperPos GrainMusicStepper::rememberPos()
{
	return currPos;
}



void GrainMusicStepper::gotoPos(GrainMusicStepperPos pos)
{
	currPos = pos;
}



bool GrainMusicStepper::posLessThan(GrainMusicStepperPos offsetPos, int32_t bar, int32_t beat)
{
	if (currPos.bar < offsetPos.bar + bar)
		return true;
	if (currPos.bar == (offsetPos.bar + bar) && currPos.beat < beat)
		return true;
	return false;
}

