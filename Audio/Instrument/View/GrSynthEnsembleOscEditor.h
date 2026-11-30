//
//  GrSynthEnsembleOscEditor.h
//  GrLib
//
//  Created by Roald Christesen on 01.01.19.
//

#ifndef __GrSynthEnsembleOscEditor_h__
#define __GrSynthEnsembleOscEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthEnsembleOscEditor : public GrSynthEditor {
	
public:
	
	enum {
		KNOB_COUNT = 1,
		TEXTFIELD_COUNT = 1,
	};


protected:
	
	GrKnob *mKnobs[KNOB_COUNT];
	GrTextField *mTextFields[TEXTFIELD_COUNT];

	
public:
	GrSynthEnsembleOscEditor() noexcept;
	virtual ~GrSynthEnsembleOscEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthEnsembleOscEditor_h__ */
