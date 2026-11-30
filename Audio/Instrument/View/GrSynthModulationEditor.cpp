//
//  GrSynthModulationEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 15.10.16.
//

#include "GrSynthModulationEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"

#include "GrSynthModule.h"
#include "GrSynthModulation.h"



GrSynthModulationEditor::GrSynthModulationEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	

	addModuleTitle(posRect.spannedRect(1, 6), "Modulation", true);
	posRect.downResetX();

	
	posRect.setStart();


	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_CENTER, "Center", GrSynthModulation::getParamSetupData(GrSynthModulation::PARAM_CENTER), 1, _action);
	
	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_RANGE, "Range", GrSynthModulation::getParamSetupData(GrSynthModulation::PARAM_RANGE), 1, _action);

	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_RATE, "Rate", GrSynthModulation::getParamSetupData(GrSynthModulation::PARAM_RATE), 1, _action);

	posRect.right(2);

	uiAddKnob1(posRect, GrPosRect::MoveMode::DownResetXRestart, -1, TAG_MIX, "MIX", GrSynthModulation::getParamSetupData(GrSynthModulation::PARAM_MIX), 0, _action);


	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthModulationEditor::~GrSynthModulationEditor() noexcept {

}



void GrSynthModulationEditor::updateEditorView() noexcept {
	
	if (mModule) {

		GrSynthModulation *module = (GrSynthModulation *)mModule;

		setComponentValue(TAG_CENTER, module->getCenter());
		setComponentValue(TAG_RANGE, module->getRange());
		setComponentValue(TAG_RATE, module->getRate());
		setComponentValue(TAG_MIX, module->getMix());
	}
}



void GrSynthModulationEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthModulationEditor *editor = (GrSynthModulationEditor *)infoPtr;
		GrSynthModulation *module = (GrSynthModulation *)editor->getModule();
		
		GrFix value = component->value();
		
		switch (tag) {
			case TAG_CENTER: module->setCenter(value); break;
			case TAG_RANGE: module->setRange(value); break;
			case TAG_RATE: module->setRate(value); break;
			case TAG_MIX: module->setMix(value); break;
		}
	}
}


