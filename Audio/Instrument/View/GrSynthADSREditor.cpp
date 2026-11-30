//
//  GrSynthADSREditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 20.09.16.
//

#include "GrSynthADSREditor.h"

#include "GrPosRect.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"

#include "GrSynthModule.h"
#include "GrSynthADSR.h"



GrSynthADSREditor::GrSynthADSREditor() noexcept : GrSynthEditor() {

	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	
	addModuleTitle(posRect.spannedRect(1, 6), "ADSR Envelope", true);
	posRect.downResetX();


	posRect.setStart();

	
	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_DELAY_SWITCH, TAG_DELAY, "Delay", GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_DELAY), 0, _action);
	
	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_ATTACK, "Attack", GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_ATTACK), 0, _action);

	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_HOLD_SWITCH, TAG_HOLD, "Hold", GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_HOLD), 0, _action);

	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_DECAY, "Decay", GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_DECAY), 0, _action);

	uiAddKnob2(posRect, GrPosRect::MoveMode::Right, -1, TAG_SUSTAIN_SWITCH, TAG_SUSTAIN_LEVEL, "Sustain", GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_SUSTAIN_LEVEL), 0, _action);

	uiAddKnob2(posRect, GrPosRect::MoveMode::DownResetXRestart, -1, TAG_RELEASE_SWITCH, TAG_RELEASE, "Release", GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_RELEASE), 0, _action);


	uiAddLabel(posRect, GrPosRect::MoveMode::DownResetXRestart, 6, "+ Seconds");
	
	GrSynthEditor::uiAddKnob0(posRect, GrPosRect::MoveMode::Right, TAG_DELAY_SECONDS, 0, GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_DELAY_SECONDS), _action);

	GrSynthEditor::uiAddKnob0(posRect, GrPosRect::MoveMode::Right, TAG_ATTACK_SECONDS, 0, GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_ATTACK_SECONDS), _action);

	GrSynthEditor::uiAddKnob0(posRect, GrPosRect::MoveMode::Right, TAG_HOLD_SECONDS, 0, GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_HOLD_SECONDS), _action);

	GrSynthEditor::uiAddKnob0(posRect, GrPosRect::MoveMode::Right, TAG_DECAY_SECONDS, 0, GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_DECAY_SECONDS), _action);

	posRect.right();

	GrSynthEditor::uiAddKnob0(posRect, GrPosRect::MoveMode::DownResetXRestart, TAG_RELEASE_SECONDS, 0, GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_RELEASE_SECONDS), _action);

	
	uiAddLabel(posRect, GrPosRect::MoveMode::Right, 2, "Options");
	uiAddLabel(posRect, GrPosRect::MoveMode::Right, 1, "Fade In");
	uiAddLabel(posRect, GrPosRect::MoveMode::Right, 1, "Fade Out");
	uiAddLabel(posRect, GrPosRect::MoveMode::DownResetXRestart, 1, "Attack Exp");

	addCheckButton(posRect, GrPosRect::MoveMode::Right, TAG_ONE_SHOT, "One Shot", _action);
	addCheckButton(posRect, GrPosRect::MoveMode::Right, TAG_AUTO_LENGTH, "Auto Len", _action);

	
	GrSynthEditor::uiAddNumberField(posRect, GrPosRect::MoveMode::Right, 1, TAG_FADE_IN, GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_FADE_IN), _action);

	GrSynthEditor::uiAddNumberField(posRect, GrPosRect::MoveMode::Right, 1, TAG_FADE_OUT, GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_FADE_OUT), _action);

	GrSynthEditor::uiAddNumberField(posRect, GrPosRect::MoveMode::Right, 1, TAG_ATTACK_EXPONENT, GrSynthADSR::getParamSetupData(GrSynthADSR::PARAM_ATTACK_EXPONENT), _action);

	addCheckButton(posRect, GrPosRect::MoveMode::Right, TAG_ATTACK_CONVEX, "Convex", _action);

	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthADSREditor::~GrSynthADSREditor() noexcept {

}



