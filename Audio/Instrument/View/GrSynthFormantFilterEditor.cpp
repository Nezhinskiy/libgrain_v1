//
//  GrSynthFormantFilterEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 21.04.17.
//

#include "GrSynthFormantFilterEditor.h"

#include "Gr.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrTextField.h"
#include "GrCheckBox.h"

#include "GrSynthModule.h"
#include "GrSynthFormantFilter.h"



GrSynthFormantFilterFormantSelectorPopover *GrSynthFormantFilterEditor::gFormantSelectorPopover = nullptr;



/*
 *
 *	GrSynthFormantFilterFormantSelectorPopover
 *
 ********************************************************************************/



GrSynthFormantFilterFormantSelectorPopover::GrSynthFormantFilterFormantSelectorPopover() noexcept {

	// TODO:!!!!!

	mView = new GrView(GrRectd(0, 0, 304 + 16, 100 + 16 + 22 + 10));
//	mView->initUiColors();	// TODO: ... ???
	mView->setUiColor(Gr::UI_COLOR_VIEW, 0.9f);
	mView->setUiColor(Gr::UI_COLOR_BG, 0.85f);
	mView->setUiColor(Gr::UI_COLOR_FG, 0.1f);

	GrPosRect posRect(8, 8, 32, 32);
	
	//	"a", "ɐ", "ɑ", "ɒ", "æ", "ɑ̃", "ʌ"
	//	"e", "ə", "ɘ", "ɛ", "ɛ̃", "ɜ"
	//	"i", "ĩ", "ɨ", "ɪ", "ɯ", "ɤ"
	//	"o", "õ", "ɵ", "ø", "ɞ", "œ", "œ̃", "ɶ", "ɔ", "ɔ̃", "ɤ", "ʊ", "ʘ"
	//	"u", "ũ", "ʉ", "ʊ",
	

	
	GrFont *font = GrApp::titleUiFont();

	i32_t j = 0;
	for (i32_t i = 0; i < GrSynthFormantFilter::PRESET_GROUP_COUNT; i++) {

		mVoiceCheckBoxes[i] = GrCheckBox::add(mView, posRect.columnSpannedRect(3), GrSynthFormantFilter::getPresetGroupName(i), 1, i);
		mVoiceCheckBoxes[i]->setDrawAsButton(true);
		if (++j == 3)
			posRect.downResetX();
		else
			posRect.right(3);
	}

	posRect.downResetX();
	
	j = 0;
	for (i32_t i = 0; i < GrSynthFormantFilter::PRESET_SOUND_COUNT; i++) {
		
		mVowelCheckBoxes[i] = GrCheckBox::add(mView, posRect, GrSynthFormantFilter::getPresetSoundName(i), 2, i);
		mVowelCheckBoxes[i]->setDrawAsButton(true);
		mVowelCheckBoxes[i]->setFont(font);
		if (++j == 12)
			posRect.downResetX();
		else
			posRect.right();
	}
	
	posRect.downResetX();

	posRect.translateY(10);
	posRect.setHeight(22);

	posRect.right(3);
	GrButton *button = GrButton::add(mView, posRect.columnSpannedRect(3), "Cancel", BUTTON_CANCEL);
	button->setAction(_action, this);
	posRect.right(3);

	button = GrButton::add(mView, posRect.columnSpannedRect(3), "OK", BUTTON_OK);
	button->setAction(_action, this);

	setView(mView);
}



void GrSynthFormantFilterFormantSelectorPopover::showRelativeToComponent(GrComponent *component, GrSynthEditor *editor, i32_t partIndex) noexcept {

	mVoiceCheckBoxes[mGroupIndex]->select();
	mVowelCheckBoxes[mSoundIndex]->select();
	
	setEditor(editor);
	setPartIndex(partIndex);
	
	GrPopover::showRelativeToComponent(component);
}



void GrSynthFormantFilterFormantSelectorPopover::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr) {
		GrSynthFormantFilterFormantSelectorPopover *popover = (GrSynthFormantFilterFormantSelectorPopover *)infoPtr;

		popover->mGroupIndex = popover->mView->getRadioValue(1);
		popover->mSoundIndex = popover->mView->getRadioValue(2);
		
		switch (tag) {
			case BUTTON_CANCEL:
				popover->close();
				break;

			case BUTTON_OK:
				{
					GrSynthFormantFilterEditor *editor = (GrSynthFormantFilterEditor *)popover->getEditor();
					if (editor) {
						if (GrSynthFormantFilter *module = (GrSynthFormantFilter *)editor->getModule()) {
							i32_t partIndex = popover->getPartIndex();
							GrSynthFormantFilterPart *part = module->getPart(partIndex);
							if (part) {
								part->set(popover->mGroupIndex, popover->mSoundIndex);
								editor->updateEditorView();
								module->instrumentChanged();
							}
						}
					}
				
					popover->close();
				}
				break;
		}
	}
}



