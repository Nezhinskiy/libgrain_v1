//
//  GrSynthTextEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 04.01.2023
//

#include "GrSynthTextEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"

#include "GrSynthModule.h"
#include "GrSynthText.h"



GrSynthTextEditor::GrSynthTextEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	
	addModuleTitle(posRect.spannedRect(1, 6), "Text", true);
	posRect.downResetX();
	posRect.setStart();
	
	
	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthTextEditor::~GrSynthTextEditor() noexcept {

}



void GrSynthTextEditor::updateEditorView() noexcept {
	
	if (mModule) {

        GrSynthText *module = (GrSynthText *)mModule;
	}
}



void GrSynthTextEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
        GrSynthTextEditor *editor = (GrSynthTextEditor *)infoPtr;
        GrSynthText *module = (GrSynthText *)editor->getModule();
		
		GrFix value = component->value();
		
		bool mustUpdateEditor = false;
		bool mustUpdateInstrumentView = false;
		
		
		switch (tag) {
		}
		
		if (mustUpdateEditor)
			editor->updateEditorView();
	
		if (mustUpdateInstrumentView)
			editor->instrumentViewNeedsDisplay();
	}
}


