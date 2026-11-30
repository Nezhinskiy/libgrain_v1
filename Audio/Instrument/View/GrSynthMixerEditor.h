//
//  GrSynthMixerEditor.h
//  GrLib
//
//  Created by Roald Christesen on 23.09.16.
//

#ifndef __GrSynthMixerEditor_h__
#define __GrSynthMixerEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthMixer;



class GrSynthMixerEditor : public GrSynthEditor {
	
public:
	
	enum {
		LABEL_CH1 = 0,
		LABEL_CH8 = LABEL_CH1 + 7,
		LABEL_COUNT,

		SLIDER_LEVEL1 = 0,
		SLIDER_LEVEL8 = SLIDER_LEVEL1 + 7,
		SLIDER_COUNT,

		TEXTFIELD_LEVEL1 = 0,
		TEXTFIELD_LEVEL8 = TEXTFIELD_LEVEL1 + 7,
		TEXTFIELD_COUNT,

		BUTTON_MUTE1 = 0,
		BUTTON_MUTE8 = BUTTON_MUTE1 + 7,
		BUTTON_COUNT,

		TAG_LEVEL1 = 0,
		TAG_LEVEL8 = TAG_LEVEL1 + 7,
		TAG_MUTE1,
		TAG_MUTE8 = TAG_MUTE1 + 7
	};


protected:
	
	GrLabel *mLabels[LABEL_COUNT];
	GrSlider *mSliders[SLIDER_COUNT];
	GrTextField *mTextFields[TEXTFIELD_COUNT];
	GrButton *mButtons[BUTTON_COUNT];

	
public:
	GrSynthMixerEditor() noexcept;
	virtual ~GrSynthMixerEditor() noexcept;

	virtual void updateEditorView() noexcept;
	void updateState() noexcept;
	void updateChannelState(i32_t channel) noexcept;
	
	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthMixerEditor_h__ */
