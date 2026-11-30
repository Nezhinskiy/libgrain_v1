//
//  GrSynthAmpEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.09.16.
//

#include "GrSynthAmpEditor.h"

#include "Gr.h"
#include "GrPosRect.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrSeparator.h"
#include "GrTextField.h"
#include "GrCheckBox.h"

#include "GrSynthModule.h"
#include "GrSynthAmp.h"



GrSynthAmpEditor::GrSynthAmpEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	

	addModuleTitle(posRect.spannedRect(1, 6), "Amplifier", true);
	posRect.downResetX();

	
	posRect.setStart();
	
	
	// Amount

	GrSynthEditor::uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_AMOUNT, "Amount",  GrSynthAmp::getParamSetupData(GrSynthAmp::PARAM_AMOUNT), 0, _action);
	
	
	// Velocity

	GrSynthEditor::uiAddKnob5(posRect, GrPosRect::MoveMode::Right, TAG_VELOCITY_LABEL, TAG_VELOCITY_INVERT, TAG_VELOCITY, "Velocity", "Invert", GrSynthAmp::getParamSetupData(GrSynthAmp::PARAM_VELOCITY), 0, _action);
	
	addVerticalSeparator(posRect, 4);


	// Mod1

	GrSynthEditor::uiAddSwitch(posRect, GrPosRect::MoveMode::Right, -1, TAG_MOD1_SWITCH, "Mod 1", GrSynthAmp::getParamSetupData(GrSynthAmp::PARAM_MOD1_SWITCH), _action);

	
	// Mod2
	
	GrSynthEditor::uiAddSwitch(posRect, GrPosRect::MoveMode::Right, -1, TAG_MOD2_SWITCH, "Mod 2", GrSynthAmp::getParamSetupData(GrSynthAmp::PARAM_MOD2_SWITCH), _action);

	GrSeparator::add(this, GrRectd(posRect.mX - 3, posRect.mY, 2, 108));

	
	// Drive

	uiAddKnob3(posRect, GrPosRect::MoveMode::Right, "Drive", TAG_DRIVE_MODE, TAG_DRIVE, 0,
			  GrSynthAmp::getParamSetupData(GrSynthAmp::PARAM_DRIVE_AMOUNT), _action);
	GrPopUpButton *popUpButton;
	if ((popUpButton = (GrPopUpButton *)getComponentByTag(TAG_DRIVE_MODE))) {
		popUpButton->addItem("OFF", GrSynthAmp::DRIVE_OFF);
		popUpButton->addItem("T1", GrSynthAmp::DRIVE_1);
		popUpButton->addItem("T2", GrSynthAmp::DRIVE_2);
	}
	
	posRect.rightResetY();


	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthAmpEditor::~GrSynthAmpEditor() noexcept {

}



void GrSynthAmpEditor::updateEditorView() noexcept {
	
	if (mModule) {

		GrSynthAmp *module = (GrSynthAmp *)mModule;

		setComponentValue(TAG_AMOUNT, module->getAmount());
		setComponentValue(TAG_VELOCITY, module->getVelocity());
		setComponentSelected(TAG_VELOCITY_INVERT, module->getVelocityInvert());

		setComponentSelected(TAG_MOD1_SWITCH, module->getMod1Switch());
		setComponentSelected(TAG_MOD2_SWITCH, module->getMod2Switch());

		setComponentValue(TAG_DRIVE_MODE, module->getDriveMode());
		setComponentEnabled(TAG_DRIVE, module->getDriveMode() != 0);
		setComponentValue(TAG_DRIVE, module->getDriveAmount());
	}
}



void GrSynthAmpEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthAmpEditor *editor = (GrSynthAmpEditor *)infoPtr;
		GrSynthAmp *module = (GrSynthAmp *)editor->getModule();
		
		GrFix value = component->value();
		
		switch (tag) {

			case TAG_AMOUNT:
				module->setAmount(value);
				break;

			case TAG_VELOCITY:
				module->setVelocity(value);
				break;
				
			case TAG_VELOCITY_INVERT:
				module->setVelocityInvert(component->isSelected());
				break;
				
			case TAG_DRIVE_MODE:
				module->setDriveMode(component->valueAsInt32());
				editor->updateEditorView();
				break;

			case TAG_DRIVE:
				module->setDriveAmount(value);
				break;
			
			case TAG_MOD1_SWITCH:
				module->setMod1Switch(component->isSelected());
				editor->updateEditorView();
				break;

			case TAG_MOD2_SWITCH:
				module->setMod2Switch(component->isSelected());
				editor->updateEditorView();
				break;
		}
	}
}


