//
//  GrSynthLFOEditor.h
//  GrLib
//
//  Created by Roald Christesen on 12.12.16.
//

#ifndef __GrSynthLFOEditor_h__
#define __GrSynthLFOEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthLFOEditor : public GrSynthEditor {
	
public:
	
	enum {
		CHECKBOX_RESTART = 0,
		CHECKBOX_BIPOLAR,
		CHECKBOX_COUNT,

		POPUP_WAVEFORM_TYPE = 0,
		POPUP_COUNT,

		TAG_WAVEFORM = 1,
		TAG_RESTART,
		TAG_BIPOLAR,
		TAG_FREQ,
		TAG_RANDOM_SWITCH,
		TAG_RANDOM_AMOUNT,
		TAG_MOD1_SWITCH,
		TAG_MOD1_AMOUNT,
		TAG_MOD2_SWITCH,
		TAG_MOD2_AMOUNT,
		TAG_DELAY_SWITCH,
		TAG_DELAY,
		TAG_FADE_IN,
		TAG_MODIFY,
		TAG_LPF_FREQ
	};


protected:	

	
public:
	GrSynthLFOEditor() noexcept;
	virtual ~GrSynthLFOEditor() noexcept;

	virtual void updateEditorView() noexcept;
	
	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthLFOEditor_h__ */
