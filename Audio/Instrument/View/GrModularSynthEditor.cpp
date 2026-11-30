//
//  GrModularSynthEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 25.08.17.
//

#include "GrModularSynthEditor.h"

#include "Gr.h"
#include "GrApp.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"
#include "GrPopUpButton.h"
#include "GrToggle.h"

#include "GrModularSynth.h"



GrModularSynthEditor::GrModularSynthEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);

	addModuleTitle(posRect.spannedRect(1, 6), "Modular Synthesizer", true);
	posRect.downResetX();

	
	posRect.setStart();

	
	// Name
	
	posRect.setHeight(32);

	GrLabel::addSmall(this, posRect, "Name", GrAlignment::Left);
	posRect.right();

	mTextFields[TEXTFIELD_NAME] = GrTextField::add(this, posRect.columnSpannedRect(5), nullptr, _action, TAG_NAME, this);
	mTextFields[TEXTFIELD_NAME]->setFont(GrApp::titleUiFont());
	

	posRect.downResetX();

	posRect.setHeight(UI_ROW_HEIGHT);
	GrLabel::addSmall(this, posRect, "Polyphony", GrAlignment::Left);
	posRect.right();

	GrPopUpButton *popUpButton = mPopUpButtons[POPUP_POLY_MODE] = GrPopUpButton::add(this, posRect.spannedRect(1, 2), TAG_POLY_MODE);
	
	popUpButton->addItem("Full", GrAudioInstrument::PolyMode::Full);
	popUpButton->addItem("Piano", GrAudioInstrument::PolyMode::Piano);
	popUpButton->addItem("MonoLast", GrAudioInstrument::PolyMode::MonoLast);
	
	popUpButton->setAction(_action, this);
	
	
	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrModularSynthEditor::~GrModularSynthEditor() noexcept {

}



void GrModularSynthEditor::updateEditorView() noexcept {
	
	if (mSynth) {
		mTextFields[TEXTFIELD_NAME]->setText(mSynth->name());
		mPopUpButtons[POPUP_POLY_MODE]->setValueInt(mSynth->getPolyMode());
	}
}



void GrModularSynthEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrModularSynthEditor *editor = (GrModularSynthEditor *)infoPtr;
		GrModularSynth *synth = editor->getSynth();
		
		if (synth) {
	
			switch (tag) {

				case TAG_NAME:
					synth->setName(component->textUtf8());
					break;
					
				case TAG_POLY_MODE:
					synth->setPolyMode((GrAudioInstrument::PolyMode)component->valueAsInt32());
					break;
			}
		}
	}
}


