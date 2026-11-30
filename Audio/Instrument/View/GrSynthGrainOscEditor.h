//
//  GrSynthGrainOscEditor.h
//  GrLib
//
//  Created by Roald Christesen on 20.05.19.
//

#ifndef __GrSynthGrainOscEditor_h__
#define __GrSynthGrainOscEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthGrainOscEditor : public GrSynthEditor {
	
public:
	
	enum {
		KNOB_A = 0,
		KNOB_COUNT,

		TEXTFIELD_A = 0,
		TEXTFIELD_COUNT,

		TAG_A = 0,
	};


protected:
	
	GrKnob *mKnobs[KNOB_COUNT];
	GrTextField *mTextFields[TEXTFIELD_COUNT];
//	GrCheckBox *mCheckBoxes[5];

	
public:
	GrSynthGrainOscEditor() noexcept;
	virtual ~GrSynthGrainOscEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthGrainOscEditor_h__ */
