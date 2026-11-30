//
//  GrSynthEnsembleOscEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 01.01.19.
//

#include "GrSynthEnsembleOscEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"

#include "GrSynthModule.h"
#include "GrSynthEnsembleOsc.h"



GrSynthEnsembleOscEditor::GrSynthEnsembleOscEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);

	addModuleTitle(posRect.spannedRect(1, 6), "Ensemble Oscillator", true);
	posRect.downResetX();
	
	
	static const char *labelTexts[] = { "Transpose", "Tune", "Random", "FM" };
	for (i32_t i = 0; i < 4; i++) {
		GrLabel *label = GrLabel::add(this, posRect, labelTexts[i], GrAlignment::Center);
		label->useAppSmallFont();
		posRect.right();
	}
	
	posRect.downResetX();
	posRect.setHeight(UI_KNOB_HEIGHT);
	
	for (i32_t i = 0; i < 4; i++) {
		GrKnob *knob = GrKnob::add(this, posRect.centeredRect(52, 52));
		
		switch(i) {
		}
		
//		knob->disableValueDisplay();
		mKnobs[i] = knob;
		posRect.right();
	}


	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthEnsembleOscEditor::~GrSynthEnsembleOscEditor() noexcept {

}



void GrSynthEnsembleOscEditor::updateEditorView() noexcept {
	
	if (mModule) {

		GrSynthEnsembleOsc *module = (GrSynthEnsembleOsc *)mModule;
	}
}



void GrSynthEnsembleOscEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthEnsembleOscEditor *editor = (GrSynthEnsembleOscEditor *)infoPtr;
		GrSynthEnsembleOsc *module = (GrSynthEnsembleOsc *)editor->getModule();
		
		GrFix value = component->value();
		
		switch (tag) {
		}
	}
}


