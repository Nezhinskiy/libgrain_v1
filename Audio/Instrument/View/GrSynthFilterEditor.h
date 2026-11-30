//
//  GrSynthFilterEditor.h
//  GrLib
//
//  Created by Roald Christesen on 25.09.16.
//

#ifndef __GrSynthFilterEditor_h__
#define __GrSynthFilterEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthFilterEditor : public GrSynthEditor {
	
public:
	
	enum {
		TAG_FILTER_TYPE = 1,
		TAG_RANGE,
		TAG_RANGE_LABEL,
		TAG_FREQ_A,
		TAG_PITCH_A,
		TAG_FREQ_B,
		TAG_PITCH_B,
		TAG_KEYB_TRACK_SWITCH,
		TAG_KEYB_TRACK,
		TAG_RESONANCE_LABEL,
		TAG_RESONANCE_SWITCH,
		TAG_RESONANCE,
		TAG_AMOUNT,
		TAG_VELOCITY_LABEL,
		TAG_VELOCITY,
		TAG_VELOCITY_INVERT,
		TAG_MOD1_SWITCH,
		TAG_MOD1_AMOUNT,
		TAG_MOD2_SWITCH,
		TAG_MOD2_AMOUNT,
        TAG_FEEDBACK_LABEL,
        TAG_FEEDBACK_SWITCH,
        TAG_FEEDBACK,
        TAG_STAGES_LABEL,
        TAG_STAGES
	};


protected:

public:
	GrSynthFilterEditor() noexcept;
	virtual ~GrSynthFilterEditor() noexcept;

	virtual void updateEditorView() noexcept;

	void updateFreqATextField() noexcept;
	void updateFreqBTextField() noexcept;
	void setPitchAByFreq(r32_t freq) noexcept;
	void setPitchBByFreq(r32_t freq) noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthFilterEditor_h__ */
