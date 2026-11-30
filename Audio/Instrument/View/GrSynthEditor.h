//
//  GrSynthEditor.h
//  GrLib
//
//  Created by Roald Christesen on 22.09.16.
//

#ifndef __GrSynthEditor_h__
#define __GrSynthEditor_h__

#include "Gr.h"
#include "GrView.h"
#include "GrPosRect.h"
#include "GrComponent.h"
#include "GrLabel.h"
#include "GrKnob.h"
#include "GrSlider.h"
#include "GrTextField.h"
#include "GrToggle.h"
#include "GrCheckBox.h"
#include "GrPopUpButton.h"
#include "GrStateSymbolButton.h"
#include "GrSpatSysControl.h"
#include "GrPopover.h"
#include "GrSignalView.h"
#include "GrWaveView.h"

#include "GrParamSetupData.h"
#include "GrOpenPanel.h"



class GrModularSynth;
class GrSynthModule;
class GrSynthWire;
class GrSynthConnector;



class GrSynthEditorSettingsPopover : public GrPopover {	// TODO: ....!?
	
protected:
	GrSynthModule *mModule = nullptr;
	GrTextField *mNameField = nullptr;
	
public:
	GrSynthEditorSettingsPopover() noexcept;

	GrSynthModule *getModule() const noexcept { return mModule; }
	const char *getName() const noexcept { return mNameField ? mNameField->textUtf8() : nullptr; }
	
	
	void showRelativeToComponent(GrComponent *component, GrSynthModule *module) noexcept;
	static void __closeAction(GrComponent *component, i32_t tag, void *infoPtr) noexcept;
};



class GrSynthEditor : public GrView {
	
public:
	
	enum {
		UI_PADDING = 8,
		UI_SPACING = 4,
		UI_COLUMN_WIDTH = 60,
		UI_NARROW_COLUMN_WIDTH = (UI_COLUMN_WIDTH - UI_SPACING) / 2,
		UI_ROW_HEIGHT = 22,
		UI_KNOB_HEIGHT = (UI_ROW_HEIGHT + UI_SPACING) * 2,
		UI_TOGGLE_HEIGHT = 12
	};


protected:

	GrModularSynth *mSynth = nullptr;
	GrSynthModule *mModule = nullptr;
	GrSynthConnector *mModuleConnector = nullptr;
	GrSynthWire *mWire = nullptr;

	GrLabel *mTitleLabel = nullptr;
	GrStateSymbolButton *mThroughpassButton = nullptr;

	static GrSynthEditorSettingsPopover *gSettingsPopover;


public:
	GrSynthEditor() noexcept {}
	virtual ~GrSynthEditor() noexcept {}

	GrModularSynth *getSynth() const noexcept { return mSynth; }
	GrSynthModule *getModule() const noexcept { return mModule; }
	GrSynthConnector *getModuleConnector() const noexcept { return mModuleConnector; }
	GrSynthWire *getWire() const noexcept { return mWire; }
	
	virtual void setSynth(GrModularSynth *synth) noexcept;
	virtual void setModule(GrSynthModule *module) noexcept;
	virtual void setModuleConnector(GrSynthConnector *connector) noexcept;
	virtual void setWire(GrSynthWire *wire) noexcept;
	virtual void updateEditorView() noexcept {}
	virtual void emptyingEditor() noexcept {}

	void _updateBaseEditorView() noexcept;

	
	GrLabel *addModuleTitle(const GrRectd &rect, const char *text, bool canBypass = false) noexcept;

	void setTitle(const GrString &title) noexcept;
	void setTitleColor(const GrRGB &color) noexcept;
	
	
	void instrumentViewNeedsDisplay() const noexcept;

	void editSettings(GrComponent *component) noexcept;

	static void __bypassAction(GrComponent *component, i32_t tag, void *infoPtr) noexcept;
	
	
	
	// UI
	
	void uiAddLabel(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t columns, const char *label);

	GrCheckBox *addCheckButton(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t tag, const char *text, GrComponentAction action) noexcept;

	void uiAddNumberField(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t columns, i32_t tag, GrParamSetupData *paramSetupData, GrComponentAction action);

	void uiAddSwitch(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t labelTag, i32_t toggleTag, const char *label, const GrParamSetupData *paramSetupData, GrComponentAction action);

	void uiAddKnob0(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t knobTag, i32_t knobPrecision, const GrParamSetupData *paramSetupData, GrComponentAction action);

	void uiAddKnob1(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t labelTag, i32_t knobTag, const char *label, const GrParamSetupData *paramSetupData, i32_t knobPrecision, GrComponentAction action);

	void uiAddKnob2(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t labelTag, i32_t toggleTag, i32_t knobTag, const char *label, const GrParamSetupData *paramSetupData, i32_t knobPrecision, GrComponentAction action);

	void uiAddKnob3(GrPosRect &rect, GrPosRect::MoveMode moveMode, const char *label, i32_t popUpTag, i32_t knobTag, i32_t knobPrecision, const GrParamSetupData *paramSetupData, GrComponentAction action);

	void uiAddKnob4(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t labelTag, i32_t knobTag, i32_t textTag, const char *label, const GrParamSetupData *paramSetupData, i32_t knobPrecision, GrComponentAction action);

	void uiAddKnob5(GrPosRect &rect, GrPosRect::MoveMode moveMode, i32_t labelTag, i32_t checkButtonTag, i32_t knobTag, const char *label, const char *checkButtonLabel, const GrParamSetupData *paramSetupData, i32_t knobPrecision, GrComponentAction action);

	void addVerticalSeparator(GrPosRect &rect, i32_t rows) noexcept;

};



#endif  /* __GrSynthEditor_h__ */
