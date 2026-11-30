//
//  GrSynthConnectorEditor.h
//  GrLib
//
//  Created by Roald Christesen on 09.05.17.
//

#ifndef __GrSynthConnectorEditor_h__
#define __GrSynthConnectorEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthConnectorEditor : public GrSynthEditor {
	
public:
	
	enum {
		KNOB_LOW = 0,
		KNOB_HIGH,
		KNOB_MOD_INTENSITY,
		KNOB_BIT_DEPTH,
		KNOB_SAMPLE_STEP,
		KNOB_COUNT,

		TEXTFIELD_LOW = 0,
		TEXTFIELD_HIGH,
		TEXTFIELD_MOD_INTENSITY,
		TEXTFIELD_COUNT,
		
		POPUP_MOD_SOURCE = 0,
		POPUP_MOD_CURVE,
		POPUP_COUNT,
		
		CHECKBOX_INVERT = 0,
		CHECKBOX_STATIC_VALUE,
		CHECKBOX_COUNT,

		TAG_LOW = 0,
		TAG_HIGH,
		TAG_MOD_INTENSITY,
		TAG_MOD_SOURCE,
		TAG_MOD_INVERT,
		TAG_STATIC_VALUE,
		TAG_BIT_DEPTH,
		TAG_SAMPLE_STEP,
	};


protected:
	
	GrKnob *mKnobs[KNOB_COUNT];
	GrTextField *mTextFields[TEXTFIELD_COUNT];
	GrPopUpButton *mPopUpButtons[POPUP_COUNT];
	GrCheckBox *mCheckBoxes[CHECKBOX_COUNT];

	
public:
	GrSynthConnectorEditor() noexcept;
	virtual ~GrSynthConnectorEditor() noexcept;

	virtual void updateEditorView() noexcept;
	
	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthConnectorEditor_h__ */
