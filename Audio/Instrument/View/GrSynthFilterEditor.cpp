//
//  GrSynthFilterEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.09.16.
//

#include "GrSynthFilterEditor.h"
#include "GrSynthModule.h"
#include "GrSynthFilter.h"
#include "GrAudio.h"
#include "GrSeparator.h"



GrSynthFilterEditor::GrSynthFilterEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	
	addModuleTitle(posRect.spannedRect(1, 6), "Filter", true);

	posRect.downResetX();
	posRect.setStart();


	// Filter Type
	
	GrLabel::addSmall(this, posRect.spannedRect(1, 2), "Type", GrAlignment::Center);
	posRect.down();
	
	GrPopUpButton *popUpButton = GrPopUpButton::add(this, posRect.spannedRect(1, 2), TAG_FILTER_TYPE);

	for (i32_t i = 0; i < GrSynthFilter::FILTER_TYPE_COUNT; i++) {
		GrSynthFilterTypeDescription *filterTypeDesciption = GrSynthFilter::getFilterTypeDesciption(i);
		if (filterTypeDesciption) {
			popUpButton->addItem(filterTypeDesciption->mName, filterTypeDesciption->mIndex);
		}
	}

	popUpButton->setAction(_action, this);
	
	posRect.rightResetY(2);
	
	
	// Pitch A
	
	uiAddKnob4(posRect, GrPosRect::MoveMode::Right, -1, TAG_PITCH_A, TAG_FREQ_A, "Pitch A", GrSynthFilter::getParamSetupData(GrSynthFilter::PARAM_PITCH_A), 0, _action);


	// Pitch B

	uiAddKnob4(posRect, GrPosRect::MoveMode::Right, -1, TAG_PITCH_B, TAG_FREQ_B, "Pitch B", GrSynthFilter::getParamSetupData(GrSynthFilter::PARAM_PITCH_B), 0, _action);


	// Keyboard Tracking
	
    uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_KEYB_TRACK_SWITCH, TAG_KEYB_TRACK, "Keyb Track", GrSynthFilter::getParamSetupData(GrSynthFilter::PARAM_KEY_TRACK), 0, _action);

	
	// Resonance

    uiAddKnob2(posRect, GrPosRect::MoveMode::None, TAG_RESONANCE_LABEL, TAG_RESONANCE_SWITCH, TAG_RESONANCE, "Resonance", GrSynthFilter::getParamSetupData(GrSynthFilter::PARAM_RESONANCE), 0, _action);

	// Range

	uiAddKnob1(posRect, GrPosRect::MoveMode::DownResetX, TAG_RANGE_LABEL, TAG_RANGE, "Range", GrSynthFilter::getParamSetupData(GrSynthFilter::PARAM_PITCH_RANGE), 0, _action);

	
	// Amount

    uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_AMOUNT, "Amount",  GrSynthFilter::getParamSetupData(GrSynthFilter::PARAM_AMOUNT), 0, _action);


	// Velocity

    uiAddKnob5(posRect, GrPosRect::MoveMode::Right, TAG_VELOCITY_LABEL, TAG_VELOCITY_INVERT, TAG_VELOCITY, "Velocity", "Invert", GrSynthFilter::getParamSetupData(GrSynthFilter::PARAM_VELOCITY), 0, _action);
	
	addVerticalSeparator(posRect, 4);
	

	// Mod1
	
    uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_MOD1_SWITCH, TAG_MOD1_AMOUNT, "Mod 1", GrSynthFilter::getParamSetupData(GrSynthFilter::PARAM_MOD_FREQ_1_AMOUNT), 0, _action);

	
	// Mod2

    uiAddKnob2(posRect, GrPosRect::MoveMode::DownResetX, -1, TAG_MOD2_SWITCH, TAG_MOD2_AMOUNT, "Mod 2", GrSynthFilter::getParamSetupData(GrSynthFilter::PARAM_MOD_FREQ_2_AMOUNT), 0, _action);


    //
    
    uiAddKnob2(posRect, GrPosRect::MoveMode::Right, TAG_FEEDBACK_LABEL, TAG_FEEDBACK_SWITCH, TAG_FEEDBACK, "Feedback", GrSynthFilter::getParamSetupData(GrSynthFilter::PARAM_FEEDBACK), 0, _action);

    GrLabel::addSmall(this, posRect, "Stages", GrAlignment::Center, TAG_STAGES_LABEL);
    posRect.down();
    
    popUpButton = GrPopUpButton::add(this, posRect, TAG_STAGES);
    popUpButton->addItem("2", 2);
    popUpButton->addItem("4", 4);
    popUpButton->addItem("6", 6);
    popUpButton->addItem("8", 8);
    popUpButton->addItem("10", 10);
    popUpButton->setAction(_action, this);
    posRect.up();
    posRect.right();

    
    autoSizeByComponents(UI_PADDING, UI_PADDING);
    
}



