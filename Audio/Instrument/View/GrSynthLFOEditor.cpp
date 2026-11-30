//
//  GrSynthLFOEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 12.12.16.
//

#include "GrSynthLFOEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrPopUpButton.h"
#include "GrCheckBox.h"
#include "GrSeparator.h"
#include "GrSynthModule.h"
#include "GrSynthLFO.h"



GrSynthLFOEditor::GrSynthLFOEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	
	addModuleTitle(posRect.spannedRect(1, 6), "LFO", true);

	posRect.downResetX();
	posRect.setStart();

	
	// Waveform Type
	
	GrLabel::addSmall(this, posRect.spannedRect(1, 2), "Waveform", GrAlignment::Center);
	posRect.down();
		
	GrPopUpButton *popUpButton = GrPopUpButton::add(this, posRect.spannedRect(1, 2), TAG_WAVEFORM);

	popUpButton->addItem("Sine", GrSynthLFO::WAVE_SINE);
	popUpButton->addItem("Triangle", GrSynthLFO::WAVE_TRIANGLE);
	popUpButton->addItem("Saw", GrSynthLFO::WAVE_SAW);
	popUpButton->addItem("Saw Up", GrSynthLFO::WAVE_SAW_UP);
	popUpButton->addItem("Square", GrSynthLFO::WAVE_SQUARE);
	popUpButton->addItem("Sample & Hold", GrSynthLFO::WAVE_SH);
	
	popUpButton->setAction(_action, this);
		
	posRect.downResetX();
		
	
	addCheckButton(posRect, GrPosRect::MoveMode::Right, TAG_RESTART, "Restart", _action);
	addCheckButton(posRect, GrPosRect::MoveMode::RightResetY, TAG_BIPOLAR, "Bipolar", _action);
	

	
	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_FREQ,  "Freq", GrSynthLFO::getParamSetupData(GrSynthLFO::PARAM_FREQ), 0, _action);

	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_RANDOM_SWITCH, TAG_RANDOM_AMOUNT, "Random", GrSynthLFO::getParamSetupData(GrSynthLFO::PARAM_RANDOM_FREQ), 0, _action);


	addVerticalSeparator(posRect, 4);


	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_DELAY_SWITCH, TAG_DELAY, "Delay", GrSynthLFO::getParamSetupData(GrSynthLFO::PARAM_DELAY_TIME), 0, _action);

	uiAddKnob1(posRect, GrPosRect::MoveMode::DownResetXRestart, -1, TAG_FADE_IN, "Fade", GrSynthLFO::getParamSetupData(GrSynthLFO::PARAM_FADE_IN), 0, _action);


	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_MOD1_SWITCH, TAG_MOD1_AMOUNT, "Mod Freq", GrSynthLFO::getParamSetupData(GrSynthLFO::PARAM_MOD_FREQ_AMOUNT), 0, _action);

	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_MOD2_SWITCH, TAG_MOD2_AMOUNT, "Mod Amp", GrSynthLFO::getParamSetupData(GrSynthLFO::PARAM_MOD_AMP_AMOUNT), 0, _action);

	addVerticalSeparator(posRect, 4);

	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_MODIFY, "Modify", GrSynthLFO::getParamSetupData(GrSynthLFO::PARAM_MODIFY), 0, _action);

	addVerticalSeparator(posRect, 4);

	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_LPF_FREQ, "LPF Freq", GrSynthLFO::getParamSetupData(GrSynthLFO::PARAM_LPF_FREQ), 0, _action);


	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthLFOEditor::~GrSynthLFOEditor() noexcept {

}



void GrSynthLFOEditor::updateEditorView() noexcept {

	if (mModule) {

		GrSynthLFO *module = (GrSynthLFO *)mModule;
		
		setComponentValue(TAG_WAVEFORM, module->getWaveform());

		setComponentSelected(TAG_RESTART, module->getRestartSwitch());
		setComponentSelected(TAG_BIPOLAR, module->getBipolarSwitch());


		setComponentValue(TAG_FREQ, module->getFreq());
		setComponentSelected(TAG_RANDOM_SWITCH, module->getRandomSwitch());
		setComponentEnabled(TAG_RANDOM_AMOUNT, module->getRandomSwitch());
		setComponentValue(TAG_RANDOM_AMOUNT, module->getRandomFreq());

		setComponentValue(TAG_DELAY, module->getDelay());
		setComponentSelected(TAG_DELAY_SWITCH, module->getDelaySwitch());
		setComponentEnabled(TAG_DELAY, module->getDelaySwitch());
		setComponentEnabled(TAG_FADE_IN, module->getDelaySwitch());
		setComponentValue(TAG_DELAY, module->getDelay());
		setComponentValue(TAG_FADE_IN, module->getFadeIn());
		
		setComponentSelected(TAG_MOD1_SWITCH, module->getModFreqSwitch());
		setComponentEnabled(TAG_MOD1_AMOUNT, module->getModFreqSwitch());
		setComponentValue(TAG_MOD1_AMOUNT, module->getModFreqAmount());

		setComponentSelected(TAG_MOD2_SWITCH, module->getModAmountSwitch());
		setComponentEnabled(TAG_MOD2_AMOUNT, module->getModAmountSwitch());
		setComponentValue(TAG_MOD2_AMOUNT, module->getModAmountAmount());
		
		setComponentValue(TAG_MODIFY, module->getModify());
		setComponentValue(TAG_LPF_FREQ, module->getLPFFreq());
	}
}



void GrSynthLFOEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthLFOEditor *editor = (GrSynthLFOEditor *)infoPtr;
		GrSynthLFO *module = (GrSynthLFO *)editor->getModule();
		
		GrFix value = component->value();
		bool mustUpdateEditor = false;
		
		switch (tag) {

			case TAG_WAVEFORM:
				module->setWaveform(component->valueAsInt32());
				mustUpdateEditor = true;
				break;
				
			case TAG_RESTART: module->setRestart(component->isSelected()); break;
			case TAG_BIPOLAR: module->setBipolar(component->isSelected()); break;
			case TAG_FREQ: module->setFreq(value); break;
			case TAG_RANDOM_SWITCH: module->setRandomSwitch(component->isSelected()); mustUpdateEditor = true; break;
			case TAG_RANDOM_AMOUNT: module->setRandomFreq(value); break;
			case TAG_MOD1_SWITCH: module->setModFreqSwitch(component->isSelected()); mustUpdateEditor = true; break;
			case TAG_MOD1_AMOUNT: module->setModFreqAmount(value); break;
			case TAG_MOD2_SWITCH: module->setModAmountSwitch(component->isSelected()); mustUpdateEditor = true; break;
			case TAG_MOD2_AMOUNT: module->setModAmountAmount(value); break;
			case TAG_DELAY_SWITCH: module->setDelaySwitch(component->isSelected()); mustUpdateEditor = true; break;
			case TAG_DELAY: module->setDelay(value); break;
			case TAG_FADE_IN: module->setFadeIn(value); break;
			case TAG_MODIFY: module->setModify(value); break;
			case TAG_LPF_FREQ: module->setLPFFreq(value); break;
		}
		
		if (mustUpdateEditor) {
			editor->updateEditorView();
		}
	}
}