/*
 *
 *	GrSynthFormantFilterEditor
 *
 ********************************************************************************/



GrSynthFormantFilterEditor::GrSynthFormantFilterEditor() noexcept : GrSynthEditor() {
	
	static const char *bandCountNames[] = { "3", "4", "5" };
	static const char *partNames[] = { "A", "B", "C", "D" };

	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	

	addModuleTitle(posRect.spannedRect(1, 6), "Formant Filter", true);
	posRect.downResetX();
	
	posRect.setHeight(UI_ROW_HEIGHT);

	GrLabel::addSmall(this, posRect, "Bands", GrAlignment::Left);
	posRect.right();

	for (i32_t i = 0; i < 3; i++) {
		
		GrCheckBox *checkBox = mCheckBoxes[CHECKBOX_BAND_COUNT_3 + i] = GrCheckBox::add(this, posRect, bandCountNames[i], RADIO_GROUP_BAND_COUNT, i, TAG_BAND_COUNT_3 + i);
		checkBox->setAction(_action, this);
		checkBox->setDrawAsButton(true);
		posRect.right();
		
	}
	
	posRect.downResetX();

	GrLabel::addSmall(this, posRect, "Part", GrAlignment::Left);
	posRect.right();

	for (i32_t partIndex = 0; partIndex < GrSynthFormantFilter::PART_COUNT; partIndex++) {
	
		GrCheckBox *checkBox = mCheckBoxes[CHECKBOX_PART_A + partIndex] = GrCheckBox::add(this, posRect, partNames[partIndex], RADIO_GROUP_PART, partIndex, TAG_PART_A + partIndex);
		checkBox->setAction(_action, this);
		checkBox->setDrawAsButton(true);
		posRect.right();
	}

	posRect.downResetX();

	posRect.setHeight(UI_ROW_HEIGHT);
	posRect.setStart();
	
	//
	
//	i32_t textFieldIndex = 0;

	posRect.setHeight(UI_ROW_HEIGHT);
		
	posRect.setHeight(12);
	posRect.right();
	GrLabel::addSmall(this, posRect, "F1", GrAlignment::Center);
	posRect.right();
	GrLabel::addSmall(this, posRect, "F2", GrAlignment::Center);
	posRect.right();
	GrLabel::addSmall(this, posRect, "F3", GrAlignment::Center);
	posRect.right();
	GrLabel::addSmall(this, posRect, "F4", GrAlignment::Center);
	posRect.right();
	GrLabel::addSmall(this, posRect, "F5", GrAlignment::Center);
	posRect.downResetX();

	posRect.right();
	GrToggle::add(this, posRect, 111);
	posRect.right();
	GrToggle::add(this, posRect, 112);
	posRect.right();
	GrToggle::add(this, posRect, 113);
	posRect.right();
	GrToggle::add(this, posRect, 114);
	posRect.right();
	GrToggle::add(this, posRect, 115);
	posRect.right();
		
	posRect.downResetX();
	posRect.setStart();
	posRect.setHeight(UI_ROW_HEIGHT);

	GrLabel::addSmall(this, posRect, "Frequency", GrAlignment::Left);
	posRect.down();
	GrLabel::addSmall(this, posRect, "Level (dB)", GrAlignment::Left);
	posRect.down();
	GrLabel::addSmall(this, posRect, "Bandwidth", GrAlignment::Left);
	
	for (i32_t bandIndex = 0; bandIndex < GrSynthFormantFilter::FREQ_BAND_COUNT; bandIndex++) {

		posRect.rightResetY();

		// Frequency
		GrTextField *textField = mTextFields[TEXTFIELD_FREQ_1 + bandIndex] = GrTextField::add(this, posRect, nullptr, _action, TAG_FREQ_1 + bandIndex, this);
		textField->setNumberMode(true);
		textField->setValueRange(20, 20000);
//		textFieldIndex++;
		posRect.down();
		
		// Level
		textField = mTextFields[TEXTFIELD_LEVEL_1 + bandIndex] = GrTextField::add(this, posRect, nullptr, _action, TAG_LEVEL_1 + bandIndex, this);
		textField->setNumberMode(true);
		textField->setValueRange(-100, 0);
//		textFieldIndex++;
		posRect.down();
		
		// Bandwith
		textField = mTextFields[TEXTFIELD_BW_1 + bandIndex] = GrTextField::add(this, posRect, nullptr, _action, TAG_BW_1 + bandIndex, this);
		textField->setNumberMode(true);
		textField->setValueRange(1, 10000);
//		textFieldIndex++;
	}
		
	posRect.downResetX();

	posRect.right(5);
	
	GrButton *button = mButtons[BUTTON_SET_PART] = GrButton::add(this, posRect, "Set", TAG_SET_PART);
	button->setAction(_action, this);
	button->useAppSmallFont();

	
	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthFormantFilterEditor::~GrSynthFormantFilterEditor() noexcept {

}



void GrSynthFormantFilterEditor::updateEditorView() noexcept {
	
	if (mModule) {
		
		if (!gFormantSelectorPopover) {
			gFormantSelectorPopover = new GrSynthFormantFilterFormantSelectorPopover();
		}

		GrSynthFormantFilter *module = (GrSynthFormantFilter *)mModule;
		i32_t partIndex = module->getPartIndex();
		GrSynthFormantFilterPart *part = module->getPart(partIndex);
		
		mCheckBoxes[CHECKBOX_BAND_COUNT_3 + module->getBandCount() - 3]->select();
		mCheckBoxes[CHECKBOX_PART_A + partIndex]->select();
		
		if (part) {
			for (i32_t bandIndex = 0; bandIndex < GrSynthFormantFilter::FREQ_BAND_COUNT; bandIndex++) {
				mTextFields[TEXTFIELD_FREQ_1 + bandIndex]->setValue(part->getFrequency(bandIndex));
				mTextFields[TEXTFIELD_LEVEL_1 + bandIndex]->setValue(part->getLevel(bandIndex));
				mTextFields[TEXTFIELD_BW_1 + bandIndex]->setValue(part->getBandwidth(bandIndex));
			}
		}
		
		for (i32_t i = 0; i < TEXTFIELD_COUNT; i++) {
			if (mTextFields[i]->isKeyComponent()) {
				mTextFields[i]->becomeFirstResponder();
				mTextFields[i]->setCursorToEnd();
			}
		}

	}
}



void GrSynthFormantFilterEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthFormantFilterEditor *editor = (GrSynthFormantFilterEditor *)infoPtr;
		GrSynthFormantFilter *module = (GrSynthFormantFilter *)editor->getModule();
		i32_t partIndex = module->getPartIndex();
		GrSynthFormantFilterPart *part = module->getPart(partIndex);
		
		if (module && part) {
		
			if (tag >= TAG_FREQ_1 && tag < (i32_t)TAG_FREQ_1 + (i32_t)GrSynthFormantFilter::FREQ_BAND_COUNT) {
				i32_t bandIndex = tag - TAG_FREQ_1;
				if (part->setFrequency(bandIndex, component->value()))
					module->instrumentChanged();
			}
			else if (tag >= TAG_LEVEL_1 && tag < (i32_t)TAG_LEVEL_1 + (i32_t)GrSynthFormantFilter::FREQ_BAND_COUNT) {
				i32_t bandIndex = tag - TAG_LEVEL_1;
				if (part->setLevel(bandIndex, component->value()))
					module->instrumentChanged();
			}
			else if (tag >= TAG_BW_1 && tag < (i32_t)TAG_BW_1 + (i32_t)GrSynthFormantFilter::FREQ_BAND_COUNT) {
				i32_t bandIndex = tag - TAG_BW_1;
				if (part->setBandwidth(bandIndex, component->value()))
					module->instrumentChanged();
			}
			else {
			
				switch (tag) {

					case TAG_BAND_COUNT_3:
					case TAG_BAND_COUNT_4:
					case TAG_BAND_COUNT_5:
						module->setBandCount(tag - TAG_BAND_COUNT_3 + 3);
						editor->updateEditorView();
						break;
					
					case TAG_PART_A:
					case TAG_PART_B:
					case TAG_PART_C:
					case TAG_PART_D:
						module->setPartIndex(tag - TAG_PART_A);
						editor->updateEditorView();
						break;

					case TAG_SET_PART:
						GrSynthFormantFilterEditor::gFormantSelectorPopover->showRelativeToComponent(component, editor, module->getPartIndex());
						break;
				}
			}
		}
	}
}



void GrSynthFormantFilterEditor::_setFormatAction(GrComponent *component, i32_t tag, void *infoPtr) {
	
	gFormantSelectorPopover->close();
	if (infoPtr && component) {
	}
}


