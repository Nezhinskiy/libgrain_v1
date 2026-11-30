//
//  GrSynthConvolverEditor.cpp
//  GrLib
//
//  Created by Roald Christesen on 16.04.17.
//

#include "GrSynthConvolverEditor.h"



GrSynthConvolverEditor::GrSynthConvolverEditor() noexcept : GrSynthEditor() {
	
	GrPosRect posRect(UI_PADDING, UI_PADDING, UI_COLUMN_WIDTH, UI_ROW_HEIGHT);
	posRect.setSpacing(UI_SPACING);
	

	addModuleTitle(posRect.spannedRect(1, 6), "Convolver", true);
	posRect.downResetX();

	
	// View for the impulse response audio
	
	mSignalView = GrSignalView::add(this, posRect.spannedRect(9, 6), TAG_WAVEBUFFER_VIEW);
    mSignalView->setHideRegions();
	mSignalView->setAction(_action, this);
	
	posRect.downResetX(9);

	posRect.setStart();

	
	// Label

	GrLabel::addSmall(this, posRect.spannedRect(1, 5), "Info", GrAlignment::Left, TAG_INFO_LABEL);
	posRect.right(5);

	// Load Button

	GrButton *button = GrButton::addSmall(this, posRect, "Load ...", TAG_LOAD_IR_FILE);
	button->setAction(_action, this);
	posRect.downResetX();
	posRect.setStart();


	// Channel
	
	GrLabel::addSmall(this, posRect, "Channel", GrAlignment::Center);
	posRect.down(2);

	for (i32_t channel = 0; channel < 4; channel++) {
		
		char text[10];
		snprintf(text, 10, "%d", channel + 1);
		GrRectd r = posRect.spannedRect(2, 1);
		GrCheckBox *checkBox = GrCheckBox::add(this, r.cellRect(2, 2, UI_SPACING, UI_SPACING, channel & 0x1, (channel & 0x2) >> 1, 1, 1), TAG_CHANNEL_1 + channel);
		checkBox->setText(text);
		checkBox->setDrawAsButton(true);
		checkBox->setAction(_action, this);
		checkBox->setRadioGroup(1);
	}
	
	posRect.resetY();
	posRect.right();

	
	// Mix
	
	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_MIX, "Mix", GrSynthConvolver::getParamSetupData(GrSynthConvolver::PARAM_MIX), 0, _action);

	
	// Level
	
	uiAddKnob1(posRect, GrPosRect::MoveMode::Right, -1, TAG_LEVEL, "Level", GrSynthConvolver::getParamSetupData(GrSynthConvolver::PARAM_LEVEL), 0, _action);

	
	autoSizeByComponents(UI_PADDING, UI_PADDING);
}



GrSynthConvolverEditor::~GrSynthConvolverEditor() noexcept {

}



void GrSynthConvolverEditor::updateEditorView() noexcept {
	
	if (mModule) {

		GrSynthConvolver *module = (GrSynthConvolver *)mModule;
		module->connect(GrSynthConvolver::CIN_LINK);

		GrSynthConvolver *linkedConvolver = module->getLinkedConvolver();

		module->validateChannel();
		i32_t channelCount = module->getChannelCount();


		// Info label

		{
			char text[100];
			r64_t sec = (r64_t)module->getUsedIRSampleCount() / module->sampleRate();
			if (sec < 1.0) {
                GrString::strFromReal(sec, 0, 100, text);
				strcat(text, " ms");
			}
			else {
                GrString::strFromReal(sec, 2, 100, text);
				strcat(text, " sec");
			}
			setComponentText(TAG_INFO_LABEL, text);
		}

		
		// Channel buttons

		for (i32_t channel = 0; channel < 4; channel++) {
			setComponentEnabled(TAG_CHANNEL_1 + channel, channel < channelCount);
			setComponentSelected(TAG_CHANNEL_1 + channel, channel == module->getChannel());
		}


		//

		setComponentValue(TAG_MIX, module->getMix());
		setComponentValue(TAG_LEVEL, module->getLevel());


		mSignalView->setSignal(module->getUsedIRBuffer());
		mSignalView->setChannel(module->getChannel());
		mSignalView->setRange(module->getIRViewportRange());
		
		setComponentVisibility(TAG_LOAD_IR_FILE, !linkedConvolver);
	}
}



void GrSynthConvolverEditor::emptyingEditor() noexcept {

	mSignalView->setSignal(nullptr);
}



void GrSynthConvolverEditor::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	if (infoPtr && component) {
		
		GrSynthConvolverEditor *editor = (GrSynthConvolverEditor *)infoPtr;
		GrSynthConvolver *module = (GrSynthConvolver *)editor->getModule();
		
		GrFix value = component->value();
		
		switch (tag) {
			case TAG_LOAD_IR_FILE:
				editor->loadImpulseResponse();
				break;

			case TAG_MIX:
				module->setMix(value);
				break;

			case TAG_LEVEL:
				module->setLevel(value);
				break;

			case TAG_CHANNEL_1:
			case TAG_CHANNEL_2:
			case TAG_CHANNEL_3:
			case TAG_CHANNEL_4:
				module->setChannel(tag - TAG_CHANNEL_1);
				editor->updateEditorView();
				editor->instrumentViewNeedsDisplay();
				break;
				
			case TAG_WAVEBUFFER_VIEW:
				{
					GrSignalView *view = (GrSignalView *)component;
					module->setIRViewportRange(view->getRange());
				}
				break;
		}
	}
}



void GrSynthConvolverEditor::loadImpulseResponse() noexcept {

	GrOpenPanel *openPanel = new GrOpenPanel("ImpulseResponseDirPath");
	if (openPanel) {

		openPanel->setAudioTypes();
		if (openPanel->runModal()) {
			
			GrString filePath = openPanel->getFilePathAtIndex(0);
            if (GrSynthConvolver *module = (GrSynthConvolver *)getModule()) {
                module->loadImpulseResponseFromFile(filePath);
                updateEditorView();
			}

			openPanel->dirPathToUserDefaults();
		}
		
		delete openPanel;
	}
}



