//
//  GrSynthEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 22.09.16.
//

#include "GrSynthEditor.h"
#include "GrLabel.h"
#include "GrTextField.h"
#include "GrKnob.h"
#include "GrStateSymbolButton.h"
#include "GrSeparator.h"

#include "GrModularSynth.h"
#include "GrSynthModule.h"
#include "GrSynthWire.h"



GrSynthEditorSettingsPopover *GrSynthEditor::gSettingsPopover = nullptr;



/*
 *
 *	GrSynthEditorSettingsPopover
 *
 ********************************************************************************/



GrSynthEditorSettingsPopover::GrSynthEditorSettingsPopover() noexcept {
	
	// TODO:!!!!!
	
	GrView *view = new GrView(GrRectd(0, 0, 200, 100));
	view->setUiColor(Gr::UI_COLOR_VIEW, 1, 1, 0);
//	view->initUiColors();	// TODO: ... ???
	view->setUiColor(Gr::UI_COLOR_VIEW, 0.9f);
	mNameField = GrTextField::add(view, GrRectd(6, 6, 200 - 2 * 6, 22));
	GrButton *button = GrButton::add(view, GrRectd(200 - 100 - 6, 6 + 22 + 6, 100, 22), "OK");
	if (button)
		button->setAction(__closeAction, this);
	
	setView(view);
}



void GrSynthEditorSettingsPopover::showRelativeToComponent(GrComponent *component, GrSynthModule *module) noexcept {

	mModule = module;
	if (module) {
		mNameField->setText(module->name());
		GrPopover::showRelativeToComponent(component);
	}
}



void GrSynthEditorSettingsPopover::__closeAction(GrComponent *component, i32_t tag, void *infoPtr) noexcept {
	
	GrSynthEditorSettingsPopover *popover = (GrSynthEditorSettingsPopover *)infoPtr;
	if (popover) {

		GrSynthModule *module = popover->getModule();
		module->setName(popover->getName());
		
		popover->close();
	}
}



/*
 *
 *	GrSynthEditor
 *
 ********************************************************************************/



void GrSynthEditor::setSynth(GrModularSynth *synth) noexcept {

	mSynth = synth;
	
	updateEditorView();

	
	// Set colors of all UI components

	GrRGB color(0, 0, 0);

	setTitleColor(color);
	setUiColor(Gr::UI_COLOR_INDICATOR, color);
	setUiColor(Gr::UI_COLOR_BG_SELECTED, color);
	setUiColor(Gr::UI_COLOR_WAVE, color);
	
	GrRGB bgColor = uiColor(Gr::UI_COLOR_BG);
	color.setBlend(bgColor, 0.2f);
	setUiColor(Gr::UI_COLOR_BG_SELECTED_HIGHLIGHTED, color);
}



void GrSynthEditor::setModule(GrSynthModule *module) noexcept {

	if (!gSettingsPopover) {
		gSettingsPopover = new GrSynthEditorSettingsPopover();
	}


	mModule = module;


	updateEditorView();
	_updateBaseEditorView();


	// Set colors of all UI components
	
	GrRGB color = module->color();

	setTitleColor(color);
	setUiColor(Gr::UI_COLOR_INDICATOR, color);
	setUiColor(Gr::UI_COLOR_BG_SELECTED, color);
	setUiColor(Gr::UI_COLOR_WAVE, color);
	
	GrRGB bgColor = uiColor(Gr::UI_COLOR_BG);
	color.setBlend(bgColor, 0.2f);
	setUiColor(Gr::UI_COLOR_BG_SELECTED_HIGHLIGHTED, color);
}



void GrSynthEditor::setModuleConnector(GrSynthConnector *connector) noexcept {
	
	mModuleConnector = connector;
	
	updateEditorView();
	_updateBaseEditorView();


	// Set colors of all UI components
	
	GrRGB color(0.5f);
	
	GrSynthModule *module = nullptr;
	if (connector)
		module = connector->ownerModule();
	if (module)
		color = module->color();
	
	setTitleColor(color);
	setUiColor(Gr::UI_COLOR_INDICATOR, color);
	setUiColor(Gr::UI_COLOR_BG_SELECTED, color);
	
	GrRGB bgColor = uiColor(Gr::UI_COLOR_BG);
	color.setBlend(bgColor, 0.2f);
	setUiColor(Gr::UI_COLOR_BG_SELECTED_HIGHLIGHTED, color);
}



