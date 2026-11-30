//
//  GrSynthWireEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 07.05.17.
//

#include "GrSynthWireEditor.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"
#include "GrPopUpButton.h"
#include "GrToggle.h"
#include "GrSynthWire.h"



GrSynthWireEditor::GrSynthWireEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	

	addModuleTitle(posRect.spannedRect(1, 6), "Wire", true);
	posRect.downResetX();

	
	posRect.setStart();

	
	// Scale
	
	posRect.setHeight(UI_ROW_HEIGHT);
	GrLabel::addSmall(this, posRect, "Scale", GrAlignment::Center);
	posRect.down();

	posRect.setHeight(UI_KNOB_HEIGHT);
	mKnobs[KNOB_SCALE] = GrKnob::add(this, posRect, -200, 200, 0, 100, 1, 10, 0, _action, TAG_SCALE, this);
	posRect.down();

	posRect.rightResetY();


	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthWireEditor::~GrSynthWireEditor() noexcept {

}



void GrSynthWireEditor::updateEditorView() noexcept {
	
	if (mWire) {

//		mKnobs[KNOB_SCALE]->setRealValue(mWire->getScale() * 100.0f);
	}
}



void GrSynthWireEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthWireEditor *editor = (GrSynthWireEditor *)infoPtr;
		GrSynthWire *wire = editor->getWire();
		
		if (wire) {
	
			switch (tag) {

				case TAG_SCALE:
//					wire->setScale(value / 100.0f);
					break;
			}
		}
	}
}


