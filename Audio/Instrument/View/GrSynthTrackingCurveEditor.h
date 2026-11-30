//
//  GrSynthTrackingCurveEditor.h
//  GrLib
//
//  Created by Roald Christesen on 30.10.16.
//

#ifndef __GrSynthTrackingCurveEditor_h__
#define __GrSynthTrackingCurveEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthTrackingCurveEditor : public GrSynthEditor {
	
public:
	
	enum {
		TAG_CURVE = 1
	};
	
protected:
	
	GrBezierValueCurveView *mValueCurveView = nullptr;

	
public:
	GrSynthTrackingCurveEditor() noexcept;
	virtual ~GrSynthTrackingCurveEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthTrackingCurveEditor_h__ */