void GrSynthEditor::setWire(GrSynthWire *wire) noexcept {
	
	mWire = wire;
	
	updateEditorView();
	_updateBaseEditorView();
	
	
	// Set colors of all UI components
	
	GrRGB color = wire->getColor();
	
	setTitleColor(color);
	setUiColor(Gr::UI_COLOR_INDICATOR, color);
	setUiColor(Gr::UI_COLOR_BG_SELECTED, color);
	
	GrRGB bgColor = uiColor(Gr::UI_COLOR_BG);
	color.setBlend(bgColor, 0.2f);
	setUiColor(Gr::UI_COLOR_BG_SELECTED_HIGHLIGHTED, color);
}



void GrSynthEditor::_updateBaseEditorView() noexcept {

	// TODO: ...
	if (mThroughpassButton && mModule) {
		mThroughpassButton->setSelected(!mModule->isBypassed());
	}
}



GrLabel *GrSynthEditor::addModuleTitle(const GrRectd &rect, const char *text, bool canBypass) noexcept {
	
	mTitleLabel = GrLabel::add(this, rect, text, GrAlignment::Center);
	mTitleLabel->setFillBGFlag(true);
	mTitleLabel->setRadius(2.0f);

	if (canBypass) {
		GrRectd iconRect = rect;
		iconRect.mX = iconRect.x2() - iconRect.mHeight;
		iconRect.mWidth = iconRect.mHeight;
		iconRect.inset(4);
		mThroughpassButton = GrStateSymbolButton::add(this, iconRect);
		mThroughpassButton->setToggleMode(true);
		mThroughpassButton->setAction(__bypassAction, this);
	}
	
	return mTitleLabel;
}



void GrSynthEditor::setTitle(const GrString &title) noexcept {

	if (mTitleLabel)
		mTitleLabel->setText(title);
}



void GrSynthEditor::setTitleColor(const GrRGB &color) noexcept {

	if (mTitleLabel) {
		GrRGB labelColor(color.isDark() ? GrRGB::gWhite : GrRGB::gBlack, color, 0.2f);
		mTitleLabel->setUiColor(Gr::UI_COLOR_BG, color);
		mTitleLabel->setUiColor(Gr::UI_COLOR_LABEL, labelColor);

		if (mThroughpassButton)
			mThroughpassButton->setUiColor(Gr::UI_COLOR_FG, GrRGB::gWhite);
	}
}



void GrSynthEditor::instrumentViewNeedsDisplay() const noexcept {
	
	GrView *view = nullptr;
	if (mModule)
		view = mModule->instrumentView();
	else if (mWire)
		view = mWire->getInstrumentView();

	if (view)
		view->needsDisplay();
}



void GrSynthEditor::editSettings(GrComponent *component) noexcept {

	if (gSettingsPopover) {
		gSettingsPopover->showRelativeToComponent(component, mModule);
	}
}



void GrSynthEditor::__bypassAction(GrComponent *component, i32_t tag, void *infoPtr) noexcept {
	
	if (infoPtr && component) {

		GrSynthEditor *editor = (GrSynthEditor *)infoPtr;
		GrSynthModule *module = editor->getModule();

//		module->setBypassed(!component->isSelected());	// TODO:!!!!!
//		editor->editSettings(component);
	}
}



/*
 *	UI
 *
 ****************************************************************************************/


void GrSynthEditor::uiAddLabel(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t columns, const char *label) {

	GrLabel::addSmall(this, rect.spannedRect(1, columns), label, GrAlignment::Center);
	rect.move(moveMode, columns);
}



GrCheckBox *GrSynthEditor::addCheckButton(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t tag, const char *text, GrComponentAction action) noexcept {

	GrCheckBox *checkBox = GrCheckBox::add(this, rect, text, 0, 0, tag);
	checkBox->setAction(action, this);
	checkBox->useAppSmallFont();
	checkBox->setDrawAsButton(true);

	rect.move(moveMode);

	return checkBox;
}



