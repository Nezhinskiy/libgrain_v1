//
//  GrSynthSamplerEditor.h
//  GrLib
//
//  Created by Roald Christesen on 01.03.18.
//

#ifndef __GrSynthSamplerEditor_h__
#define __GrSynthSamplerEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthADSR;
class GrAudioSampleMapEditorWindow;



class GrSynthSamplerEditor : public GrSynthEditor {
	
public:
	
	enum {
		TAG_LOAD_WAVEFORM = 1,
		TAG_TRANSPOSE_SWITCH,
		TAG_TRANSPOSE,
		TAG_TUNE_SWITCH,
		TAG_TUNE,
		TAG_RANDOM_SWITCH,
		TAG_RANDOM,
		TAG_PITCH_SCALE_SWITCH,
		TAG_PHASE_SWITCH,
		TAG_MOD1_SWITCH,
		TAG_MOD1_AMOUNT,
		TAG_MOD2_SWITCH,
		TAG_MOD2_AMOUNT,
		TAG_PIVOT,
		TAG_SCALE,
		TAG_INVERT_POLARITY,
		TAG_TUNE_BEAT_MODE,
		TAG_DRIVE_MODE,
		TAG_DRIVE,
		TAG_BIT_DEPTH_SWITCH,
		TAG_BIT_DEPTH,
		TAG_EDIT_MAP
	};


protected:
	
	static GrAudioSampleMapEditorWindow *gSampleMapEditor;

	
public:
	GrSynthSamplerEditor() noexcept;
	virtual ~GrSynthSamplerEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthSamplerEditor_h__ */
