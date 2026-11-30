//
//  GrSynthMainMixerEditor.h

//
//  Created by Roald Christesen on 01.08.17.
//

#ifndef __GrSynthMainMixerEditor_h__
#define __GrSynthMainMixerEditor_h__

#include "GrSynthEditor.h"



class GrSynthModule;
class GrSynthMainMixer;



class GrSynthMainMixerEditor : public GrSynthEditor {
	
public:
	
	enum {
		SLIDER_LEVEL1 = 0,
		SLIDER_LEVEL8 = SLIDER_LEVEL1 + 7,
		SLIDER_COUNT,

		TEXTFIELD_LEVEL1 = 0,
        TEXTFIELD_PAN1 = 8,
		TEXTFIELD_COUNT = 18,

		KNOB_PAN1 = 0,
		KNOB_PAN8 = KNOB_PAN1 + 7,
		KNOB_SPATIAL_SPEED1,
		KNOB_SPATIAL_SPEED2,
		KNOB_SPATIAL_AMOUNT1,
		KNOB_SPATIAL_AMOUNT2,
		KNOB_SPATIAL_RANDOM1,
		KNOB_SPATIAL_RANDOM2,
		KNOB_COUNT,
        
        SPATSYS_DISTANCE_1 = 0,
        SPATSYS_ELEVATION_1 = 8,
        SPATSYS_COUNT = 16,

		CHECKBOX_SPATIAL_INDEX = 0,
		CHECKBOX_COUNT = 8 * 2,

		BUTTON_MUTE1 = 0,
		BUTTON_MUTE8 = BUTTON_MUTE1 + 7,
        BUTTON_SOLO1,
        BUTTON_SOLO8 = BUTTON_SOLO1 + 7,
		BUTTON_SPATIAL_RESTART1,
		BUTTON_SPATIAL_RESTART2,
		BUTTON_COUNT,
		
		POPUP_SPATIAL_MODE1 = 0,
		POPUP_SPATIAL_MODE2,
		POPUP_COUNT,

		TAG_LEVEL1 = 0,
		TAG_LEVEL8 = TAG_LEVEL1 + 7,
		TAG_PAN1,
		TAG_PAN8 = TAG_PAN1 + 7,
        TAG_SPATSYS_DISTANCE1,
        TAG_SPATSYS_DISTANCE8 = TAG_SPATSYS_DISTANCE1 + 7,
        TAG_SPATSYS_ELEVATION1,
        TAG_SPATSYS_ELEVATION8 = TAG_SPATSYS_ELEVATION1 + 7,
		TAG_MUTE1,
		TAG_MUTE8 = TAG_MUTE1 + 7,
        TAG_SOLO1,
        TAG_SOLO8 = TAG_SOLO1 + 7,
		TAG_SPATIAL_INDEX,
		TAG_SPATIAL_INDEX_LAST = TAG_SPATIAL_INDEX + 8 * 2 - 1,
		TAG_SPATIAL_MODE1,
		TAG_SPATIAL_MODE2,
		TAG_SPATIAL_SPEED1,
		TAG_SPATIAL_SPEED2,
		TAG_SPATIAL_AMOUNT1,
		TAG_SPATIAL_AMOUNT2,
		TAG_SPATIAL_RANDOM1,
		TAG_SPATIAL_RANDOM2,
		TAG_SPATIAL_RESTART1,
		TAG_SPATIAL_RESTART2
	};


protected:
	
	GrSlider *mSliders[SLIDER_COUNT];
	GrKnob *mKnobs[KNOB_COUNT];
    GrSpatSysControl *mSpatSysControls[SPATSYS_COUNT];
	GrTextField *mTextFields[TEXTFIELD_COUNT];
	GrButton *mButtons[BUTTON_COUNT];
	GrCheckBox *mCheckBoxes[CHECKBOX_COUNT];
	GrPopUpButton *mPopUpButtons[POPUP_COUNT];


	
public:
	GrSynthMainMixerEditor() noexcept;
	virtual ~GrSynthMainMixerEditor() noexcept;

	virtual void updateEditorView() noexcept;
	void updateState() noexcept;
	void updateChannelState(i32_t channel) noexcept;
	
	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthMainMixerEditor_h__ */
