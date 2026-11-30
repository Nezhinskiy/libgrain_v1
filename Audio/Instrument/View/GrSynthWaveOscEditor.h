//
//  GrSynthWaveOscEditor.h
//  GrLib
//
//  Created by Roald Christesen on 22.09.16.
//

#ifndef __GrSynthWaveOscEditor_h__
#define __GrSynthWaveOscEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthWaveOscEditor : public GrSynthEditor {
	
public:
	
	enum {
		KNOB_TRANSPOSE = 0,
		KNOB_TUNE,
		KNOB_RANDOM,
		KNOB_FM_AMOUNT,
		KNOB_COUNT,

		TEXTFIELD_TRANSPOSE = 0,
		TEXTFIELD_TUNE,
		TEXTFIELD_RANDOM,
		TEXTFIELD_FM_AMOUNT,
		TEXTFIELD_COUNT,

		TAG_TRANSPOSE = 0,
		TAG_TUNE,
		TAG_RANDOM,
		TAG_PITCH_FM_AMOUNT
	};


protected:
	
	GrKnob *mKnobs[KNOB_COUNT];
	GrTextField *mTextFields[TEXTFIELD_COUNT];
//	GrCheckBox *mCheckBoxes[5];

	
public:
	GrSynthWaveOscEditor() noexcept;
	virtual ~GrSynthWaveOscEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthWaveOscEditor_h__ */
