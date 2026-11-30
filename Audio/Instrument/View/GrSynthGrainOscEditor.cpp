//
//  GrSynthGrainOscEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 20.05.19.
//

#include "GrSynthGrainOscEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"

#include "GrSynthModule.h"
#include "GrSynthGrainOsc.h"



GrSynthGrainOscEditor::GrSynthGrainOscEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);

	addModuleTitle(posRect.spannedRect(1, 6), "Wavetable Oscillator", true);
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
		GrKnob *knob = GrKnob::add(this, posRect.centeredRect(52, 52), TAG_A + i);
		
		switch(i) {
			case KNOB_A:
				break;
		}
		
//		knob->disableValueDisplay();
		knob->setAction(_action, this);
		mKnobs[i] = knob;
		posRect.right();
	}


	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthGrainOscEditor::~GrSynthGrainOscEditor() noexcept {

}



void GrSynthGrainOscEditor::updateEditorView() noexcept {
	
	if (mModule) {

		GrSynthGrainOsc *module = (GrSynthGrainOsc *)mModule;
	}
}



void GrSynthGrainOscEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthGrainOscEditor *editor = (GrSynthGrainOscEditor *)infoPtr;
		GrSynthGrainOsc *module = (GrSynthGrainOsc *)editor->getModule();
		
		GrFix value = component->value();
		
		switch (tag) {

			case TAG_A:
				editor->instrumentViewNeedsDisplay();
				break;
		}
	}
}


