//
//  GrSynthConnectorEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 09.05.17.
//

#include "GrSynthConnectorEditor.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"
#include "GrPopUpButton.h"
#include "GrToggle.h"
#include "GrSynthModule.h"



GrSynthConnectorEditor::GrSynthConnectorEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	

	addModuleTitle(posRect.spannedRect(1, 6), "Connector", true);
	posRect.downResetX();

	
	posRect.setStart();

	
	// Scale
	
	posRect.setHeight(UI_ROW_HEIGHT);
	GrLabel::addSmall(this, posRect, "Low", GrAlignment::Center);
	posRect.down();

	posRect.setHeight(UI_KNOB_HEIGHT);
	mKnobs[KNOB_LOW] = GrKnob::add(this, posRect, -500, 500, 0, 0, 1, 10, 2, _action, TAG_LOW, this);
	mKnobs[KNOB_LOW]->setDisplayPrecision(0);
	posRect.down();

	posRect.setHeight(UI_ROW_HEIGHT);
	mTextFields[TEXTFIELD_LOW] = GrTextField::add(this, posRect);
	mKnobs[KNOB_LOW]->setTextField(mTextFields[TEXTFIELD_LOW]);
	posRect.down();
	
	r32_t y = posRect.mY;

	posRect.rightResetY();

	
	// Offset
	
	posRect.setHeight(UI_ROW_HEIGHT);
	GrLabel::addSmall(this, posRect, "High", GrAlignment::Center);
	posRect.down();
	
	posRect.setHeight(UI_KNOB_HEIGHT);
	mKnobs[KNOB_HIGH] = GrKnob::add(this, posRect, -500, 500, 0, 100, 1, 10, 2, _action, TAG_HIGH, this);
	mKnobs[KNOB_HIGH]->setDisplayPrecision(0);
	posRect.down();
	
	posRect.setHeight(UI_ROW_HEIGHT);
	mTextFields[TEXTFIELD_HIGH] = GrTextField::add(this, posRect);
	mKnobs[KNOB_HIGH]->setTextField(mTextFields[TEXTFIELD_HIGH]);
	posRect.down();

	posRect.rightResetY(2);
	
	
	// Modulation
	
	posRect.setHeight(UI_ROW_HEIGHT);
	GrLabel::addSmall(this, posRect, "Modulation", GrAlignment::Center);
	posRect.down();
	
	posRect.setHeight(UI_KNOB_HEIGHT);
	mKnobs[KNOB_MOD_INTENSITY] = GrKnob::add(this, posRect, 0, 100, 0, 100, 0.1, 1, 2, _action, TAG_MOD_INTENSITY, this);
	mKnobs[KNOB_MOD_INTENSITY]->setDisplayPrecision(0);
	posRect.down();
	
	posRect.setHeight(UI_ROW_HEIGHT);
	mTextFields[TEXTFIELD_MOD_INTENSITY] = GrTextField::add(this, posRect);
	mKnobs[KNOB_MOD_INTENSITY]->setTextField(mTextFields[TEXTFIELD_MOD_INTENSITY]);
	posRect.down();
	
	posRect.rightResetY();

	
	// Modulation Options
	
	posRect.setHeight(UI_ROW_HEIGHT);
	GrLabel::addSmall(this, posRect.spannedRect(1, 2), "Modulation Source", GrAlignment::Center);
	posRect.down();
	
	mPopUpButtons[POPUP_MOD_SOURCE] = GrPopUpButton::add(this, posRect.spannedRect(1, 2), TAG_MOD_SOURCE);
	mPopUpButtons[POPUP_MOD_SOURCE]->addItem("Velocity", (i32_t)GrSynthConnector::ModSource::Velocity);
	mPopUpButtons[POPUP_MOD_SOURCE]->addItem("Note A", (i32_t)GrSynthConnector::ModSource::NoteA);
	mPopUpButtons[POPUP_MOD_SOURCE]->addItem("Note B", (i32_t)GrSynthConnector::ModSource::NoteB);
	mPopUpButtons[POPUP_MOD_SOURCE]->addItem("Note C", (i32_t)GrSynthConnector::ModSource::NoteC);
	mPopUpButtons[POPUP_MOD_SOURCE]->addItem("Note D", (i32_t)GrSynthConnector::ModSource::NoteD);
	mPopUpButtons[POPUP_MOD_SOURCE]->addItem("Random", (i32_t)GrSynthConnector::ModSource::Random);
	mPopUpButtons[POPUP_MOD_SOURCE]->setAction(_action, this);
	
	posRect.down();
	
	mCheckBoxes[CHECKBOX_INVERT] = addCheckButton(posRect, GrPosRect::MoveMode::Right, TAG_MOD_INVERT, "Invert", _action);
	
	mCheckBoxes[CHECKBOX_STATIC_VALUE] = addCheckButton(posRect, GrPosRect::MoveMode::Right, TAG_STATIC_VALUE, "Static", _action);
	
	
	posRect.resetX();
	posRect.mY = y;
	posRect.setStart();

	posRect.setHeight(UI_ROW_HEIGHT);
	GrLabel::addSmall(this, posRect, "Bit Depth", GrAlignment::Center);
	posRect.down();
	
	posRect.setHeight(UI_KNOB_HEIGHT);
	mKnobs[KNOB_BIT_DEPTH] = GrKnob::add(this, posRect, 1, 32, 1, 32, 1, 1, 0, _action, TAG_BIT_DEPTH, this);
	posRect.down();
	
	posRect.rightResetY();

	posRect.setHeight(UI_ROW_HEIGHT);
	GrLabel::addSmall(this, posRect, "Sample Step", GrAlignment::Center);
	posRect.down();
	
	posRect.setHeight(UI_KNOB_HEIGHT);
	mKnobs[KNOB_SAMPLE_STEP] = GrKnob::add(this, posRect, 1, 64, 1, 1, 1, 1, 0, _action, TAG_SAMPLE_STEP, this);
	posRect.down();


	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthConnectorEditor::~GrSynthConnectorEditor() noexcept {

}



