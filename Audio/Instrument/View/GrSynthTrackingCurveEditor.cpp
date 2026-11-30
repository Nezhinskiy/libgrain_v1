//
//  GrSynthTrackingCurveEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 30.10.16.
//

#include "GrSynthTrackingCurveEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"
#include "GrBezierValueCurveView.h"

#include "GrSynthModule.h"
#include "GrSynthTrackingCurve.h"



GrSynthTrackingCurveEditor::GrSynthTrackingCurveEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	

	addModuleTitle(posRect.spannedRect(1, 6), "Tracking Curve", true);
	posRect.downResetX();

	
	posRect.setHeight(164);
	mValueCurveView = GrBezierValueCurveView::add(this, posRect.spannedRect(1, 6), TAG_CURVE);
	mValueCurveView->setAction(_action, this);
	mValueCurveView->setRange(-0.1f, 1.1f, -0.1f, 2.1f);
	mValueCurveView->setShowKeyboard(true);

	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthTrackingCurveEditor::~GrSynthTrackingCurveEditor() noexcept {

}



void GrSynthTrackingCurveEditor::updateEditorView() noexcept {
	
	if (mModule) {

		mValueCurveView->setUiColor(Gr::UI_COLOR_EDITOR_COLOR1, mModule->color());

		GrSynthTrackingCurve *module = (GrSynthTrackingCurve *)mModule;
		mValueCurveView->setBezierValueCurve(module->getBezierValueCurve());
		mValueCurveView->setRange(module->getCurveViewportRange());
	}
}



void GrSynthTrackingCurveEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthTrackingCurveEditor *editor = (GrSynthTrackingCurveEditor *)infoPtr;
		GrSynthTrackingCurve *module = (GrSynthTrackingCurve *)editor->getModule();
		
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
				
		}
	}
}


