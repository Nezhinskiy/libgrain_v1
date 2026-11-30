//
//  GrSynthOscEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 22.09.16.
//

#include "GrSynthOscEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"
#include "GrSeparator.h"
#include "GrIconButton.h"
#include "GrOpenPanel.h"
#include "GrWaveView.h"

#include "GrSynthModule.h"
#include "GrSynthOsc.h"



GrSynthOscEditor::GrSynthOscEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	
	addModuleTitle(posRect.spannedRect(1, 6), "Oscillator", true);

	posRect.downResetX();
	posRect.setStart();

	
	
	// Waveform Type
	
	GrLabel::addSmall(this, posRect.spannedRect(1, 2), "Waveform", GrAlignment::Center);
	posRect.down();

	GrPopUpButton *popUpButton = GrPopUpButton::add(this, posRect.spannedRect(1, 2), TAG_WAVEFORM);
	
	popUpButton->addItem("Sine", GrSynthOsc::WAVE_SINE);
	popUpButton->addItem("Triangle", GrSynthOsc::WAVE_TRIANGLE);
	popUpButton->addItem("Saw", GrSynthOsc::WAVE_SAW);
	popUpButton->addItem("Square", GrSynthOsc::WAVE_SQUARE);
	popUpButton->addItem("Saw/Square", GrSynthOsc::WAVE_SAWSQUARE);

	popUpButton->addSeparator();

	popUpButton->addItem("Saw -12 dB", GrSynthOsc::WAVE_SOFT_SAW_12DB);
	popUpButton->addItem("Saw -24 dB", GrSynthOsc::WAVE_SOFT_SAW_24DB);
	popUpButton->addItem("Square -12 dB", GrSynthOsc::WAVE_SOFT_SQUARE_12DB);
	popUpButton->addItem("Square -24 dB", GrSynthOsc::WAVE_SOFT_SQUARE_24DB);

	popUpButton->addSeparator();

	popUpButton->addItem("Pulse 2 %", GrSynthOsc::WAVE_PULSE_2);
	popUpButton->addItem("Pulse 5 %", GrSynthOsc::WAVE_PULSE_5);
	popUpButton->addItem("Pulse 10 %", GrSynthOsc::WAVE_PULSE_10);
	popUpButton->addItem("Pulse 20 %", GrSynthOsc::WAVE_PULSE_20);
	popUpButton->addItem("Pulse 30 %", GrSynthOsc::WAVE_PULSE_30);
	popUpButton->addItem("Pulse 40 %", GrSynthOsc::WAVE_PULSE_40);
	
	popUpButton->addSeparator();
	
	popUpButton->addItem("Rectified Sine", GrSynthOsc::WAVE_RECTIFIED_SINE);
	popUpButton->addItem("Absolute Sine", GrSynthOsc::WAVE_ABSOLUTE_SINE);
	popUpButton->addItem("Alternating Sine", GrSynthOsc::WAVE_ALTERNATING_SINE);
	popUpButton->addItem("Camel Sine", GrSynthOsc::WAVE_CAMEL_SINE);
	
	popUpButton->addSeparator();
	
	popUpButton->addItem("Nucleus (magic)", GrSynthOsc::WAVE_NUCLEUS);
	popUpButton->addItem("Fibonacci", GrSynthOsc::WAVE_FIBONACCI);
	
	popUpButton->addSeparator();

	popUpButton->addItem("Custom", GrSynthOsc::WAVE_CUSTOM);
	popUpButton->addItem("Load ...", GrSynthOsc::WAVE_CUSTOM + 1);

	popUpButton->setAction(_action, this);
	
	posRect.down();
	

	//

	mWaveView = new GrWaveView(posRect.spannedRect(3, 2));
	addComponent(mWaveView);

	posRect.down(3);
	posRect.resetY();
	posRect.right(2);
		
	
	// Transpose
	
	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_TRANSPOSE_SWITCH, TAG_TRANSPOSE, "Transpose", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_TRANSPOSE), 0, _action);

	
	// Tune

	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_TUNE_SWITCH, TAG_TUNE, "Tune", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_TUNE), 0, _action);
	
	
	// Random Tune
	
	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_RANDOM_SWITCH, TAG_RANDOM, "Random", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_RANDOM), 0, _action);
	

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

	
	// Phase

	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_PHASE_SWITCH, TAG_PHASE, "Phase", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_PHASE), 0, _action);

	
	// Phase Random

	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_PHASE_RANDOM, "Random", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_PHASE_RANDOM), 0, _action);
	
	addVerticalSeparator(posRect, 4);

	
	// Pitch Modulation 1
	
	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_MOD1_SWITCH, TAG_MOD1_AMOUNT, "Pitch 1", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_MOD1_AMOUNT), 0, _action);
	

	// Pitch Modulation 2
	
	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_MOD2_SWITCH, TAG_MOD2_AMOUNT, "Pitch 2", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_MOD2_AMOUNT), 0, _action);
	
	addVerticalSeparator(posRect, 4);

	
	// Wave Mod

	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_WAVE_MOD_SWITCH, TAG_WAVE_MOD_AMOUNT, "Wave Mod", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_WAVE_MOD_AMOUNT), 0, _action);

	// Wave Mod Span
	
	uiAddKnob1(posRect, GrPosRect::MoveMode::DownResetXRestart, -1, TAG_WAVE_MOD_SPAN, "Span", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_WAVE_MOD_SPAN), 0, _action);
	
	
	// Options
	
	
	addCheckButton(posRect, GrPosRect::MoveMode::Right, TAG_INVERT_WAVE, "Reverse", _action);
	addCheckButton(posRect, GrPosRect::MoveMode::Right, TAG_INVERT_POLARITY, "- Polarity", _action);
	addCheckButton(posRect, GrPosRect::MoveMode::Right, TAG_TUNE_BEAT_MODE, "Tune Beat", _action);
	addCheckButton(posRect, GrPosRect::MoveMode::Right, TAG_HARD_ATTACK, "Hard", _action);

	GrLabel::addSmall(this, posRect, "Harmonic", GrAlignment::Right);
	posRect.right();

	textField = GrTextField::add(this, posRect, nullptr, _action, TAG_HARMONIC, this);
	textField->setNumberMode(true);
	textField->setValueRangeInt32(1, 512);
	
	posRect.downResetX();
	posRect.setStart();


	// Drive
	
	uiAddKnob3(posRect, GrPosRect::MoveMode::Right, "Drive", TAG_DRIVE_MODE, TAG_DRIVE, 0,
			  GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_DRIVE_AMOUNT), _action);
	if ((popUpButton = (GrPopUpButton *)getComponentByTag(TAG_DRIVE_MODE))) {
		popUpButton->addItem("OFF", GrSynthOsc::DRIVE_OFF);
		popUpButton->addItem("T1", GrSynthOsc::DRIVE_1);
		popUpButton->addItem("T2", GrSynthOsc::DRIVE_2);
	}

	
	// Bit Depth
	
	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_BIT_DEPTH_SWITCH, TAG_BIT_DEPTH, "Bit Depth", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_BIT_DEPTH), 0, _action);

	addVerticalSeparator(posRect, 4);

	
	// Multi Count

	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_MULTI_SWITCH, TAG_MULTI_COUNT, "Multi", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_MULTI_COUNT), 0, _action);
	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_DISTRIBUTION, "Distr.", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_DISTRIBUTION), 0, _action);
	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_DISTRIBUTION_POW, "Pow", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_DISTRIBUTION_POW), 3, _action);


    posRect.downResetX(5);
    posRect.setStart();

    
    // Feedback

    uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_FEEDBACK_AMOUNT, "Feedback", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_FEEDBACK_AMOUNT), 0, _action);
    uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_FEEDBACK_DELAY, "Delay", GrSynthOsc::getParamSetupData(GrSynthOsc::PARAM_FEEDBACK_DELAY), 0, _action);

    addVerticalSeparator(posRect, 4);

    
	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthOscEditor::~GrSynthOscEditor() noexcept {

}



