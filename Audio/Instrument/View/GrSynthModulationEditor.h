//
//  GrSynthModulationEditor.h
//  GrLib
//
//  Created by Roald Christesen on 15.10.16.
//

#ifndef __GrSynthModulationEditor_h__
#define __GrSynthModulationEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthModulationEditor : public GrSynthEditor {
	
public:
	
	enum {
		TAG_CENTER = 1,
		TAG_RANGE,
		TAG_RATE,
		TAG_MIX
	};

	
public:
	GrSynthModulationEditor() noexcept;
	virtual ~GrSynthModulationEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthModulationEditor_h__ */
