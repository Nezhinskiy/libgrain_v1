//
//  GrAudioDeviceSelector.h
//  GrLib
//
//  Created by Roald Christesen on 04.06.17.
//

#ifndef __GrAudioDeviceSelector_h__
#define __GrAudioDeviceSelector_h__

#include "GrRefOb.h"
#include "GrString.h"
#include "GrAudio.h"
#include "GrAudioDeviceController.h"
#include "GrTableView.h"


/*
 *	GrAudioDeviceSelector
 *
 ********************************************************************************/



class GrPanel;
class GrAudioDeviceSelectorItem;



class GrAudioDeviceSelector : public GrRefOb {

public:
	
	enum {
		TAG_OK_BUTTON = 1
	};

	
protected:
	GrPanel *mPanel = nullptr;
	GrTableView *mTableView = nullptr;
	
    GrAudioDeviceController *mDeviceController = nullptr;
	i32_t mDeviceCount = 0;
	
	GrSimpleAction mOKAction = nullptr;

	void *mOwner = nullptr;
    GrAudioDeviceController::Scope mScope = GrAudioDeviceController::Scope::Global;


public:
	GrAudioDeviceSelector() noexcept;
	~GrAudioDeviceSelector() noexcept;

	virtual const char *className() const noexcept override { return "GrAudioDeviceSelector"; }
	
	void *getOwner() const noexcept { return mOwner; }
	void setOwner(void *owner) noexcept { mOwner = owner; }

    GrAudioDeviceController::Scope getScope() const noexcept { return mScope; }
    bool isInput() const noexcept { return mScope == GrAudioDeviceController::Scope::Input; }
    bool isOutput() const noexcept { return mScope == GrAudioDeviceController::Scope::Output; }

    void openForSelectingInput(void *owner, const GrString &activeDeviceUID) noexcept;
	void openForSelectingOutput(void *owner, const GrString &activeDeviceUID) noexcept;
    void openForSelecting(void *owner, GrAudioDeviceController::Scope scope, const GrString &activeDeviceUID) noexcept;
	void setOKAction(GrSimpleAction action) noexcept { mOKAction = action; }
	
	GrAudioDeviceSelectorItem *getItem(i32_t index) noexcept;
	GrAudioDeviceSelectorItem *getSelectedItem() noexcept;
	
protected:
	bool _checkUI() noexcept;
    void _updatDeviceTable(GrAudioDeviceController::Scope scope, const GrString &activeDeviceUID) noexcept;
	static void _action(GrComponent *component, i32_t tag, void *infoPtr);
};



class GrAudioDeviceSelectorItem : public GrTableViewItem {
	
	
protected:
	GrString mName;
	GrString mUid;
	i32_t mChannelCount = 0;

	
public:
	GrAudioDeviceSelectorItem(GrAudioDeviceInfo *deviceInfo) noexcept;
	~GrAudioDeviceSelectorItem() noexcept;

	GrString name() noexcept { return mName; }
	GrString uid() noexcept { return mUid; }
	i32_t channelCount() noexcept { return mChannelCount; }
	
	virtual void updateFrame(const GrVec2d &pos, r32_t maxWidth) noexcept override {
		
		mFrameRect.mX = pos.mX;
		mFrameRect.mY = pos.mY;
		mFrameRect.mWidth = maxWidth;
		mFrameRect.mHeight = 22.0;
	}
	

	virtual void draw(GrView *view, GrGraphicContext &gc) noexcept override {
		
		if (prepareDraw(view, gc)) {

			GrRGB bgColor = view->uiViewColor();
			if (isSelected())
				bgColor = view->uiBGColor(isSelected(), false);
			GrRGB fgColor = view->uiFGColor(isSelected(), false);
            gc.setFillColor(bgColor);
            gc.fillRect(mDrawingRect);
				
			GrRectd rect = mDrawingRect;
			rect.insetLeft(6.0f);
			rect.insetRight(6.0f);
            gc.drawTextInRect(mName.utf8(), rect, GrAlignment::Left, view->font(), fgColor);

			char text[20];
			snprintf(text, 20, "%d", mChannelCount);
            gc.drawTextInRect(text, rect, GrAlignment::Right, view->font(), fgColor);
		}
	}

	virtual int sortCompare(GrTableViewItem *a, GrTableViewItem *b) noexcept override {
		
		GrAudioDeviceSelectorItem *itemA = (GrAudioDeviceSelectorItem *)a;
		GrAudioDeviceSelectorItem *itemB = (GrAudioDeviceSelectorItem *)b;
		if (itemA && itemB) {
			return itemA->mName.compareCaseInsensitive(itemB->mName);
		}
		return 0;
	}
};



#endif  /* __GrAudioDeviceSelector_h__ */
