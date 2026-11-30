//
//  GrSynthSamplerEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 01.03.18.
//

#include "GrSynthSamplerEditor.h"

#include "Gr.h"
#include "GrScreen.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"
#include "GrSeparator.h"

#include "GrSynthModule.h"
#include "GrSynthSampler.h"
#include "GrAudioSampleMapEditorWindow.h"



GrAudioSampleMapEditorWindow *GrSynthSamplerEditor::gSampleMapEditor = nullptr;



GrSynthSamplerEditor::GrSynthSamplerEditor() noexcept : GrSynthEditor() {
	
	if (!gSampleMapEditor) {
		GrScreen *mainScreen = GrApp::mainScreen();
		if (mainScreen) {
			gSampleMapEditor = new GrAudioSampleMapEditorWindow("Sample Map Editor", mainScreen->getVisibleRect(), GrWindow::STYLE_DEFAULT, mainScreen);
		}
	}
	
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);

	
	addModuleTitle(posRect.spannedRect(1, 6), "Sampler", true);

	posRect.downResetX();
	posRect.setStart();
	posRect.right(2);


	// Transpose
	
	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_TRANSPOSE_SWITCH, TAG_TRANSPOSE, "Transpose", GrSynthSampler::getParamSetupData(GrSynthSampler::PARAM_TRANSPOSE), 0, _action);

	
	// Tune

	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_TUNE_SWITCH, TAG_TUNE, "Tune", GrSynthSampler::getParamSetupData(GrSynthSampler::PARAM_TUNE), 0, _action);
	
	
	// Random Tune
	
	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_RANDOM_SWITCH, TAG_RANDOM, "Random", GrSynthSampler::getParamSetupData(GrSynthSampler::PARAM_RANDOM), 0, _action);
	

	// Scale
	
	GrLabel::addSmall(this, posRect, "Scale", GrAlignment::Center);
	posRect.down();

	GrToggle *toggle = GrToggle::add(this, posRect.centeredRect(20, UI_TOGGLE_HEIGHT), TAG_PITCH_SCALE_SWITCH);
	toggle->setAction(_action, this);
	posRect.down();
	
	GrTextField *textField = GrTextField::add(this, posRect, nullptr, _action, TAG_SCALE, this);
	textField->setValueRangeInt32(-10, 10);
	posRect.down();
	
	GrLabel::addSmall(this, posRect, "Pivot", GrAlignment::Center);
	posRect.down();
	
	textField = GrTextField::add(this, posRect, nullptr, _action, TAG_PIVOT, this);
	textField->setValueRangeInt32(1, 140);

	posRect.downResetX();
	posRect.right(2);

	
	// Pitch Modulation 1
	
	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_MOD1_SWITCH, TAG_MOD1_AMOUNT, "Pitch 1", GrSynthSampler::getParamSetupData(GrSynthSampler::PARAM_MOD1_AMOUNT), 0, _action);
	

	// Pitch Modulation 2
	
	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_MOD2_SWITCH, TAG_MOD2_AMOUNT, "Pitch 2", GrSynthSampler::getParamSetupData(GrSynthSampler::PARAM_MOD2_AMOUNT), 0, _action);
	
	addVerticalSeparator(posRect, 4);
	

	// Edit Button

	GrButton *button = GrButton::addSmall(this, posRect, "Edit ...", TAG_EDIT_MAP);
	button->setAction(_action, this);
	posRect.downResetX();
	posRect.setStart();

	
	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthSamplerEditor::~GrSynthSamplerEditor() noexcept {

}