void GrSynthEditor::uiAddNumberField(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t columns, i32_t tag, GrParamSetupData *paramSetupData, GrComponentAction action) {

	GrTextField *textField = GrTextField::add(this, rect.spannedRect(1, columns), "", tag);
	textField->setNumberMode(true);
	textField->setValueRange(paramSetupData->mMin, paramSetupData->mMax);
	textField->setAction(action, this);

	rect.move(moveMode);
}



void GrSynthEditor::uiAddSwitch(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t labelTag, i32_t toggleTag, const char *label, const GrParamSetupData *paramSetupData, GrComponentAction action) {
	
	/*
	   Label, Toggle
	*/

	GrPosRect pr = rect;
	GrToggle *toggle = nullptr;

	
	GrLabel::addSmall(this, pr, label, GrAlignment::Center, labelTag);
	pr.down();

	toggle = GrToggle::add(this, pr.centeredRect(20, UI_TOGGLE_HEIGHT), toggleTag);
	toggle->setAction(action, this);
	pr.down();

	rect.move(moveMode, 1, 5);
}



void GrSynthEditor::uiAddKnob0(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t knobTag, i32_t knobPrecision, const GrParamSetupData *paramSetupData, GrComponentAction action) {

	/*
	   Knob, Textfield
	*/

	GrPosRect pr = rect;
	GrKnob *knob = nullptr;
	GrTextField *textField = nullptr;

	
	knob = GrKnob::add(this, pr.spannedRect(2, 1), paramSetupData->mMin, paramSetupData->mMax, paramSetupData->mOffset, paramSetupData->mDefault, paramSetupData->mStep, paramSetupData->mBigStep, paramSetupData->mPrecision, action, knobTag, this);
	knob->setDisplayPrecision(knobPrecision);
	pr.down(2);

	textField = GrTextField::add(this, pr, knob, action, knobTag, this);
	
	rect.move(moveMode, 1, 3);
}



void GrSynthEditor::uiAddKnob1(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t labelTag, i32_t knobTag, const char *label, const GrParamSetupData *paramSetupData, i32_t knobPrecision, GrComponentAction action) {

	/*
	   Label, Knob, Textfield
	*/

	GrPosRect pr = rect;
	GrKnob *knob = nullptr;
	GrTextField *textField = nullptr;

	
	GrLabel::addSmall(this, pr, label, GrAlignment::Center, labelTag);
	pr.down(2);

	knob = GrKnob::add(this, pr.spannedRect(2, 1), paramSetupData->mMin, paramSetupData->mMax, paramSetupData->mOffset, paramSetupData->mDefault, paramSetupData->mStep, paramSetupData->mBigStep, paramSetupData->mPrecision, action, knobTag, this);
	knob->setDisplayPrecision(knobPrecision);
	pr.down(2);

	textField = GrTextField::add(this, pr, knob, action, knobTag, this);
	
	rect.move(moveMode, 1, 5);
}



void GrSynthEditor::uiAddKnob2(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t labelTag, i32_t toggleTag, i32_t knobTag, const char *label, const GrParamSetupData *paramSetupData, i32_t knobPrecision, GrComponentAction action) {

	/*
	   Label, Toggle, Knob, Textfield
	*/

	GrPosRect pr = rect;
	GrToggle *toggle = nullptr;
	GrKnob *knob = nullptr;
	GrTextField *textField = nullptr;

	
	GrLabel::addSmall(this, pr, label, GrAlignment::Center, labelTag);
	pr.down();

	toggle = GrToggle::add(this, pr.centeredRect(20, UI_TOGGLE_HEIGHT), toggleTag);
	toggle->setAction(action, this);
	pr.down();

	knob = GrKnob::add(this, pr.spannedRect(2, 1), paramSetupData->mMin, paramSetupData->mMax, paramSetupData->mOffset, paramSetupData->mDefault, paramSetupData->mStep, paramSetupData->mBigStep, paramSetupData->mPrecision, action, knobTag, this);
	knob->setDisplayPrecision(knobPrecision);
	pr.down(2);

	textField = GrTextField::add(this, pr, knob, action, knobTag, this);
	
	rect.move(moveMode, 1, 5);
}



