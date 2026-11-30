//
//  GrSynthCombineEditor.h
//  GrLib
//
//  Created by Roald Christesen on 14.12.16.
//

#ifndef __GrSynthCombineEditor_h__
#define __GrSynthCombineEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthCombineEditor : public GrSynthEditor {
	
public:
	
	enum {
		TAG_OPERATION = 1,
		TAG_LEVEL_1,
		TAG_LEVEL_2,
		TAG_SCALE,
		TAG_OFFSET
	};

	
public:
	GrSynthCombineEditor() noexcept;
	virtual ~GrSynthCombineEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthCombineEditor_h__ */
