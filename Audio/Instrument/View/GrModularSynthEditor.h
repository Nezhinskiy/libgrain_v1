//
//  GrModularSynthEditor.h
//  GrLib
//
//  Created by Roald Christesen on 25.08.17.
//

#ifndef __GrModularSynthEditor_h__
#define __GrModularSynthEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrModularSynthEditor : public GrSynthEditor {
	
public:
	
	enum {
		TEXTFIELD_NAME = 0,
		TEXTFIELD_COUNT,
		
		POPUP_POLY_MODE = 0,
		POPUP_COUNT,

		TAG_NAME = 0,
		TAG_POLY_MODE
	};


protected:
	
	GrTextField *mTextFields[TEXTFIELD_COUNT];
	GrPopUpButton *mPopUpButtons[POPUP_COUNT];


	
public:
	GrModularSynthEditor() noexcept;
	virtual ~GrModularSynthEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrModularSynthEditor_h__ */
