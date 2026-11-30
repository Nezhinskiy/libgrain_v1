//
//  GrSynthRandomEditor.h
//  GrLib
//
//  Created by Roald Christesen on 11.04.17.
//

#ifndef __GrSynthRandomEditor_h__
#define __GrSynthRandomEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthRandomEditor : public GrSynthEditor {
	
public:
	
	enum {
		TAG_MIN = 1,
		TAG_MAX,
		TAG_STEPS,
	};


public:
	GrSynthRandomEditor() noexcept;
	virtual ~GrSynthRandomEditor() noexcept;

	virtual void updateEditorView() noexcept;
	
	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthRandomEditor_h__ */