GrSynthFilterEditor::~GrSynthFilterEditor() noexcept {

}



void GrSynthFilterEditor::updateEditorView() noexcept {

	if (mModule) {

		GrSynthFilter *module = (GrSynthFilter *)mModule;

		setComponentValue(TAG_FILTER_TYPE, module->getFilterType());

		setComponentValue(TAG_PITCH_A, module->getPitchA());
		setComponentValue(TAG_PITCH_B, module->getPitchB());


		bool enabled = module->getKeybTrackSwitch();
		setComponentSelected(TAG_KEYB_TRACK_SWITCH, enabled);
		setComponentEnabled(TAG_KEYB_TRACK, enabled);
		setComponentValue(TAG_KEYB_TRACK, module->getKeybTrack());
		
		bool hasResonance = module->hasResonance();
		bool hasRange = module->hasFreqRange();
        bool hasFeedback = module->getFilterType() == GrSynthFilter::AllPass;


		setComponentVisibility(TAG_RESONANCE_LABEL, hasResonance);
		setComponentVisibility(TAG_RESONANCE_SWITCH, hasResonance);
		setComponentVisibility(TAG_RESONANCE, hasResonance);
		setComponentVisibility(TAG_RANGE_LABEL, hasRange);
		setComponentVisibility(TAG_RANGE, hasRange);

		if (hasResonance) {
			enabled = module->getResonanceSwitch();
			setComponentSelected(TAG_RESONANCE_SWITCH, enabled);
			setComponentEnabled(TAG_RESONANCE, enabled);
			setComponentValue(TAG_RESONANCE, module->getResonance());
		}
		else if (hasRange) {
			setComponentValue(TAG_RANGE, module->getPitchRange());
		}
		
		setComponentValue(TAG_AMOUNT, module->getAmount());
		setComponentValue(TAG_VELOCITY, module->getVelocity());
		setComponentSelected(TAG_VELOCITY_INVERT, module->getVelocityInvert());


		setComponentSelected(TAG_MOD1_SWITCH, module->getMod1Switch());
		setComponentEnabled(TAG_MOD1_AMOUNT, module->getMod1Switch());
		setComponentValue(TAG_MOD1_AMOUNT, module->getMod1Amount());

		setComponentSelected(TAG_MOD2_SWITCH, module->getMod2Switch());
		setComponentEnabled(TAG_MOD2_AMOUNT, module->getMod2Switch());
		setComponentValue(TAG_MOD2_AMOUNT, module->getMod2Amount());

        setComponentVisibility(TAG_FEEDBACK_LABEL, hasFeedback);
        setComponentVisibility(TAG_FEEDBACK_SWITCH, hasFeedback);
        setComponentVisibility(TAG_FEEDBACK, hasFeedback);
        setComponentVisibility(TAG_STAGES_LABEL, hasFeedback);
        setComponentVisibility(TAG_STAGES, hasFeedback);

        setComponentSelected(TAG_FEEDBACK_SWITCH, module->getFeedbackSwitch());
        setComponentValue(TAG_FEEDBACK, module->getFeedback());
        setComponentValue(TAG_STAGES, module->getStages());

        
		updateFreqATextField();
		updateFreqBTextField();
	}
}