void GrSynthConnectorEditor::updateEditorView() noexcept {
	
	if (mModuleConnector) {
        if (GrParamGroup *pg = mModuleConnector->_mParamGroup) {
            mKnobs[KNOB_LOW]->setValue(pg->fixValue(GrSynthConnector::PARAM_LOW));
            mKnobs[KNOB_HIGH]->setValue(pg->fixValue(GrSynthConnector::PARAM_HIGH));
            mKnobs[KNOB_MOD_INTENSITY]->setValue(pg->fixValue(GrSynthConnector::PARAM_MODULATION));
            mPopUpButtons[POPUP_MOD_SOURCE]->setValueInt(pg->intValue(GrSynthConnector::PARAM_MODULATION));
            mCheckBoxes[CHECKBOX_INVERT]->setSelected(pg->boolValue(GrSynthConnector::PARAM_MODULATION_INVERT));
            mCheckBoxes[CHECKBOX_STATIC_VALUE]->setSelected(pg->intValue(GrSynthConnector::PARAM_STATIC_MODE));
            mKnobs[KNOB_BIT_DEPTH]->setValue(pg->intValue(GrSynthConnector::PARAM_BIT_DEPTH));
            mKnobs[KNOB_SAMPLE_STEP]->setValue(pg->intValue(GrSynthConnector::PARAM_SAMPLE_STEP));
        }
	}
}



void GrSynthConnectorEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthConnectorEditor *editor = (GrSynthConnectorEditor *)infoPtr;
		GrSynthConnector *connector = editor->getModuleConnector();
		
		if (connector) {
	
			GrFix value = component->value();
		
			switch (tag) {

				case TAG_LOW:
					connector->setLow(value);
					break;

				case TAG_HIGH:
					connector->setHigh(value);
					break;

				case TAG_MOD_INTENSITY:
					connector->setModIntensity(value);
					break;
					
				case TAG_MOD_SOURCE:
					connector->setModSource((GrSynthConnector::ModSource)component->valueAsInt32());
					break;
					
				case TAG_MOD_INVERT:
					connector->setModInverted(component->isSelected());
					break;

				case TAG_STATIC_VALUE:
					connector->setStaticValueMode(component->isSelected());
					break;

				case TAG_BIT_DEPTH:
					connector->setBitDepth(value);
					break;
					
				case TAG_SAMPLE_STEP:
					connector->setSampleStep(value);
					break;
			}
		}
	}
}