void GrSynthEditor::uiAddKnob3(GrPosRect &rect, GrPosRect::MoveMode moveMode, const char *label, i32_t popUpTag, i32_t knobTag, i32_t knobPrecision, const GrParamSetupData *paramSetupData, GrComponentAction action) {

	/*
	   Label, PopUpButton, Knob, Textfield
	*/

	GrPosRect pr = rect;
	GrPopUpButton *popUpButton = nullptr;
	GrKnob *knob = nullptr;
	GrTextField *textField = nullptr;

	
	GrLabel::addSmall(this, pr, label, GrAlignment::Center);
	pr.down();

	popUpButton = GrPopUpButton::add(this, pr, popUpTag);
	popUpButton->setAction(action, this);
	pr.down();

	knob = GrKnob::add(this, pr.spannedRect(2, 1), paramSetupData->mMin, paramSetupData->mMax, paramSetupData->mOffset, paramSetupData->mDefault, paramSetupData->mStep, paramSetupData->mBigStep, paramSetupData->mPrecision, action, knobTag, this);
	knob->setDisplayPrecision(knobPrecision);
	pr.down(2);

	textField = GrTextField::add(this, pr, knob, action, knobTag, this);
	
	rect.move(moveMode, 1, 5);
}



void GrSynthEditor::uiAddKnob4(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t labelTag, i32_t knobTag, i32_t textTag, const char *label, const GrParamSetupData *paramSetupData, i32_t knobPrecision, GrComponentAction action) {

	/*
	   Label, Textfield 1, Knob, Textfield 2
	*/

	GrPosRect pr = rect;
	GrTextField *textField = nullptr;
	GrKnob *knob = nullptr;

	
	GrLabel::addSmall(this, pr, label, GrAlignment::Center, labelTag);
	pr.down();

	textField = GrTextField::add(this, pr, nullptr, action, textTag, this);
	textField->setNumberMode(true);
	textField->setTextAlignment(GrAlignment::Right);
	pr.down();

	knob = GrKnob::add(this, pr.spannedRect(2, 1), paramSetupData->mMin, paramSetupData->mMax, paramSetupData->mOffset, paramSetupData->mDefault, paramSetupData->mStep, paramSetupData->mBigStep, paramSetupData->mPrecision, action, knobTag, this);
	knob->setDisplayPrecision(knobPrecision);
	pr.down(2);

	textField = GrTextField::add(this, pr, knob, action, knobTag, this);
	
	rect.move(moveMode, 1, 5);
}



void GrSynthEditor::uiAddKnob5(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t labelTag, i32_t checkButtonTag, i32_t knobTag, const char *label, const char *checkButtonLabel, const GrParamSetupData *paramSetupData, i32_t knobPrecision, GrComponentAction action) {

	/*
	   Label, CheckButton, Knob, Textfield
	*/

	GrPosRect pr = rect;
	GrCheckBox *checkButton = nullptr;
	GrTextField *textField = nullptr;
	GrKnob *knob = nullptr;

	
	GrLabel::addSmall(this, pr, label, GrAlignment::Center, labelTag);
	pr.down();

	GrPosRect r = pr;
	r.inset(2, 4, 2, 4);
	checkButton = addCheckButton(r, GrPosRect::MoveMode::Down, checkButtonTag, checkButtonLabel, action);
	pr.down();
	
	knob = GrKnob::add(this, pr.spannedRect(2, 1), paramSetupData->mMin, paramSetupData->mMax, paramSetupData->mOffset, paramSetupData->mDefault, paramSetupData->mStep, paramSetupData->mBigStep, paramSetupData->mPrecision, action, knobTag, this);
	knob->setDisplayPrecision(knobPrecision);
	pr.down(2);

	textField = GrTextField::add(this, pr, knob, action, knobTag, this);

	rect.move(moveMode, 1, 5);
}



void GrSynthEditor::addVerticalSeparator(GrPosRect &rect, i32_t rows) noexcept {
	
	GrSeparator::add(this, GrRectd(rect.mX - 3, rect.mY, 2, rect.mHeight * rows + rect.mYSpacing * (rows - 1)));
}