void GrSynthADSREditor::updateEditorView() noexcept {
	
	if (mModule) {

		GrSynthADSR *module = (GrSynthADSR *)mModule;

		setComponentSelected(TAG_DELAY_SWITCH, module->getDelaySwitch());
		setComponentEnabled(TAG_DELAY, module->getDelaySwitch());
		setComponentEnabled(TAG_DELAY_SECONDS, module->getDelaySwitch());
		setComponentValue(TAG_DELAY, module->getDelay());

		setComponentValue(TAG_ATTACK, module->getAttack());

		setComponentSelected(TAG_HOLD_SWITCH, module->getHoldSwitch());
		setComponentEnabled(TAG_HOLD, module->getHoldSwitch());
		setComponentEnabled(TAG_HOLD_SECONDS, module->getHoldSwitch());
		setComponentValue(TAG_HOLD, module->getHold());

		setComponentValue(TAG_DECAY, module->getDecay());

		bool enabled = !(module->getOneShot() | module->getAutoLength());
		setComponentSelected(TAG_SUSTAIN_SWITCH, module->getSustainSwitch());
		setComponentEnabled(TAG_SUSTAIN_SWITCH, enabled);
		setComponentEnabled(TAG_SUSTAIN_LEVEL, module->getSustainSwitch() && enabled);
		setComponentValue(TAG_SUSTAIN_LEVEL, module->getSustainLevel());

		setComponentSelected(TAG_RELEASE_SWITCH, module->getReleaseSwitch());
		setComponentEnabled(TAG_RELEASE_SWITCH, enabled);
		setComponentEnabled(TAG_RELEASE, module->getReleaseSwitch() && enabled);
		setComponentValue(TAG_RELEASE, module->getRelease());

		setComponentValue(TAG_DELAY_SECONDS, module->getDelaySeconds());
		setComponentValue(TAG_ATTACK_SECONDS, module->getAttackSeconds());
		setComponentValue(TAG_HOLD_SECONDS, module->getHoldSeconds());
		setComponentValue(TAG_DECAY_SECONDS, module->getDecaySeconds());
		setComponentValue(TAG_RELEASE_SECONDS, module->getReleaseSeconds());
		setComponentEnabled(TAG_RELEASE_SECONDS, module->getReleaseSwitch() && enabled);

		setComponentSelected(TAG_ONE_SHOT, module->getOneShot());
		setComponentSelected(TAG_AUTO_LENGTH, module->getAutoLength());

		setComponentValue(TAG_FADE_IN, module->getFadeIn());
		setComponentValue(TAG_FADE_OUT, module->getFadeOut());

		setComponentValue(TAG_ATTACK_EXPONENT, module->getAttackExponent());
		setComponentSelected(TAG_ATTACK_CONVEX, module->getAttackConvex());
	}
}



void GrSynthADSREditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthADSREditor *editor = (GrSynthADSREditor *)infoPtr;
		GrSynthADSR *module = (GrSynthADSR *)editor->getModule();
		
		GrFix value = component->value();
		bool selected = component->isSelected();
		bool mustUpdateEditor = false;

		switch (tag) {
			case TAG_ATTACK: module->setAttack(value); break;
			case TAG_ATTACK_SECONDS: module->setAttackSeconds(value); break;
			case TAG_DELAY_SWITCH: module->setDelaySwitch(selected); mustUpdateEditor = true; break;
			case TAG_DELAY: module->setDelay(value); break;
			case TAG_DELAY_SECONDS: module->setDelaySeconds(value); break;
			case TAG_HOLD_SWITCH: module->setHoldSwitch(selected); mustUpdateEditor = true; break;
			case TAG_HOLD: module->setHold(value); break;
			case TAG_HOLD_SECONDS: module->setHoldSeconds(value); break;
			case TAG_DECAY: module->setDecay(value); break;
			case TAG_DECAY_SECONDS: module->setDecaySeconds(value); break;
			case TAG_SUSTAIN_SWITCH: module->setSustainSwitch(selected); mustUpdateEditor = true; break;
			case TAG_SUSTAIN_LEVEL: module->setSustainLevel(value); break;
			case TAG_RELEASE_SWITCH: module->setReleaseSwitch(selected); mustUpdateEditor = true; break;
			case TAG_RELEASE: module->setRelease(value); break;
			case TAG_RELEASE_SECONDS: module->setReleaseSeconds(value); break;
			case TAG_FADE_IN: module->setFadeIn(value); break;
			case TAG_FADE_OUT: module->setFadeOut(value); break;
			case TAG_ONE_SHOT: module->setOneShot(selected); mustUpdateEditor = true; break;
			case TAG_AUTO_LENGTH: module->setAutoLength(selected); mustUpdateEditor = true; break;
			case TAG_ATTACK_EXPONENT: module->setAttackExponent(value); break;
			case TAG_ATTACK_CONVEX: module->setAttackConvex(selected); break;
		}
		
		if (mustUpdateEditor)
			editor->updateEditorView();
	}
}

