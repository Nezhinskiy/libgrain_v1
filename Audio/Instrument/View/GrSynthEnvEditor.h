//
//  GrSynthEnvEditor.h
//  GrLib
//
//  Created by Roald Christesen on 25.09.16.
//

#ifndef __GrSynthEnvEditor_h__
#define __GrSynthEnvEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthEnv;



class GrSynthEnvEditor : public GrSynthEditor {
	
public:
	enum {
		TAG_CURVE = 1,
		TAG_ATTACK,
		TAG_ATTACK_SECONDS,
		TAG_DECAY,
		TAG_DECAY_SECONDS,
		TAG_RELEASE_SWITCH,
		TAG_RELEASE,
		TAG_RELEASE_SECONDS,
		TAG_ONE_SHOT
	};


protected:
	GrBezierValueCurveView *mValueCurveView = nullptr;
	i64_t mCurveModificationCount = 0;


public:
	GrSynthEnvEditor() noexcept;
	virtual ~GrSynthEnvEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthEnvEditor_h__ */
