//
//  GrSynthMainMixerEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 01.08.17.
//

#include "GrSynthMainMixerEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrSlider.h"
#include "GrTextField.h"
#include "GrCheckBox.h"
#include "GrAudioLocationControl.h"

#include "GrSynthModule.h"
#include "GrSynthMainMixer.h"




GrSynthMainMixerEditor::GrSynthMainMixerEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, 44, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);

	addModuleTitle(posRect.spannedRect(1, 8), "Main Mixer", true);
	posRect.downResetX();

	
	posRect.setStart();

	for (i32_t i = 0; i < GrSynthMainMixer::MAX_CHANNEL_COUNT; i++) {

		if (i > 0)
			posRect.rightResetY();

		
		char text[10];

		// Label

		posRect.setHeight(UI_ROW_HEIGHT);
		snprintf(text, 10, "%d", i + 1);
		GrLabel::addSmall(this, posRect, text, GrAlignment::Center);
		posRect.down();

		
		// Level slider + text field

		posRect.setHeight(123);
		GrSlider *slider = mSliders[SLIDER_LEVEL1 + i] = GrSlider::add(this, posRect, GrSynthMainMixer::paramSetupDataById(GrSynthMainMixer::PARAM_LEVEL1 + i), TAG_LEVEL1 + i, _action, this);
        slider->setHandleType(GrSlider::HandleType::Fader);
        slider->setMaxDimension(20);
        slider->setRadius(5);
		posRect.down();

        posRect.setHeight(UI_ROW_HEIGHT);
		GrTextField *textField = mTextFields[TEXTFIELD_LEVEL1 + i] = GrTextField::add(this, posRect);
        slider->setTextField(textField);
		posRect.down();


        // Mute Button

        posRect.setHeight(16);
        GrButton *button = mButtons[BUTTON_MUTE1 + i] = GrButton::add(this, posRect, "M", TAG_MUTE1 + i);
        button->setUiSelectedBGColor(GrRGB(1.0f, 0.2f, 0.2f));
        button->useAppSmallFont();
        button->setRadius(0);
        button->setToggleMode(true);
        button->setAction(_action, this);
        posRect.down();

        // Solo Button

        button = mButtons[BUTTON_SOLO1 + i] = GrButton::add(this, posRect, "S", TAG_SOLO1 + i);
        button->setUiSelectedBGColor(GrRGB(0.2f, 1.0f, 0.2f));
        button->setUiSelectedFGColor(GrRGB(0.0f));
        button->useAppSmallFont();
        button->setRadius(0);
        button->setToggleMode(true);
        button->setAction(_action, this);
        posRect.down();

        
		// Pan knob and text field
		
		posRect.setHeight(posRect.width());
		GrKnob *knob = mKnobs[i + KNOB_PAN1] = GrKnob::add(this, posRect, GrSynthMainMixer::paramSetupDataById(GrSynthMainMixer::PARAM_PAN1 + i), TAG_PAN1 + i, _action, this);
//		knob->useAppSmallFont();
		knob->setDisplayPrecision(0);
		knob->setTrackSize(2);
		knob->setTrackAngleOffset(15);
		posRect.down();

        posRect.setHeight(UI_ROW_HEIGHT);
        textField = mTextFields[TEXTFIELD_PAN1 + i] = GrTextField::add(this, posRect);
        knob->setTextField(textField);
        posRect.down();
        
        
        // Distance

        posRect.setHeight(posRect.width());
        auto ssc = mSpatSysControls[i + SPATSYS_DISTANCE_1] = GrSpatSysControl::add(this, posRect, GrSynthMainMixer::paramSetupDataById(GrSynthMainMixer::PARAM_SPAT_DISTANCE1 + i), TAG_SPATSYS_DISTANCE1 + i, _action, this);
        posRect.down();


        // Elevation

        posRect.setHeight(posRect.width());
        ssc = mSpatSysControls[i + SPATSYS_ELEVATION_1] = GrSpatSysControl::add(this, posRect, GrSynthMainMixer::paramSetupDataById(GrSynthMainMixer::PARAM_SPAT_ELEVATION1 + i), TAG_SPATSYS_ELEVATION1 + i, _action, this);
        ssc->setMode(GrSpatSysControl::Mode::Elevation);
        ssc->setHandleSize(3);
        posRect.down();


		// Spatial index
		
		posRect.setHeight(16);
		
		for (i32_t j = 0; j < 2; j++) {
		
			const char *text[2] = { "1", "2" };
			i32_t index = i * 2 + j;

			auto rect = posRect.cellRect(2, 1, 1, 1, j, 1, 1, 1, true);
			GrCheckBox *checkbox = mCheckBoxes[CHECKBOX_SPATIAL_INDEX + index] = GrCheckBox::add(this, rect, text[j], TAG_SPATIAL_INDEX + index);
			checkbox->useAppSmallFont();
			checkbox->setAction(_action, this);
			checkbox->setDrawAsButton(true);
		}
		
		posRect.down();
    }


	posRect.downResetX();
	posRect.setStart();
	
	
	for (i32_t i = 0; i < 2; i++) {
	
		posRect.setHeight(UI_ROW_HEIGHT);
		GrLabel::addSmall(this, posRect.columnSpannedRect(2), "Spatial Modulation", GrAlignment::Center);
		posRect.downResetX();

		GrPopUpButton *popUpButton = mPopUpButtons[POPUP_SPATIAL_MODE1 + i] = GrPopUpButton::add(this, posRect.columnSpannedRect(2), TAG_SPATIAL_MODE1 + i);
		popUpButton->addItem("OFF", GrSynthMainMixer::SPATIAL_MODE_OFF);
		popUpButton->addItem("Rotate", GrSynthMainMixer::SPATIAL_MODE_ROTATE);
		popUpButton->addItem("Pan", GrSynthMainMixer::SPATIAL_MODE_PAN);
		popUpButton->addItem("Front/Back", GrSynthMainMixer::SPATIAL_MODE_MOVE_FRONT_BACK);
		popUpButton->addItem("Left/Right", GrSynthMainMixer::SPATIAL_MODE_MOVE_LEFT_RIGHT);
		popUpButton->addItem("Diagonal", GrSynthMainMixer::SPATIAL_MODE_MOVE_DIAGONAL);
		popUpButton->setAction(_action, this);
		
		posRect.downResetX();

		GrLabel *label = GrLabel::addSmall(this, posRect, "Speed", GrAlignment::Center);
		posRect.right();

		label = GrLabel::addSmall(this, posRect, "Amount", GrAlignment::Center);
		posRect.right();

		posRect.downResetX();
		posRect.setHeight(40);

		GrKnob *knob = mKnobs[KNOB_SPATIAL_SPEED1 + i] = GrKnob::add(this, posRect, 0, 10, 0, 0, 1, 10, 1, _action, TAG_SPATIAL_SPEED1 + i, this);
//		knob->useAppSmallFont();
//		knob->setDisplayPrecision(0);
		knob->setTrackSize(2);
		posRect.right();
	
		knob = mKnobs[KNOB_SPATIAL_AMOUNT1 + i] = GrKnob::add(this, posRect, 0, 100, 0, 0, 1, 10, 0, _action, TAG_SPATIAL_AMOUNT1 + i, this);
//		knob->useAppSmallFont();
		knob->setDisplayPrecision(0);
		knob->setTrackSize(2);

		posRect.downResetX();

		posRect.setHeight(UI_ROW_HEIGHT);
		label = GrLabel::addSmall(this, posRect, "Random", GrAlignment::Center);
		posRect.down();

		posRect.setHeight(40);
		knob = mKnobs[KNOB_SPATIAL_RANDOM1 + i] = GrKnob::add(this, posRect, 0, 100, 0, 0, 1, 10, 0, _action, TAG_SPATIAL_RANDOM1 + i, this);
//		knob->useAppSmallFont();
//		knob->setDisplayPrecision(0);
		knob->setTrackSize(2);
		
		posRect.right();
		GrButton *button = mButtons[BUTTON_SPATIAL_RESTART1 + i] = GrButton::add(this, posRect, "Restart", TAG_SPATIAL_RESTART1 + i);
		button->useAppSmallFont();
		button->setToggleMode(true);
		button->setAction(_action, this);
		
		posRect.reset();
		posRect.right(2);
		posRect.setStart();
	}

	
	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthMainMixerEditor::~GrSynthMainMixerEditor() noexcept {

}



