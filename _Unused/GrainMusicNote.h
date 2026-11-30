//
//  GrainMusicNote.h
//	GrainLib
//
//  Created by Roald Christesen on 03.05.15.
//
//

#ifndef __GrainMusicNote_h__
#define __GrainMusicNote_h__



#include "GrainTypes.h"



class GrainMusicNote {

public:
	int16_t ivNote;		// C ~ 0
	int16_t ivOctave;
	real32_t ivCent;	// 1200 cent per octave
	
public:
	GrainMusicNote();
	GrainMusicNote(int16_t note, int16_t octave);
	GrainMusicNote(int16_t note, int16_t octave, real32_t cent);
	GrainMusicNote(GrainMusicNote *musicNote);
	GrainMusicNote(real32_t pitch);

	void set(int16_t note, int16_t octave, real32_t cent = 0.0f);
	void set(GrainMusicNote *musicNote);
	void setByPitch(real32_t pitch);
	
	void shift(int32_t amount);

	real32_t getPitch();
	int32_t getIntPitch();
	real32_t getFreq(real32_t referenceFreq = 440.0f);
};



#endif