void GrSynthSamplerEditor::updateEditorView() noexcept {
	
	if (mModule) {
		
		GrSynthSampler *module = (GrSynthSampler *)mModule;
		/*
		 mToggles[TOGGLE_TRANSPOSE]->setSelected(module->getPitchTransposeSwitch());
		 mKnobs[KNOB_TRANSPOSE]->setValue(module->getPitchTranspose());
		 mKnobs[KNOB_TRANSPOSE]->setEnabled(module->getPitchTransposeSwitch());
		
		 mToggles[TOGGLE_TUNE]->setSelected(module->getTuneSwitch());
		 mKnobs[KNOB_TUNE]->setValue(module->getTune());
		 mKnobs[KNOB_TUNE]->setEnabled(module->getTuneSwitch());
		
		 mToggles[TOGGLE_RANDOM]->setSelected(module->getRandomSwitch());
		 mKnobs[KNOB_RANDOM]->setValue(module->getRandom());
		 mKnobs[KNOB_RANDOM]->setEnabled(module->getRandomSwitch());
		
		 mToggles[TOGGLE_PITCH_SCALE]->setSelected(module->getPitchScaleSwitch());
		 mTextFields[TEXTFIELD_PITCH_SCALE]->setValue(module->getPitchScale());
		 mTextFields[TEXTFIELD_PITCH_PIVOT]->setValue(module->getPitchScalePmot());
		 mTextFields[TEXTFIELD_PITCH_SCALE]->setEnabled(module->getPitchScaleSwitch());
		 mTextFields[TEXTFIELD_PITCH_PIVOT]->setEnabled(module->getPitchScaleSwitch());
		
		 mToggles[TOGGLE_PITCH_MOD1]->setSelected(module->getPitchMod1Switch());
		 mKnobs[KNOB_PITCH_MOD1]->setValue(module->getPitchMod1());
		 mKnobs[KNOB_PITCH_MOD1]->setEnabled(module->getPitchMod1Switch());
		
		 mToggles[TOGGLE_PITCH_MOD2]->setSelected(module->getPitchMod2Switch());
		 mKnobs[KNOB_PITCH_MOD2]->setValue(module->getPitchMod2());
		 mKnobs[KNOB_PITCH_MOD2]->setEnabled(module->getPitchMod2Switch());
		 */
	}
}



void GrSynthSamplerEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthSamplerEditor *editor = (GrSynthSamplerEditor *)infoPtr;
		GrSynthSampler *module = (GrSynthSampler *)editor->getModule();
		
		GrFix value = component->value();
		
		bool mustUpdateEditor = false;
		bool mustUpdateInstrumentView = false;


		switch (tag) {
//			case TAG_TRANSPOSE_SWITCH:
//				module->setPitchTransposeSwitch(component->isSelected());
//				mustUpdateEditor = true;
//				mustUpdateInstrumentView = true;
//				break;
				
//			case TAG_TRANSPOSE:
//				module->setPitchTranspose(std::round(value.getReal64()));
//				mustUpdateInstrumentView = true;
//				break;
				
			case TAG_TUNE_SWITCH:
				module->setTuneSwitch(component->isSelected());
				mustUpdateEditor = true;
				break;
				
			case TAG_TUNE:
				module->setTune(value);
				break;
				
			case TAG_RANDOM_SWITCH:
				module->setRandomSwitch(component->isSelected());
				mustUpdateEditor = true;
				break;
				
			case TAG_RANDOM:
				module->setRandom(value);
				break;
				
			case TAG_PITCH_SCALE_SWITCH:
				module->setPitchScaleSwitch(component->isSelected());
				mustUpdateEditor = true;
				break;
				
//			case TAG_PITCH_MOD1_SWITCH:
//				module->setPitchMod1Switch(component->isSelected());
//				mustUpdateEditor = true;
//				break;
				
//			case TAG_PITCH_MOD1:
//				module->setPitchMod1Amount(value);
//				break;
				
//			case TAG_PITCH_MOD2_SWITCH:
//				module->setPitchMod2Switch(component->isSelected());
//				mustUpdateEditor = true;
//				break;
				
//			case TAG_PITCH_MOD2:
//				module->setPitchMod2Amount(value);
//				break;
				
//			case TAG_PITCH_PIVOT:
//				module->setPitchScalePivot(value);
//				break;
				
//			case TAG_PITCH_SCALE:
//				module->setPitchScale(value);
//				break;
				
			case TAG_EDIT_MAP:
				module->modularSynth();
				if (gSampleMapEditor) {
					gSampleMapEditor->setSampleMap(module->getSampleMap());
					gSampleMapEditor->makeKeyAndOrderFront();
				}
				break;
		}

		if (mustUpdateEditor)
			editor->updateEditorView();
		
		if (mustUpdateInstrumentView)
			editor->instrumentViewNeedsDisplay();
	}
}


