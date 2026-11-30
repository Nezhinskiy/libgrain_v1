//
//  GrSynthFFTFilterEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 30.10.16.
//

#include "GrSynthFFTFilterEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"
#include "GrSeparator.h"
#include "GrBezierValueCurveView.h"

#include "GrSynthModule.h"
#include "GrSynthFFTFilter.h"



GrSynthFFTFilterEditor::GrSynthFFTFilterEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	

	addModuleTitle(posRect.spannedRect(1, 6), "FFT Filter", true);
	posRect.downResetX();

	
	posRect.setHeight(164);
	mValueCurveView = GrBezierValueCurveView::add(this, posRect.spannedRect(1, 6), TAG_CURVE);
	mValueCurveView->setAction(_action, this);
	mValueCurveView->setRange(-0.1f, 1.1f, -0.1f, 2.1f);
	mValueCurveView->setShowKeyboard(true);
	
	
	posRect.downResetX();
	posRect.setStart();
	
	
	// Base pitch
	
	posRect.setHeight(UI_ROW_HEIGHT);
	GrLabel::addSmall(this, posRect, "Base Pitch", GrAlignment::Center);
	posRect.down();
	
	posRect.setHeight(UI_KNOB_HEIGHT);
	mKnobs[KNOB_BASE_PITCH] = GrKnob::add(this, posRect, 1, 127, 0, 48, 1, 12, 2, _action, TAG_BASE_PITCH, this);
	mKnobs[KNOB_BASE_PITCH]->setDisplayPrecision(1);
	
	posRect.down();

	posRect.setHeight(UI_ROW_HEIGHT);
	mTextFields[TEXTFIELD_BASE_PITCH] = GrTextField::add(this, posRect);
	mKnobs[KNOB_BASE_PITCH]->setTextField(mTextFields[TEXTFIELD_BASE_PITCH]);
	
	posRect.rightResetY();
	

	// Tracking
	
	posRect.setHeight(UI_ROW_HEIGHT);
	GrLabel::addSmall(this, posRect, "Tracking", GrAlignment::Center);
	posRect.down();
	
	posRect.setHeight(UI_KNOB_HEIGHT);
	mKnobs[KNOB_TRACKING] = GrKnob::add(this, posRect, -200, 200, 0, 0, 1, 10, 1, _action, TAG_TRACKING, this);
//	mKnobs[KNOB_TRACKING]->setDisplayPrecision(1);
	
	posRect.down();
	
	posRect.setHeight(UI_ROW_HEIGHT);
	mTextFields[TEXTFIELD_TRACKING] = GrTextField::add(this, posRect);
	mKnobs[KNOB_TRACKING]->setTextField(mTextFields[TEXTFIELD_TRACKING]);
	
	posRect.rightResetY();
	
	GrSeparator::add(this, GrRectd(posRect.mX - 3, posRect.mY, 2, 108));

	
	// Shift modulation
	
	posRect.setHeight(UI_ROW_HEIGHT);
	GrLabel::addSmall(this, posRect, "Shift Mod", GrAlignment::Center);
	posRect.down();
	
	posRect.setHeight(UI_KNOB_HEIGHT);
	mKnobs[KNOB_SHIFT_MOD] = GrKnob::add(this, posRect, -200, 200, 0, 0, 1, 10, 1, _action, TAG_SHIFT_MOD, this);
	
	posRect.down();
	
	posRect.setHeight(UI_ROW_HEIGHT);
	mTextFields[TEXTFIELD_SHIFT_MOD] = GrTextField::add(this, posRect);
	mKnobs[KNOB_SHIFT_MOD]->setTextField(mTextFields[TEXTFIELD_SHIFT_MOD]);
	
	posRect.rightResetY();


	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthFFTFilterEditor::~GrSynthFFTFilterEditor() noexcept {

}



void GrSynthFFTFilterEditor::updateEditorView() noexcept {
	
	if (mModule) {

		mValueCurveView->setUiColor(Gr::UI_COLOR_EDITOR_COLOR1, mModule->color());

		GrSynthFFTFilter *module = (GrSynthFFTFilter *)mModule;

		mValueCurveView->setBezierValueCurve(module->getBezierValueCurve());
		mValueCurveView->setRange(module->getCurveViewportRange());

		mKnobs[KNOB_BASE_PITCH]->setValue(module->getBasePitch());
		mKnobs[KNOB_TRACKING]->setValue(module->getTracking());
		mKnobs[KNOB_SHIFT_MOD]->setValue(module->getShiftMod());
	}
}



void GrSynthFFTFilterEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthFFTFilterEditor *editor = (GrSynthFFTFilterEditor *)infoPtr;
		GrSynthFFTFilter *module = (GrSynthFFTFilter *)editor->getModule();
		
		GrFix value = component->value();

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
				
			case TAG_BASE_PITCH:
				module->setBasePitch(value);
				break;

			case TAG_TRACKING:
				module->setTracking(value);
				break;

			case TAG_SHIFT_MOD:
				module->setShifthMod(value);
				break;
		}
	}
}


