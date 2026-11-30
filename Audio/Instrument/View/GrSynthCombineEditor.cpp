//
//  GrSynthCombineEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 14.12.16.
//

#include "GrSynthCombineEditor.h"

#include "Gr.h"
#include "GrPosRect.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"

#include "GrSynthModule.h"
#include "GrSynthCombine.h"



GrSynthCombineEditor::GrSynthCombineEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	

	addModuleTitle(posRect.spannedRect(1, 6), "Combine", true);
	posRect.downResetX();

	
	posRect.setStart();

	
	// Operation
	
	GrLabel::addSmall(this, posRect.spannedRect(1, 2), "Operation Mode", GrAlignment::Center);
	posRect.down();
	
	GrPopUpButton *popUpButton = GrPopUpButton::add(this, posRect.spannedRect(1, 2), TAG_OPERATION);

	popUpButton->addItem("Add", GrSynthCombine::OPERATION_ADD);
	popUpButton->addItem("Subtract", GrSynthCombine::OPERATION_SUBTRACT);
	popUpButton->addItem("Multiply", GrSynthCombine::OPERATION_MULTIPLY);
	popUpButton->addItem("Min", GrSynthCombine::OPERATION_MIN);
	popUpButton->addItem("Max", GrSynthCombine::OPERATION_MAX);
	popUpButton->addItem("Absolute", GrSynthCombine::OPERATION_ABSOLUTE);
	
	popUpButton->setAction(_action, this);
	
	posRect.rightResetY(2);
	
	
	// Level 1
	
	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_LEVEL_1, "Level 1", GrSynthCombine::getParamSetupData(GrSynthCombine::PARAM_LEVEL_1), 0, _action);

	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_LEVEL_2, "Level 2", GrSynthCombine::getParamSetupData(GrSynthCombine::PARAM_LEVEL_2), 0, _action);

	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_SCALE, "Scale", GrSynthCombine::getParamSetupData(GrSynthCombine::PARAM_SCALE), 0, _action);
	
	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_OFFSET, "Offset", GrSynthCombine::getParamSetupData(GrSynthCombine::PARAM_OFFSET), 0, _action);


	
	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthCombineEditor::~GrSynthCombineEditor() noexcept {

}



void GrSynthCombineEditor::updateEditorView() noexcept {
	
	if (mModule) {

		GrSynthCombine *module = (GrSynthCombine *)mModule;

		setComponentValue(TAG_OPERATION, module->getOperation());
		setComponentValue(TAG_LEVEL_1, module->getLevel1());
		setComponentValue(TAG_LEVEL_2, module->getLevel2());
		setComponentValue(TAG_SCALE, module->getScale());
		setComponentValue(TAG_OFFSET, module->getOffset());
	}
}



void GrSynthCombineEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {

		GrSynthCombineEditor *editor = (GrSynthCombineEditor *)infoPtr;
		GrSynthCombine *module = (GrSynthCombine *)editor->getModule();

		GrFix value = component->value();
		
		switch (tag) {
			case TAG_OPERATION:
				module->setOperation(component->valueAsInt32());
				editor->instrumentViewNeedsDisplay();
				break;
				
			case TAG_LEVEL_1: module->setLevel1(value); break;
			case TAG_LEVEL_2: module->setLevel2(value); break;
			case TAG_SCALE: module->setScale(value); break;
			case TAG_OFFSET: module->setOffset(value); break;
		}
	}
}
