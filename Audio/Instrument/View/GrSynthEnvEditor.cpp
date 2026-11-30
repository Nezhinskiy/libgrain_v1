//
//  GrSynthEnvEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.09.16.
//

#include "GrSynthEnvEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"
#include "GrBezierValueCurveView.h"

#include "GrSynthModule.h"
#include "GrSynthEnv.h"



GrSynthEnvEditor::GrSynthEnvEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	

	addModuleTitle(posRect.spannedRect(1, 6), "Envelope", true);
	posRect.downResetX();

	
	// Curve

	mValueCurveView = GrBezierValueCurveView::add(this, posRect.spannedRect(5, 6), TAG_CURVE);
	mValueCurveView->setAction(_action, this);
	
	posRect.downResetX(5);
	posRect.setStart();


	//
	
	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_ATTACK, "Attack", GrSynthEnv::getParamSetupData(GrSynthEnv::PARAM_ATTACK), 0, _action);

	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_DECAY, "Decay", GrSynthEnv::getParamSetupData(GrSynthEnv::PARAM_DECAY), 0, _action);

	uiAddKnob1(posRect, GrPosRect::MoveMode::DownResetXRestart, -1, TAG_RELEASE, "Release", GrSynthEnv::getParamSetupData(GrSynthEnv::PARAM_RELEASE), 0, _action);

	uiAddLabel(posRect, GrPosRect::MoveMode::DownResetXRestart, 3, "+ Seconds");
	
	GrSynthEditor::uiAddKnob0(posRect, GrPosRect::MoveMode::Right, TAG_ATTACK_SECONDS, 0, GrSynthEnv::getParamSetupData(GrSynthEnv::PARAM_ATTACK_SECONDS), _action);

	GrSynthEditor::uiAddKnob0(posRect, GrPosRect::MoveMode::Right, TAG_DECAY_SECONDS, 0, GrSynthEnv::getParamSetupData(GrSynthEnv::PARAM_DECAY_SECONDS), _action);

	GrSynthEditor::uiAddKnob0(posRect, GrPosRect::MoveMode::DownResetXRestart, TAG_RELEASE_SECONDS, 0, GrSynthEnv::getParamSetupData(GrSynthEnv::PARAM_RELEASE_SECONDS), _action);


	uiAddLabel(posRect, GrPosRect::MoveMode::DownResetXRestart, 3, "Options");

	addCheckButton(posRect, GrPosRect::MoveMode::Right, TAG_ONE_SHOT, "One Shot", _action);


	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthEnvEditor::~GrSynthEnvEditor() noexcept {

}



void GrSynthEnvEditor::updateEditorView() noexcept {
	
	if (mModule) {

		mValueCurveView->setUiColor(Gr::UI_COLOR_EDITOR_COLOR1, mModule->color());
		
		GrSynthEnv *module = (GrSynthEnv *)mModule;
		GrBezierValueCurve *curve = module->getBezierValueCurve();

		mCurveModificationCount = curve->modificationCount();
		
		mValueCurveView->setBezierValueCurve(curve);
		mValueCurveView->setRange(module->getCurveViewportRange());
		
		setComponentValue(TAG_ATTACK, module->getAttack());
		setComponentValue(TAG_ATTACK_SECONDS, module->getAttackSeconds());
		setComponentValue(TAG_DECAY, module->getDecay());
		setComponentValue(TAG_DECAY_SECONDS, module->getDecaySeconds());
		setComponentValue(TAG_RELEASE, module->getRelease());
		setComponentValue(TAG_RELEASE_SECONDS, module->getReleaseSeconds());
		setComponentSelected(TAG_ONE_SHOT, module->getOneShot());
	}
}



void GrSynthEnvEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthEnvEditor *editor = (GrSynthEnvEditor *)infoPtr;
		GrSynthEnv *module = (GrSynthEnv *)editor->getModule();
		bool mustUpdateEditor = false;

		GrFix value = component->value();
		bool selected = component->isSelected();

		switch (tag) {
				
			case TAG_CURVE:
				{
					if (component->actionChangedState()) {
						module->instrumentChanged();
					}
					else if (component->actionChangedViewport()) {
						module->setCurveViewportRange(editor->mValueCurveView->getRange());
					}
				}
				break;

			case TAG_ATTACK: module->setAttack(value); break;
			case TAG_ATTACK_SECONDS: module->setAttackSeconds(value); break;
			case TAG_DECAY: module->setDecay(value); break;
			case TAG_DECAY_SECONDS: module->setDecaySeconds(value); break;
			case TAG_RELEASE: module->setRelease(value); break;
			case TAG_RELEASE_SECONDS: module->setReleaseSeconds(value); break;
			case TAG_ONE_SHOT: module->setOneShot(selected); mustUpdateEditor = true; break;
		}

		if (mustUpdateEditor)
			editor->updateEditorView();
	}
}


