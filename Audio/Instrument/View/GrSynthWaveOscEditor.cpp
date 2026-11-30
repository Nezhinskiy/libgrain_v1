//
//  GrSynthWaveOscEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 22.09.16.
//

#include "GrSynthWaveOscEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"

#include "GrSynthModule.h"
#include "GrSynthWaveOsc.h"



GrSynthWaveOscEditor::GrSynthWaveOscEditor() noexcept : GrSynthEditor() {
	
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
		GrKnob *knob = GrKnob::add(this, posRect.centeredRect(52, 52), TAG_TRANSPOSE + i);

		switch(i) {
			case KNOB_TRANSPOSE:
				knob->setUpReal(-64, 64, 0, 0, 1, 12);
				knob->setFractionalDigits(0);
				break;

			case KNOB_TUNE:
				knob->setUpReal(-0.5, 0.5, 0, 0, 0.01, 0.1);
				knob->setFractionalDigits(0);
				break;
			
			case KNOB_RANDOM:
				knob->setUpReal(0, 100, 0, 0, 0.1, 1);
				knob->setFractionalDigits(0);
				break;

			case KNOB_FM_AMOUNT:
				knob->setUpReal(0, 1000, 0, 0, 0.1, 1);
				knob->setFractionalDigits(0);
				break;
		}
		
//		knob->disableValueDisplay();
		knob->setAction(_action, this);
		mKnobs[i] = knob;
		posRect.right();
	}


	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthWaveOscEditor::~GrSynthWaveOscEditor() noexcept {

}



void GrSynthWaveOscEditor::updateEditorView() noexcept {
	
	if (mModule) {

		GrSynthWaveOsc *module = (GrSynthWaveOsc *)mModule;

		mKnobs[KNOB_TRANSPOSE]->setValue(module->getTranspose());
		mKnobs[KNOB_TUNE]->setValue(module->getTune());
		mKnobs[KNOB_RANDOM]->setValue(module->getRandom());
//		mKnobs[KNOB_FM_AMOUNT]->setValue(module->getFMAmount());	// TODO: ...
	}
}



void GrSynthWaveOscEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthWaveOscEditor *editor = (GrSynthWaveOscEditor *)infoPtr;
		GrSynthWaveOsc *module = (GrSynthWaveOsc *)editor->getModule();
		
		GrFix value = component->value();
		
		switch (tag) {

			case TAG_TRANSPOSE:
				if (module->setTranspose(value))
					editor->instrumentViewNeedsDisplay();
				break;

			case TAG_TUNE:
				module->setTune(value);
				break;

			case TAG_RANDOM:
				module->setRandom(value);
				break;
/* TODO: ...
			case TAG_PITCH_FM_AMOUNT:
				module->setFMAmount(value);
				break;
*/		}
	}
}


