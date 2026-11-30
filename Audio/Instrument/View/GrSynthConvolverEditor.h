//
//  GrSynthConvolverEditor.h
//  GrLib
//
//  Created by Roald Christesen on 16.04.17.
//

#ifndef __GrSynthConvolverEditor_h__
#define __GrSynthConvolverEditor_h__

#include "GrSynthEditor.h"
#include "GrSynthConvolver.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthConvolverEditor : public GrSynthEditor {
	
public:
	
	enum {
		TAG_LOAD_IR_FILE = 1,
		TAG_INFO_LABEL,
		TAG_CHANNEL_1,
		TAG_CHANNEL_2,
		TAG_CHANNEL_3,
		TAG_CHANNEL_4,
		TAG_MIX,
		TAG_LEVEL,
		TAG_WAVEBUFFER_VIEW
	};


protected:
	
	GrSignalView *mSignalView = nullptr;

	
public:
	GrSynthConvolverEditor() noexcept;
	virtual ~GrSynthConvolverEditor() noexcept;

	virtual void updateEditorView() noexcept override;
	virtual void emptyingEditor() noexcept override;

	
	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
	
	void loadImpulseResponse() noexcept;
};



#endif  /* __GrSynthConvolverEditor_h__ */
