//
//  GrSynthTextEditor.h
//  GrLib
//
//  Created by Roald Christesen on 04.01.2023
//

#ifndef __GrSynthTextEditor_h__
#define __GrSynthTextEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthTextEditor : public GrSynthEditor {
	
public:
	
	enum {
		TAG_MIN = 1,
		TAG_MAX,
		TAG_STEPS,
	};


public:
    GrSynthTextEditor() noexcept;
	virtual ~GrSynthTextEditor() noexcept;

	virtual void updateEditorView() noexcept;
	
	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthTextEditor_h__ */
