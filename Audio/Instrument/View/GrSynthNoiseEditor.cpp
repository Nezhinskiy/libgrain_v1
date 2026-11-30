//
//  GrSynthNoiseEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 13.07.17.
//

#include "GrSynthNoiseEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"

#include "GrSynthModule.h"
#include "GrSynthNoise.h"



GrSynthNoiseEditor::GrSynthNoiseEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	
	addModuleTitle(posRect.spannedRect(1, 6), "Noise", true);

	posRect.downResetX();
	posRect.setStart();

	
	
	GrLabel::addSmall(this, posRect.spannedRect(1, 2), "Mode", GrAlignment::Center);
	posRect.down();
	
	GrPopUpButton *popUpButton = mPopUpButtons[POPUP_MODE] = GrPopUpButton::add(this, posRect.spannedRect(1, 2), TAG_MODE);
	
	popUpButton->addItem("White", GrSynthNoise::MODE_WHITE);
	popUpButton->addItem("Perlin", GrSynthNoise::MODE_PERLIN);
	popUpButton->addItem("Clicks", GrSynthNoise::MODE_CLICKS);
	
	popUpButton->setAction(_action, this);
		
	posRect.rightResetY(2);
	
	
	GrLabel::addSmall(this, posRect, "Min", GrAlignment::Center);
	posRect.down();
	mTextFields[TEXTFIELD_1] = GrTextField::add(this, posRect, nullptr, _action, TAG_PARAM_1, this);
	mTextFields[TEXTFIELD_1]->setTextAlignment(GrAlignment::Right);
	mTextFields[TEXTFIELD_1]->setValueRangeReal64(0.01, 1000);
	mTextFields[TEXTFIELD_1]->setFractionalDigits(2);
	
	posRect.rightResetY();
	
	
	GrLabel::addSmall(this, posRect, "Max", GrAlignment::Center);
	posRect.down();
	mTextFields[TEXTFIELD_2] = GrTextField::add(this, posRect, nullptr, _action, TAG_PARAM_2, this);
	mTextFields[TEXTFIELD_2]->setTextAlignment(GrAlignment::Right);
	mTextFields[TEXTFIELD_2]->setValueRangeReal64(0.01, 1000);
	mTextFields[TEXTFIELD_2]->setFractionalDigits(2);

	posRect.rightResetY();

	
	GrLabel::addSmall(this, posRect, "Release", GrAlignment::Center);
	posRect.down();
	mTextFields[TEXTFIELD_3] = GrTextField::add(this, posRect, nullptr, _action, TAG_PARAM_3, this);
	mTextFields[TEXTFIELD_3]->setTextAlignment(GrAlignment::Right);
	mTextFields[TEXTFIELD_3]->setValueRangeReal64(0.01, 1000);
	mTextFields[TEXTFIELD_3]->setFractionalDigits(2);


	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthNoiseEditor::~GrSynthNoiseEditor() noexcept {

}



void GrSynthNoiseEditor::updateEditorView() noexcept {
	
	if (mModule) {

		GrSynthNoise *module = (GrSynthNoise *)mModule;
		
		bool visibility[TEXTFIELD_COUNT];
		Gr::setBool(visibility, TEXTFIELD_COUNT, 1, false);

		if (module->getMode() == GrSynthNoise::MODE_CLICKS) {
			mTextFields[TEXTFIELD_1]->setValue(module->getMinDistance());
			mTextFields[TEXTFIELD_2]->setValue(module->getMaxDistance());
			mTextFields[TEXTFIELD_3]->setValue(module->getReleaseTime());
			Gr::setBool(visibility, TEXTFIELD_COUNT, 1, true);
		}
		else if (module->getMode() == GrSynthNoise::MODE_PERLIN) {
			mTextFields[TEXTFIELD_1]->setValue(module->getSpeed());
			visibility[0] = true;
		}

		for (i32_t i = 0; i < TEXTFIELD_COUNT; i++) {
			mTextFields[TEXTFIELD_1 + i]->setVisibility(visibility[i]);
		}

		
		updateModePopUp();
	}
}



void GrSynthNoiseEditor::updateModePopUp() const noexcept {
	
	if (mModule) {
		
		GrSynthNoise *module = (GrSynthNoise *)mModule;
		mPopUpButtons[POPUP_MODE]->setValueInt(module->getMode());
	}
}



void GrSynthNoiseEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthNoiseEditor *editor = (GrSynthNoiseEditor *)infoPtr;
		GrSynthNoise *module = (GrSynthNoise *)editor->getModule();
		
		GrFix value = component->value();
		
		bool mustUpdateEditor = false;
		
		switch (tag) {

			case TAG_MODE:
				module->setMode(component->valueAsInt32());
				mustUpdateEditor = true;
				break;
		}
		

		if (module->getMode() == GrSynthNoise::MODE_CLICKS) {
				
			switch (tag) {
				case TAG_PARAM_1: module->setMinDistance(value); break;
				case TAG_PARAM_2: module->setMaxDistance(value); break;
				case TAG_PARAM_3: module->setReleaseTime(value); break;
			}
		}
		else if (module->getMode() == GrSynthNoise::MODE_PERLIN) {

			switch (tag) {
				case TAG_PARAM_1: module->setSpeed(value); break;
			}
		}

		if (mustUpdateEditor) {
			editor->updateEditorView();
		}
	}
}


