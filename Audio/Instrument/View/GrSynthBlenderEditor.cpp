//
//  GrSynthBlenderEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 12.04.17.
//

#include "GrSynthBlenderEditor.h"

#include "Gr.h"
#include "GrPosRect.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"

#include "GrSynthModule.h"
#include "GrSynthBlender.h"



GrSynthBlenderEditor::GrSynthBlenderEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	

	addModuleTitle(posRect.spannedRect(1, 6), "Blender", true);
	posRect.downResetX();

	
	posRect.setStart();

	
	// Levels

	for (i32_t i = 0; i < GrSynthBlender::INPUT_COUNT; i++) {
	
		char label[20];
		snprintf(label, 20, "Level %d", i + 1);

		uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_LEVEL_1 + i, label, GrSynthBlender::getParamSetupData(GrSynthBlender::PARAM_LEVEL_1 + i), 1, _action);
	}

	
	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthBlenderEditor::~GrSynthBlenderEditor() noexcept {

}



void GrSynthBlenderEditor::updateEditorView() noexcept {
	
	if (mModule) {

		GrSynthBlender *module = (GrSynthBlender *)mModule;

		for (i32_t i = 0; i < GrSynthBlender::INPUT_COUNT; i++) {
			setComponentValue(TAG_LEVEL_1 + i, module->getLevel(i));
		}
	}
}



void GrSynthBlenderEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthBlenderEditor *editor = (GrSynthBlenderEditor *)infoPtr;
		GrSynthBlender *module = (GrSynthBlender *)editor->getModule();

		GrFix value = component->value();

		if (tag >= TAG_LEVEL_1 && tag <= TAG_LEVEL_4) {
			module->setLevel(tag - TAG_LEVEL_1, value);
		}
		else {
			switch (tag) {
			}
		}
	}
}
