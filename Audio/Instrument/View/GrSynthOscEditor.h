//
//  GrSynthOscEditor.h
//  GrLib
//
//  Created by Roald Christesen on 22.09.16.
//

#ifndef __GrSynthOscEditor_h__
#define __GrSynthOscEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthOscEditor : public GrSynthEditor {

public:
	
	enum {
		TAG_WAVEFORM = 1,
		TAG_LOAD_WAVEFORM,
		TAG_TRANSPOSE_SWITCH,
		TAG_TRANSPOSE,
		TAG_TUNE_SWITCH,
		TAG_TUNE,
		TAG_RANDOM_SWITCH,
		TAG_RANDOM,
		TAG_PITCH_SCALE_SWITCH,
		TAG_PHASE_SWITCH,
		TAG_PHASE,
		TAG_PHASE_RANDOM,
		TAG_MOD1_SWITCH,
		TAG_MOD1_AMOUNT,
		TAG_MOD2_SWITCH,
		TAG_MOD2_AMOUNT,
		TAG_WAVE_MOD_SWITCH,
		TAG_WAVE_MOD_AMOUNT,
		TAG_WAVE_MOD_SPAN,
		TAG_PIVOT,
		TAG_SCALE,
		TAG_INVERT_WAVE,
		TAG_INVERT_POLARITY,
		TAG_TUNE_BEAT_MODE,
		TAG_HARD_ATTACK,
		TAG_HARMONIC,
		TAG_DRIVE_MODE,
		TAG_DRIVE,
		TAG_BIT_DEPTH_SWITCH,
		TAG_BIT_DEPTH,
		TAG_MULTI_SWITCH,
		TAG_MULTI_COUNT,
		TAG_DISTRIBUTION,
		TAG_DISTRIBUTION_POW,
        TAG_FEEDBACK_AMOUNT,
        TAG_FEEDBACK_DELAY
	};


protected:
	
	GrWaveView *mWaveView;

	
public:
	GrSynthOscEditor() noexcept;
	virtual ~GrSynthOscEditor() noexcept;
	
	virtual void updateEditorView() noexcept;
	void updateWaveformDisplay() const noexcept;
	
	static void _action(GrComponent *component, i32_t tag, void *infoPtr);

	bool loadWaveform() noexcept;
};



#endif  /* __GrSynthOscEditor_h__ */
