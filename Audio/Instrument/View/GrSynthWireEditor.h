//
//  GrSynthWireEditor.h
//  GrLib
//
//  Created by Roald Christesen on 07.05.17.
//

#ifndef __GrSynthWireEditor_h__
#define __GrSynthWireEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthWireEditor : public GrSynthEditor {
	
public:
	
	enum {
		KNOB_SCALE = 0,
		KNOB_COUNT,

		TAG_SCALE = 0,
	};


protected:
	
	GrKnob *mKnobs[KNOB_COUNT];

	
public:
	GrSynthWireEditor() noexcept;
	virtual ~GrSynthWireEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthWireEditor_h__ */
