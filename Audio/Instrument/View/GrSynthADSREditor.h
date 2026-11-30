//
//  GrSynthADSREditor.h
//  GrLib
//
//  Created by Roald Christesen on 20.09.16.
//

#ifndef __GrSynthADSREditor_h__
#define __GrSynthADSREditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthADSREditor : public GrSynthEditor {
	
public:
	
	enum {
		TAG_DELAY_SWITCH = 1,
		TAG_DELAY,
		TAG_DELAY_SECONDS,
		TAG_ATTACK,
		TAG_ATTACK_SECONDS,
		TAG_HOLD_SWITCH,
		TAG_HOLD,
		TAG_HOLD_SECONDS,
		TAG_DECAY,
		TAG_DECAY_SECONDS,
		TAG_SUSTAIN_SWITCH,
		TAG_SUSTAIN_LEVEL,
		TAG_RELEASE_SWITCH,
		TAG_RELEASE,
		TAG_RELEASE_SECONDS,
		TAG_FADE_IN,
		TAG_FADE_OUT,
		TAG_ONE_SHOT,
		TAG_AUTO_LENGTH,
		TAG_ATTACK_EXPONENT,
		TAG_ATTACK_CONVEX
	};


protected:
	
public:
	GrSynthADSREditor() noexcept;
	virtual ~GrSynthADSREditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthADSREditor_h__ */