void GrSynthOscEditor::updateEditorView() noexcept {
	
	if (mModule) {

		GrSynthOsc *module = (GrSynthOsc *)mModule;
		
		setComponentValue(TAG_WAVEFORM, module->getWaveIndex());

		setComponentSelected(TAG_PHASE_SWITCH, module->getPhaseSwitch());

		setComponentEnabled(TAG_PHASE, module->getPhaseSwitch());
		setComponentValue(TAG_PHASE, module->getPhase());

		setComponentEnabled(TAG_PHASE_RANDOM, module->getPhaseSwitch());
		setComponentValue(TAG_PHASE_RANDOM, module->getPhaseRandom());

		setComponentSelected(TAG_TRANSPOSE_SWITCH, module->getTransposeSwitch());
		setComponentEnabled(TAG_TRANSPOSE, module->getTransposeSwitch());
		setComponentValue(TAG_TRANSPOSE, module->getTranspose());

		setComponentSelected(TAG_TUNE_SWITCH, module->getTuneSwitch());
		setComponentEnabled(TAG_TUNE, module->getTuneSwitch());
		setComponentValue(TAG_TUNE, module->getTune());

		setComponentSelected(TAG_RANDOM_SWITCH, module->getRandomSwitch());
		setComponentEnabled(TAG_RANDOM, module->getRandomSwitch());
		setComponentValue(TAG_RANDOM, module->getRandom());

		setComponentSelected(TAG_PITCH_SCALE_SWITCH, module->getPitchScaleSwitch());
		setComponentEnabled(TAG_SCALE, module->getPitchScaleSwitch());
		setComponentEnabled(TAG_PIVOT, module->getPitchScaleSwitch());
		setComponentValue(TAG_SCALE, module->getPitchScale());
		setComponentValue(TAG_PIVOT, module->getPitchScalePivot());

		setComponentSelected(TAG_MOD1_SWITCH, module->getMod1Switch());
		setComponentEnabled(TAG_MOD1_AMOUNT, module->getMod1Switch());
		setComponentValue(TAG_MOD1_AMOUNT, module->getMod1Amount());

		setComponentSelected(TAG_MOD2_SWITCH, module->getMod2Switch());
		setComponentEnabled(TAG_MOD2_AMOUNT, module->getMod2Switch());
		setComponentValue(TAG_MOD2_AMOUNT, module->getMod2Amount());

		setComponentSelected(TAG_WAVE_MOD_SWITCH, module->getWaveModSwitch());
		setComponentEnabled(TAG_WAVE_MOD_AMOUNT, module->getWaveModSwitch());
		setComponentEnabled(TAG_WAVE_MOD_SPAN, module->getWaveModSwitch());
		setComponentValue(TAG_WAVE_MOD_AMOUNT, module->getWaveModAmount());
		setComponentValue(TAG_WAVE_MOD_SPAN, module->getWaveModSpan());

		setComponentValue(TAG_DRIVE_MODE, module->getDriveMode());
		setComponentEnabled(TAG_DRIVE, module->getDriveMode() != 0);
		setComponentValue(TAG_DRIVE, module->getDriveAmount());

		setComponentSelected(TAG_BIT_DEPTH_SWITCH, module->getBitDepthSwitch());
		setComponentEnabled(TAG_BIT_DEPTH, module->getBitDepthSwitch());
		setComponentValue(TAG_BIT_DEPTH, module->getBitDepth());

		setComponentSelected(TAG_INVERT_WAVE, module->getInvertWave());
		setComponentSelected(TAG_INVERT_POLARITY, module->getInvertPolarity());
		setComponentSelected(TAG_TUNE_BEAT_MODE, module->getTuneBeat());
		setComponentSelected(TAG_HARD_ATTACK, module->getHardAttack());

		setComponentValue(TAG_HARMONIC, module->getHarmonic());

		setComponentSelected(TAG_MULTI_SWITCH, module->getMultiSwitch());
		setComponentEnabled(TAG_MULTI_COUNT, module->getMultiSwitch());
		setComponentValue(TAG_MULTI_COUNT, module->getMultiCount());
		setComponentEnabled(TAG_DISTRIBUTION, module->getMultiSwitch());
		setComponentValue(TAG_DISTRIBUTION, module->getDistribution());
		setComponentValue(TAG_DISTRIBUTION_POW, module->getDistributionPow());

        setComponentValue(TAG_FEEDBACK_AMOUNT, module->getFeedbackAmount());
        setComponentValue(TAG_FEEDBACK_DELAY, module->getFeedbackDelay());


		mWaveView->setWave(module->getWave());
	}
}



