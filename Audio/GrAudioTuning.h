//
//  GrAudioTuning.h
//  GrLib
//
//  Created by Roald Christesen on 05.05.15.
//

#ifndef __GrAudioTuning_h__
#define __GrAudioTuning_h__

#include "Gr.h"
#include "GrAudio.h"
#include "GrLUT1.h"
#include "GrRefOb.h"



/*
 *	GrAudioTuning
 *
 *	Class for instrument tunings
 *	Can be used to build classical or experimental tunings of nearly all kind.
 *
 *	'octaveTuning' is used for same tunings in all octaves
 *	'individualTuning' covers all MIDI pitches from C1 to G9
 *
 *	-1 tunes down to the next lower pitch
 *	+1 tunes up to the next higher pitch
 *
 ********************************************************************************/



class GrAudioTuning : public GrRefOb {

private:
	r32_t mOctaveTuning[GrAudio::PITCHES_PER_OCTAVE];
	r32_t mIndividualTuning[GrAudio::MIDI_PITCH_COUNT];

	GrLUT1 *_mPitchLUT;
	bool _mMustUpdate;


public:
	GrAudioTuning() noexcept;
	~GrAudioTuning() noexcept;

	virtual const char *className() const noexcept { return "GrAudioTuning"; }

	
	void reset() noexcept;
	void resetOctave() noexcept;
	void resetIndividual() noexcept;
	
	void justIntonationOctave() noexcept;
	
	void tuneOctaveKey(i32_t key, r32_t tuning) noexcept;
	void tuneIndividualPitch(i32_t pitch, r32_t tuning) noexcept;

	r32_t getTunedPitch(r32_t pitch) noexcept;
	
	void _updateLUT() noexcept;
};



#endif  /* __GrAudioTuning_h__ */
