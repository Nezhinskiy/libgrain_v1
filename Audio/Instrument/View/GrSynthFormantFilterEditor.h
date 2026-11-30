//
//  GrSynthFormantFilterEditor.h
//  GrLib
//
//  Created by Roald Christesen on 21.04.17.
//

#ifndef __GrSynthFormantFilterEditor_h__
#define __GrSynthFormantFilterEditor_h__

#include "GrSynthEditor.h"
#include "GrSynthFormantFilter.h"

#include "GrScrollView.h"
#include "GrTableView.h"



class GrSynthModule;
class GrSynthADSR;



class GrSynthFormantFilterFormantSelectorPopover : public GrPopover {
	
public:
	enum {
		BUTTON_CANCEL = 0,
		BUTTON_OK
	};
	
protected:
	GrSynthEditor *mEditor = nullptr;
	i32_t mPartIndex = -1;
	GrView *mView = nullptr;
	
	i32_t mGroupIndex = 0;
	i32_t mSoundIndex = 0;

	GrCheckBox *mVoiceCheckBoxes[GrSynthFormantFilter::PRESET_GROUP_COUNT];
	GrCheckBox *mVowelCheckBoxes[GrSynthFormantFilter::PRESET_SOUND_COUNT];
	
public:
	GrSynthFormantFilterFormantSelectorPopover() noexcept;
	

	i32_t getPartIndex() const noexcept { return mPartIndex; }
	void setPartIndex(i32_t index) noexcept { mPartIndex = index; }

	GrSynthEditor *getEditor() const noexcept { return mEditor; }
	void setEditor(GrSynthEditor *editor) noexcept { mEditor = editor; }
	
	void showRelativeToComponent(GrComponent *component, GrSynthEditor *editor, i32_t partIndex) noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



class GrSynthFormantFilterFormantSelectItem : GrTableViewItem {
	
protected:
	char *mStr = nullptr;
	
public:
	GrSynthFormantFilterFormantSelectItem(char *str, i32_t tag) noexcept {

		mStr = strdup(str);

		setTag(tag);
		setActionButton(true);
	}
	
	char *getStr() noexcept { return mStr; }
	
	
	virtual void updateFrame(const GrVec2d &pos, r32_t maxWidth) noexcept override {
		
		mFrameRect.mX = pos.mX;
		mFrameRect.mY = pos.mY;
		mFrameRect.mWidth = maxWidth;
		mFrameRect.mHeight = 22.0f;
	}
	
	virtual void draw(GrView *view, GrGraphicContext &gc) noexcept override {
		
		if (prepareDraw(view, gc)) {
			
			GrRGB bgColor = view->uiBGColor(isSelected(), false);
			GrRGB fgColor = view->uiFGColor(isSelected(), false);
            gc.setFillColor(bgColor);
            gc.fillRect(mDrawingRect);
			GrRectd rect = mDrawingRect;
			rect.insetLeft(8.0f);
            gc.drawTextInRect(mStr, rect, GrAlignment::Left, view->font(), fgColor);
			GrRGB lineColor = view->uiColor(Gr::UI_COLOR_GRID);
			rect = mDrawingRect;
			rect.mY += rect.mHeight - 1.0f;
			rect.mHeight = 1.0f;
            gc.setFillColor(lineColor, 0.2f);
            gc.fillRect(rect);
		}
	}

	virtual bool handleMouseDown(const GrEvent &event) noexcept override {
		select();
		return true;
	}

	virtual int sortCompare(GrTableViewItem *a, GrTableViewItem *b) noexcept override {
		
		GrSynthFormantFilterFormantSelectItem *itemA = (GrSynthFormantFilterFormantSelectItem *)a;
		GrSynthFormantFilterFormantSelectItem *itemB = (GrSynthFormantFilterFormantSelectItem *)b;
		if (itemA && itemB) {
			return strcasecmp(itemA->getStr(), itemB->getStr());
		}
		return 0;
	}
};



class GrSynthFormantFilterEditor : public GrSynthEditor {
	
public:
	
	enum {
		CHECKBOX_BAND_COUNT_3 = 0,
		CHECKBOX_BAND_COUNT_4,
		CHECKBOX_BAND_COUNT_5,
		CHECKBOX_PART_A,
		CHECKBOX_PART_B,
		CHECKBOX_PART_C,
		CHECKBOX_PART_D,
		CHECKBOX_COUNT,
		
		BUTTON_SET_PART = 0,
		BUTTON_COUNT,
		
 		TEXTFIELD_FREQ_1 = 0,
		TEXTFIELD_LEVEL_1 = 5,
		TEXTFIELD_BW_1 = 10,
		TEXTFIELD_COUNT = 15,
		
		RADIO_GROUP_BAND_COUNT = 1,
		RADIO_GROUP_PART,

		TAG_BAND_COUNT_3 = 0,
		TAG_BAND_COUNT_4,
		TAG_BAND_COUNT_5,
		TAG_PART_A,
		TAG_PART_B,
		TAG_PART_C,
		TAG_PART_D,
		TAG_FREQ_1,
		TAG_LEVEL_1 = TAG_FREQ_1 + 5,
		TAG_BW_1 = TAG_LEVEL_1 + 5,
		TAG_SET_PART = TAG_BW_1 + 5
	};


protected:
	
	GrButton *mButtons[BUTTON_COUNT];
	GrCheckBox *mCheckBoxes[CHECKBOX_COUNT];
	GrTextField *mTextFields[TEXTFIELD_COUNT];
	
	static GrSynthFormantFilterFormantSelectorPopover *gFormantSelectorPopover;

	
public:
	GrSynthFormantFilterEditor() noexcept;
	virtual ~GrSynthFormantFilterEditor() noexcept;

	virtual void updateEditorView() noexcept;

	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
	static void _setFormatAction(GrComponent *component, i32_t tag, void *infoPtr);
};



#endif  /* __GrSynthFormantFilterEditor_h__ */