void GrSynthMainMixerEditor::updateEditorView() noexcept {
	
	if (mModule) {
		
		GrSynthMainMixer *module = (GrSynthMainMixer *)mModule;

		for (i32_t channel = 0; channel < GrSynthMainMixer::MAX_CHANNEL_COUNT; channel++) {
            
			mSliders[SLIDER_LEVEL1 + channel]->setValue(module->level(channel));
			mKnobs[KNOB_PAN1 + channel]->setValue(module->pan(channel));
			mButtons[BUTTON_MUTE1 + channel]->setSelected(module->mute(channel));
            mButtons[BUTTON_SOLO1 + channel]->setSelected(module->solo(channel));
            
			i32_t spatialIndex = module->getSpatialIndex(channel);
			mCheckBoxes[CHECKBOX_SPATIAL_INDEX + channel * 2]->setSelected(spatialIndex == 0);
			mCheckBoxes[CHECKBOX_SPATIAL_INDEX + channel * 2 + 1]->setSelected(spatialIndex == 1);
		}

		updateState();

		for (i32_t spatialIndex = 0; spatialIndex < 2; spatialIndex++) {
			mPopUpButtons[POPUP_SPATIAL_MODE1 + spatialIndex]->setValueInt(module->getSpatialMode(spatialIndex));
			mKnobs[KNOB_SPATIAL_SPEED1 + spatialIndex]->setValue(module->getSpatialSpeed(spatialIndex));
			mKnobs[KNOB_SPATIAL_AMOUNT1 + spatialIndex]->setValue(module->getSpatialAmount(spatialIndex));
			mKnobs[KNOB_SPATIAL_RANDOM1 + spatialIndex]->setValue(module->getSpatialRandom(spatialIndex));
			mButtons[BUTTON_SPATIAL_RESTART1 + spatialIndex]->setSelected(module->getSpatialRestart(spatialIndex));
/*
			u32_t enableFlags[GrSynthMainMixer::SPATIAL_MODE_COUNT] = {	// speed, amount, random, restart
				0b0000,	// SPATIAL_MODE_OFF
				0b1011,	// SPATIAL_MODE_ROTATE
				0b1111,	// SPATIAL_MODE_PAN
				0b1011,	// SPATIAL_MODE_MOVE_FRONT_BACK
				0b1011,	// SPATIAL_MODE_MOVE_LEFT_RIGHT
				0b1011,	// SPATIAL_MODE_MOVE_DIAGONAL
			};
			u32_t flags = enableFlags[module->getSpatialMode(spatialIndex)];
			mKnobs[KNOB_SPATIAL_SPEED1 + spatialIndex]->setEnabled(flags & 0b1000);
			mKnobs[KNOB_SPATIAL_AMOUNT1 + spatialIndex]->setEnabled(flags & 0b100);
			mKnobs[KNOB_SPATIAL_RANDOM1 + spatialIndex]->setEnabled(flags & 0b10);
			mButtons[BUTTON_SPATIAL_RESTART1 + spatialIndex]->setEnabled(flags & 0b1);
 */
		}
	}
}



