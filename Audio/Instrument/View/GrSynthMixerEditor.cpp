//
//  GrSynthMixerEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 23.09.16.
//

#include "GrSynthMixerEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrSlider.h"
#include "GrTextField.h"
#include "GrCheckBox.h"
#include "GrAudioLocationControl.h"

#include "GrSynthModule.h"
#include "GrSynthMixer.h"



GrSynthMixerEditor::GrSynthMixerEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, 44, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);

	addModuleTitle(posRect.spannedRect(1, 8), "Audio Mixer", true);
	posRect.downResetX();


	for (i32_t i = 0; i < GrSynthMixer::MAX_CHANNEL_COUNT; i++) {
		char text[10];
		sprintf(text, "%d", i + 1);
		GrLabel *label = GrLabel::addSmall(this, posRect, text, GrAlignment::Center);
		label->useAppSmallFont();
		mLabels[i] = label;
		posRect.right();
	}

	posRect.downResetX();
	posRect.setHeight(123);
	
	for (i32_t i = 0; i < GrSynthMixer::MAX_CHANNEL_COUNT; i++) {
		GrSlider *slider = mSliders[SLIDER_LEVEL1 + i] = GrSlider::add(this, posRect, TAG_LEVEL1 + i);
		slider->setUpReal(0, 100, 0, 0, 0.1, 1);
		slider->setAction(_action, this);
		slider->setFractionalDigits(1);
		posRect.right();
	}

	
	posRect.downResetX();
	posRect.setHeight(24);

	for (i32_t i = 0; i < GrSynthMixer::MAX_CHANNEL_COUNT; i++) {
		GrTextField *textField = mTextFields[TEXTFIELD_LEVEL1 + i] = GrTextField::add(this, posRect, nullptr, _action, TAG_LEVEL1 + i, this);
		mSliders[SLIDER_LEVEL1 + i]->setTextField(textField);
//		textField->setAction(_action, TAG_LEVEL1 + i, this);
		posRect.right();
	}
	
	posRect.downResetX();
	posRect.setHeight(24);

	for (i32_t i = 0; i < GrSynthMixer::MAX_CHANNEL_COUNT; i++) {
		GrRectd rect = posRect;
		rect.setSize(posRect.mWidth / 2 - 2, 16);
		GrButton *button = mButtons[BUTTON_MUTE1 + i] = GrButton::add(this, rect, "M", TAG_MUTE1 + i);
		button->useAppSmallFont();
		button->setToggleMode(true);
		button->setAction(_action, this);
		rect.mX += posRect.mWidth / 2 + 2;
//		button = GrButton::add(this, rect, "S");
//		button->useAppSmallFont();
//		button->setToggleMode(true);
		posRect.right();
	}

	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthMixerEditor::~GrSynthMixerEditor() noexcept {

}



void GrSynthMixerEditor::updateEditorView() noexcept {
	
	if (mModule) {
		
		GrSynthMixer *mixer = (GrSynthMixer *)mModule;

		for (i32_t channel = 0; channel < GrSynthMixer::MAX_CHANNEL_COUNT; channel++) {
			mSliders[SLIDER_LEVEL1 + channel]->setValue(mixer->getLevel(channel));
			mButtons[BUTTON_MUTE1 + channel]->setSelected(mixer->getMute(channel));
		}
		
		updateState();
	}
}



void GrSynthMixerEditor::updateState() noexcept {
	
	if (mModule) {
		
		for (i32_t channel = 0; channel < GrSynthMixer::MAX_CHANNEL_COUNT; channel++) {
			updateChannelState(channel);
		}
	}
}



void GrSynthMixerEditor::updateChannelState(i32_t channel) noexcept {

	if (mModule) {
		
		GrSynthMixer *mixer = (GrSynthMixer *)mModule;
		if (mixer->isChannel(channel)) {
			
			bool muted = mixer->getMute(channel);
			mSliders[SLIDER_LEVEL1 + channel]->setEnabled(!muted);
		}
	}
}



void GrSynthMixerEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthMixerEditor *editor = (GrSynthMixerEditor *)infoPtr;
		GrSynthMixer *mixer = (GrSynthMixer *)editor->getModule();
		
		if (tag >= TAG_LEVEL1 && tag <= TAG_LEVEL8) {
			mixer->setLevel(tag - TAG_LEVEL1, component->value());
		}

		if (tag >= TAG_MUTE1 && tag <= TAG_MUTE8) {
			i32_t channel = tag - TAG_MUTE1;
			mixer->setMute(channel, component->isSelected());
			editor->updateChannelState(channel);
		}
		
		editor->instrumentViewNeedsDisplay();
	}
}


