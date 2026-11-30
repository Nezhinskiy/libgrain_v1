//
//  GrSynthRandomEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 11.04.17.
//

#include "GrSynthRandomEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"

#include "GrSynthModule.h"
#include "GrSynthRandom.h"



GrSynthRandomEditor::GrSynthRandomEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	
	addModuleTitle(posRect.spannedRect(1, 6), "Random Generator", true);
	posRect.downResetX();
	posRect.setStart();


	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_MIN, "Min", GrSynthRandom::getParamSetupData(GrSynthRandom::PARAM_MIN), 1, _action);
	
	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_MAX, "Max", GrSynthRandom::getParamSetupData(GrSynthRandom::PARAM_MAX), 1, _action);

	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_STEPS, "Steps", GrSynthRandom::getParamSetupData(GrSynthRandom::PARAM_STEPS), 0, _action);

	addVerticalSeparator(posRect, 4);


	
	
	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthRandomEditor::~GrSynthRandomEditor() noexcept {

}



void GrSynthRandomEditor::updateEditorView() noexcept {
	
	if (mModule) {

		GrSynthRandom *module = (GrSynthRandom *)mModule;
		
		setComponentValue(TAG_MIN, module->getMin());
		setComponentValue(TAG_MAX, module->getMax());
		setComponentValue(TAG_STEPS, module->getSteps());
	}
}



void GrSynthRandomEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthRandomEditor *editor = (GrSynthRandomEditor *)infoPtr;
		GrSynthRandom *module = (GrSynthRandom *)editor->getModule();
		
		GrFix value = component->value();
		
		bool mustUpdateEditor = false;
		bool mustUpdateInstrumentView = false;
		
		
		switch (tag) {

			case TAG_MIN: module->setMin(value); mustUpdateInstrumentView = true; break;
			case TAG_MAX: module->setMax(value); mustUpdateInstrumentView = true; break;
			case TAG_STEPS: module->setSteps(value.int32()); mustUpdateInstrumentView = true; break;
		}
		
		if (mustUpdateEditor)
			editor->updateEditorView();
	
		if (mustUpdateInstrumentView)
			editor->instrumentViewNeedsDisplay();
	}
}