void GrSynthMainMixerEditor::updateState() noexcept {
	
	if (mModule) {

        for (i32_t channel = 0; channel < GrSynthMainMixer::MAX_CHANNEL_COUNT; channel++) {
			updateChannelState(channel);
		}
	}
}



void GrSynthMainMixerEditor::updateChannelState(i32_t channel) noexcept {

	if (mModule) {
		
		GrSynthMainMixer *module = (GrSynthMainMixer *)mModule;
		if (module->isChannel(channel)) {
			
            bool soloState = module->isInSoloState();
            bool channelMute = module->mute(channel);
            bool channelSolo = module->solo(channel);
            bool enabled = soloState ? channelSolo : !channelMute;
			
            mButtons[BUTTON_MUTE1 + channel]->setEnabled(!soloState);
            mSliders[SLIDER_LEVEL1 + channel]->setEnabled(enabled);
			mKnobs[KNOB_PAN1 + channel]->setEnabled(enabled);
            mSpatSysControls[SPATSYS_DISTANCE_1 + channel]->setEnabled(enabled);
            mSpatSysControls[SPATSYS_ELEVATION_1 + channel]->setEnabled(enabled);

			for (i32_t i = 0; i < 2; i++) {
                mCheckBoxes[CHECKBOX_SPATIAL_INDEX + channel * 2 + i]->setEnabled(enabled);
				mCheckBoxes[CHECKBOX_SPATIAL_INDEX + channel * 2 + i]->setSelected(module->getSpatialIndex(channel) == i + 1);
			}
        }
	}
}



void GrSynthMainMixerEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthMainMixerEditor *editor = (GrSynthMainMixerEditor *)infoPtr;
		GrSynthMainMixer *module = (GrSynthMainMixer *)editor->getModule();

		GrFix value = component->value();
		
		if (tag >= TAG_LEVEL1 && tag <= TAG_LEVEL8) {
			
			i32_t channel = tag - TAG_LEVEL1;
			module->setLevel(channel, value);
		}
        else if (tag >= TAG_PAN1 && tag <= TAG_PAN8) {
            
            i32_t channel = tag - TAG_PAN1;
            module->setPan(channel, component->value());
        }
        else if (tag >= TAG_SPATSYS_DISTANCE1 && tag <= TAG_SPATSYS_DISTANCE8) {
            
            i32_t channel = tag - TAG_SPATSYS_DISTANCE1;
            module->setCenter(channel, component->value());
        }
		else if (tag >= TAG_MUTE1 && tag <= TAG_MUTE8) {

			i32_t channel = tag - TAG_MUTE1;
			module->setMute(channel, component->isSelected());
			editor->updateChannelState(channel);
		}
        else if (tag >= TAG_SOLO1 && tag <= TAG_SOLO8) {

            i32_t channel = tag - TAG_SOLO1;
            module->setSolo(channel, component->isSelected());
            editor->updateState();
        }
		else if (tag >= TAG_SPATIAL_INDEX && tag <= TAG_SPATIAL_INDEX_LAST) {
			
			i32_t channel = (tag - TAG_SPATIAL_INDEX) / 2;
			i32_t spatialIndex = (tag - TAG_SPATIAL_INDEX) - (channel * 2) + 1;
			module->setSpatialIndex(channel, component->isSelected() ? spatialIndex : 0);
			editor->updateEditorView();
		}
		else {
			switch (tag) {
				case TAG_SPATIAL_MODE1:
					module->setSpatialMode(1, component->valueAsInt32());
					editor->updateEditorView();
					break;
					
				case TAG_SPATIAL_MODE2:
					module->setSpatialMode(2, component->valueAsInt32());
					editor->updateEditorView();
					break;

				case TAG_SPATIAL_SPEED1: module->setSpatialSpeed(0, component->value()); break;
				case TAG_SPATIAL_SPEED2: module->setSpatialSpeed(1, component->value()); break;
				case TAG_SPATIAL_AMOUNT1: module->setSpatialAmount(0, component->value()); break;
				case TAG_SPATIAL_AMOUNT2: module->setSpatialAmount(1, component->value()); break;
				case TAG_SPATIAL_RANDOM1: module->setSpatialRandom(0, component->value()); break;
				case TAG_SPATIAL_RANDOM2: module->setSpatialRandom(1, component->value()); break;
				case TAG_SPATIAL_RESTART1: module->setSpatialRestart(0, component->isSelected()); break;
				case TAG_SPATIAL_RESTART2: module->setSpatialRestart(1, component->isSelected()); break;
			}
		}

		editor->instrumentViewNeedsDisplay();
	}
}