void GrSynthFilterEditor::updateFreqATextField() noexcept {

	if (mModule) {
		GrSynthFilter *module = (GrSynthFilter *)mModule;
		setComponentValue(TAG_FREQ_A, GrFix(GrAudio::freqFromPitch(module->getPitchA().real32())));
	}
}



void GrSynthFilterEditor::updateFreqBTextField() noexcept {

	if (mModule) {
		GrSynthFilter *module = (GrSynthFilter *)mModule;
		setComponentValue(TAG_FREQ_B, GrFix(GrAudio::freqFromPitch(module->getPitchB().real32())));
	}
}



void GrSynthFilterEditor::setPitchAByFreq(r32_t freq) noexcept {

	if (mModule) {
		GrSynthFilter *module = (GrSynthFilter *)mModule;
		GrFix pitch = GrAudio::pitchFromFreq(freq);
		setComponentValue(TAG_PITCH_A, (GrFix)pitch);
		module->setPitchA(pitch);
		updateFreqATextField();
	}
}



void GrSynthFilterEditor::setPitchBByFreq(r32_t freq) noexcept {

	if (mModule) {
		GrSynthFilter *module = (GrSynthFilter *)mModule;
		GrFix pitch = GrAudio::pitchFromFreq(freq);
		module->setPitchB(pitch);
		setComponentValue(TAG_PITCH_B, (GrFix)pitch);
		updateFreqBTextField();
	}
}



void GrSynthFilterEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthFilterEditor *editor = (GrSynthFilterEditor *)infoPtr;
		GrSynthFilter *module = (GrSynthFilter *)editor->getModule();
		

		GrFix value = component->value();
		
		switch (tag) {
				
			case TAG_FILTER_TYPE:
				module->setFilterType((GrSynthFilter::FilterType)component->valueAsInt32());
				editor->updateEditorView();
				break;

			case TAG_RANGE:
				module->setPitchRange(value);
				break;

			case TAG_FREQ_A:
				editor->setPitchAByFreq(value.real32());
				break;

			case TAG_PITCH_A:
				module->setPitchA(value);
				editor->updateFreqATextField();
				break;

			case TAG_FREQ_B:
				editor->setPitchBByFreq(value.real32());
				break;
				
			case TAG_PITCH_B:
				module->setPitchB(value);
				editor->updateFreqBTextField();
				break;

			case TAG_KEYB_TRACK_SWITCH:
				module->setKeybTrackSwitch(component->isSelected());
				editor->updateEditorView();
				break;

			case TAG_KEYB_TRACK:
				module->setKeybTrack(value);
				break;
				
			case TAG_RESONANCE_SWITCH:
				module->setResonanceSwitch(component->isSelected());
				editor->updateEditorView();
				break;

			case TAG_RESONANCE:
				module->setResonance(value);
				break;

			case TAG_AMOUNT:
				module->setAmount(value);
				break;
				
			case TAG_VELOCITY:
				module->setVelocity(value);
				break;

			case TAG_VELOCITY_INVERT:
				module->setVelocityInvert(component->isSelected());
				break;
				
			case TAG_MOD1_SWITCH:
				module->setMod1Switch(component->isSelected());
				editor->updateEditorView();
				break;
				
			case TAG_MOD1_AMOUNT:
				module->setMod1Amount(value);
				break;

			case TAG_MOD2_SWITCH:
				module->setMod2Switch(component->isSelected());
				editor->updateEditorView();
				break;

			case TAG_MOD2_AMOUNT:
				module->setMod2Amount(value);
				break;
                
            case TAG_FEEDBACK_SWITCH:
                module->setFeedbackSwitch(component->isSelected());
                break;

            case TAG_FEEDBACK:
                module->setFeedback(value);
                break;

            case TAG_STAGES:
                module->setStages(component->valueAsInt32());
                break;
		}
	}
}


