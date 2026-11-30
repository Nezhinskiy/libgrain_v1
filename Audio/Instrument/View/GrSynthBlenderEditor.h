//
//  GrSynthBlenderEditor.h
//  GrLib
//
//  Created by Roald Christesen on 12.04.17.
//

#ifndef __GrSynthBlenderEditor_h__
#define __GrSynthBlenderEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthBlenderEditor : public GrSynthEditor {
	
public:
	
	enum {
		TAG_LEVEL_1 = 1,
		TAG_LEVEL_2,
		TAG_LEVEL_3,
		TAG_LEVEL_4
	};


public:
	GrSynthBlenderEditor() noexcept;
	virtual ~GrSynthBlenderEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthBlenderEditor_h__ */
