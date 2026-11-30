//
//  GrSynthAmpEditor.h
//  GrLib
//
//  Created by Roald Christesen on 25.09.16.
//

#ifndef __GrSynthAmpEditor_h__
#define __GrSynthAmpEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthAmpEditor : public GrSynthEditor {
	
public:
	
	enum {
		TAG_AMOUNT = 1,
		TAG_VELOCITY_LABEL,
		TAG_VELOCITY,
		TAG_VELOCITY_INVERT,
		TAG_DRIVE_MODE,
		TAG_DRIVE,
		TAG_MOD1_SWITCH,
		TAG_MOD2_SWITCH,
	};


protected:
	
public:
	GrSynthAmpEditor() noexcept;
	virtual ~GrSynthAmpEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthAmpEditor_h__ */
