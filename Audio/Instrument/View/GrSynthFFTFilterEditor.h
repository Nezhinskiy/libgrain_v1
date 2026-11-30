//
//  GrSynthFFTFilterEditor.h
//  GrLib
//
//  Created by Roald Christesen on 30.10.16.
//

#ifndef __GrSynthFFTFilterEditor_h__
#define __GrSynthFFTFilterEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthFFTFilterEditor : public GrSynthEditor {
	
public:
	
	enum {
		KNOB_BASE_PITCH = 0,
		KNOB_TRACKING,
		KNOB_SHIFT_MOD,
		KNOB_COUNT,
		
		TEXTFIELD_BASE_PITCH = 0,
		TEXTFIELD_TRACKING,
		TEXTFIELD_SHIFT_MOD,
		TEXTFIELD_COUNT,
		
		TAG_CURVE = 0,
		TAG_BASE_PITCH,
		TAG_TRACKING,
		TAG_SHIFT_MOD
	};
	
protected:
	
	GrBezierValueCurveView *mValueCurveView;
	GrKnob *mKnobs[KNOB_COUNT];
	GrTextField *mTextFields[TEXTFIELD_COUNT];

	
public:
	GrSynthFFTFilterEditor() noexcept;
	virtual ~GrSynthFFTFilterEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthFFTFilterEditor_h__ */
