//
//  GrainMusicNote.mm
//	GrainLib
//
//  Created by Roald Christesen on 03.05.15.
//
//

#include "GrainMusicNote.h"
#include "GrainAudio.h"



GrainMusicNote::GrainMusicNote() {
	set(GrainAudio::A, 4);
}



GrainMusicNote::GrainMusicNote(int16_t note, int16_t octave) {
	set(note, octave);
}



GrainMusicNote::GrainMusicNote(int16_t note, int16_t octave, real32_t cent) {
	set(note, octave, cent);
}



GrainMusicNote::GrainMusicNote(GrainMusicNote *musicNote) {
	if (musicNote)
		*this = *musicNote;
	else {
		set(GrainAudio::A, 4);
	}
}



GrainMusicNote::GrainMusicNote(real32_t pitch) {
	setByPitch(pitch);
}



void GrainMusicNote::set(int16_t note, int16_t octave, real32_t cent) {
	ivNote = note;
	ivOctave = octave;
	ivCent = cent;
}



void GrainMusicNote::set(GrainMusicNote *musicNote) {
	*this = *musicNote;
}



void GrainMusicNote::setByPitch(real32_t pitch) {
	ivNote = GrainAudio::noteClassFromPitch(pitch);
	ivOctave = floor((real32_t)(pitch - 12) / 12.0f);
	ivCent = (pitch - getIntPitch()) * 100.0f;
}



void GrainMusicNote::shift(int32_t amount) {
	setByPitch(getPitch() + amount);
}



real32_t GrainMusicNote::getPitch() {
	return GrainAudio::PITCH_C0 + (ivNote - GrainAudio::C) + (ivOctave * 12) + ivCent * 0.01f;
}



int32_t GrainMusicNote::getIntPitch() {
	return GrainAudio::PITCH_C0 + (ivNote - GrainAudio::C) + (ivOctave * 12);
}



real32_t GrainMusicNote::getFreq(real32_t referenceFreq) {
	return GrainAudio::freqFromPitch(getPitch(), referenceFreq);
}


