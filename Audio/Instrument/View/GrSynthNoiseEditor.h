//
//  GrSynthNoiseEditor.h
//  GrLib
//
//  Created by Roald Christesen on 13.07.17.
//

#ifndef __GrSynthNoiseEditor_h__
#define __GrSynthNoiseEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthNoiseEditor : public GrSynthEditor {
	
public:
	
	enum {
		POPUP_MODE = 0,
		POPUP_COUNT,
		
		TEXTFIELD_1 = 0,
		TEXTFIELD_2,
		TEXTFIELD_3,
		TEXTFIELD_COUNT,

		TAG_MODE = 0,
		TAG_PARAM_1,
		TAG_PARAM_2,
		TAG_PARAM_3
	};


protected:
	
	GrTextField *mTextFields[TEXTFIELD_COUNT];
	GrPopUpButton *mPopUpButtons[POPUP_COUNT];


	
public:
	GrSynthNoiseEditor() noexcept;
	virtual ~GrSynthNoiseEditor() noexcept;

	virtual void updateEditorView() noexcept;
	void updateModePopUp() const noexcept;
	
	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthNoiseEditor_h__ */