void GrSynthOscEditor::updateWaveformDisplay() const noexcept {

	if (GrSynthOsc *module = (GrSynthOsc *)getModule())
		mWaveView->setWave(module->getWave());
}



void GrSynthOscEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthOscEditor *editor = (GrSynthOscEditor *)infoPtr;
		GrSynthOsc *module = (GrSynthOsc *)editor->getModule();
		
		GrFix value = component->value();
		
		bool mustUpdateEditor = false;
		bool mustUpdateInstrumentView = false;
		
		
		switch (tag) {
				
			case TAG_WAVEFORM:
				if (component->valueAsInt32() == GrSynthOsc::WAVE_CUSTOM + 1) {
					editor->loadWaveform();
//					editor->updateWaveformDisplay();	// TODO:
					module->setWaveIndex(GrSynthOsc::WAVE_CUSTOM);
				}
				else {
					module->setWaveIndex(component->valueAsInt32());
					mustUpdateInstrumentView = true;
				}
				mustUpdateEditor = true;
				break;
				
			case TAG_TRANSPOSE_SWITCH:
				module->setTransposeSwitch(component->isSelected());
				mustUpdateEditor = true;
				mustUpdateInstrumentView = true;
				break;

			case TAG_TRANSPOSE:
				module->setTranspose(value.int32());
				mustUpdateInstrumentView = true;
				break;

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
			
			case TAG_PHASE_SWITCH:
				module->setPhaseSwitch(component->isSelected());
				mustUpdateEditor = true;
				break;

			case TAG_PHASE:
				module->setPhase(value);
				break;
				
			case TAG_PHASE_RANDOM:
				module->setPhaseRandom(value);
				break;

			case TAG_PITCH_SCALE_SWITCH:
				module->setPitchScaleSwitch(component->isSelected());
				mustUpdateEditor = true;
				break;
			
			case TAG_MOD1_SWITCH:
				module->setMod1Switch(component->isSelected());
				mustUpdateEditor = true;
				break;
				
			case TAG_MOD1_AMOUNT:
				module->setMod1Amount(value);
				break;
				
			case TAG_MOD2_SWITCH:
				module->setMod2Switch(component->isSelected());
				mustUpdateEditor = true;
				break;
				
			case TAG_MOD2_AMOUNT:
				module->setMod2Amount(value);
				break;
				
			case TAG_WAVE_MOD_SWITCH:
				module->setWaveModSwitch(component->isSelected());
				mustUpdateEditor = true;
				break;
				
			case TAG_WAVE_MOD_AMOUNT:
				module->setWaveModAmount(value);
				break;

			case TAG_WAVE_MOD_SPAN:
				module->setWaveModSpan(value);
				break;

			case TAG_PIVOT:
				module->setPitchScalePivot(value);
				break;

			case TAG_SCALE:
				module->setPitchScale(value);
				break;
			
			case TAG_INVERT_WAVE:
				module->setInvertWave(component->isSelected());
				break;

			case TAG_INVERT_POLARITY:
				module->setInvertPolarity(component->isSelected());
				break;

			case TAG_TUNE_BEAT_MODE:
				module->setTuneBeat(component->isSelected());
				break;

			case TAG_HARD_ATTACK:
				module->setHardAttack(component->isSelected());
				break;

			case TAG_HARMONIC:
				module->setHarmonic(value);
				mustUpdateInstrumentView = true;
				break;
			
			case TAG_DRIVE:
				module->setDriveAmount(value);
				break;
				
			case TAG_DRIVE_MODE:
				module->setDriveMode(component->valueAsInt32());
				mustUpdateEditor = true;
				break;
				
			case TAG_BIT_DEPTH_SWITCH:
				module->setBitDepthSwitch(component->isSelected());
				mustUpdateEditor = true;
				break;

			case TAG_BIT_DEPTH:
				module->setBitDepth(value.int32());
				break;

			case TAG_MULTI_SWITCH:
				module->setMultiSwitch(component->isSelected());
				mustUpdateEditor = true;
				mustUpdateInstrumentView = true;
				break;

			case TAG_MULTI_COUNT:
				module->setMultiCount(value.int32());
				mustUpdateInstrumentView = true;
				break;

			case TAG_DISTRIBUTION:
				module->setDistribution(value);
				break;

			case TAG_DISTRIBUTION_POW:
				module->setDistributionPow(value);
				break;
                
            case TAG_FEEDBACK_AMOUNT:
                module->setFeedbackAmount(value);
                break;
                
            case TAG_FEEDBACK_DELAY:
                module->setFeedbackDelay(value);
                break;
		}
		
		if (mustUpdateEditor)
			editor->updateEditorView();
	
		if (mustUpdateInstrumentView)
			editor->instrumentViewNeedsDisplay();
	}
}



bool GrSynthOscEditor::loadWaveform() noexcept {

	bool result = false;

	GrOpenPanel *openPanel = new GrOpenPanel("WaveformDirPath");

	if (openPanel) {

		openPanel->setAudioTypes();
		if (openPanel->runModal()) {
		
			GrString filePath = openPanel->getFilePathAtIndex(0);
            if (GrSynthOsc *module = (GrSynthOsc *)getModule()) {
					
                module->loadWaveformFromFile(filePath);
                result = true;
			}
			
			openPanel->dirPathToUserDefaults();
		}
		
		delete openPanel;
	}
	
	return result;
}


