//
//  GrAudioDeviceSelector.mm
//  GrLib
//
//  Created by Roald Christesen on 04.06.17.
//  Copyright (c) 2014 Roald Christesen. All rights reserved.
//

#include "GrAudioDeviceSelector.h"
#include "GrRect.h"
#include "GrPanel.h"
#include "GrView.h"
#include "GrLabel.h"
#include "GrButton.h"
#include "GrTableView.h"



/*
 *	GrAudioDeviceSelector
 *
 ********************************************************************************/



GrAudioDeviceSelector::GrAudioDeviceSelector() noexcept {
}



GrAudioDeviceSelector::~GrAudioDeviceSelector() noexcept {
	
	delete mPanel;
	delete mTableView;
	delete mDeviceController;
}



void GrAudioDeviceSelector::openForSelectingInput(void *owner, const GrString &activeDeviceUID) noexcept {
    
    openForSelecting(owner, GrAudioDeviceController::Scope::Input, activeDeviceUID);
}



void GrAudioDeviceSelector::openForSelectingOutput(void *owner, const GrString &activeDeviceUID) noexcept {
	
    openForSelecting(owner, GrAudioDeviceController::Scope::Output, activeDeviceUID);
}



void GrAudioDeviceSelector::openForSelecting(void *owner, GrAudioDeviceController::Scope scope, const GrString &activeDeviceUID) noexcept {
    
    if (_checkUI()) {

        mOwner = owner;
        mScope = scope;
        
        _updatDeviceTable(scope, activeDeviceUID);
        mTableView->mustUpdate();
        mTableView->forcedDisplay();
        mPanel->makeKeyAndOrderFront();
    }
}




GrAudioDeviceSelectorItem *GrAudioDeviceSelector::getItem(i32_t index) noexcept {
	
	return mTableView ? (GrAudioDeviceSelectorItem *)mTableView->getItem(index) : nullptr;
}



GrAudioDeviceSelectorItem *GrAudioDeviceSelector::getSelectedItem() noexcept {
	
	return mTableView ? (GrAudioDeviceSelectorItem *)mTableView->getSelectedItem() : nullptr;
}



bool GrAudioDeviceSelector::_checkUI() noexcept {
	
	if (!mPanel) {
		
        mPanel = new GrPanel(GrRectd(80, 120, 360, 240));
	
		GrView *rootView = mPanel->getRootView();

		GrRectd rect = rootView->rect();
		rect.inset(mPanel->getMargin());
		rect.insetBottom(mPanel->getMargin() + 22);

		mTableView = GrTableView::add(rootView, rect);
		
		mTableView->disableHorizontal();
		mTableView->showBorder();
		mTableView->setAllowsMultipleSelection(false);
		
		GrButton *button = mPanel->addButton(100, "OK", TAG_OK_BUTTON);
		button->setAction(_action, this);
		
        mPanel->addCloseButton();
	}
	
	return mPanel != nullptr;
}



void GrAudioDeviceSelector::_updatDeviceTable(GrAudioDeviceController::Scope scope, const GrString &activeDeviceUID) noexcept {
	
    if (!mDeviceController) {
        mDeviceController = new GrAudioDeviceController(scope);
    }

    if (mDeviceController) {

        mDeviceController->setScope(scope);
        mDeviceController->update();

        mTableView->clearItems();

        mDeviceCount = mDeviceController->countDevices();
        for (i32_t i = 0; i < mDeviceCount; i++) {

            GrAudioDeviceInfo deviceInfo;
            gr_err_t errCode = mDeviceController->getDeviceInfo(i, deviceInfo);
            if (errCode) {
                printf("errCode: %d\n", errCode);		// TODO:!!!!!
            }
            else {
                if (deviceInfo.mChannelCount > 0) {
                    GrAudioDeviceSelectorItem *item = new GrAudioDeviceSelectorItem(&deviceInfo);
                    mTableView->addItem((GrTableViewItem *)item);
                    
                    if (!deviceInfo.mUid.compare(activeDeviceUID))
                        item->select();
                }
            }
        }
        
        mTableView->sort();
    }
}



void GrAudioDeviceSelector::_action(GrComponent *component, i32_t tag, void *infoPtr) {

	GrAudioDeviceSelector *selector = (GrAudioDeviceSelector *)infoPtr;
	if (selector) {

		switch (tag) {
		
			case TAG_OK_BUTTON:
                if (selector->mOKAction)
					selector->mOKAction(selector);
				selector->mPanel->close();
				break;
		}
	}
}



/*
 *	GrAudioDeviceSelectorItem
 *
 ********************************************************************************/



GrAudioDeviceSelectorItem::GrAudioDeviceSelectorItem(GrAudioDeviceInfo *deviceInfo) noexcept {
	
	if (deviceInfo) {
		mName.set(deviceInfo->mName);
		mChannelCount = deviceInfo->mChannelCount;
        mUid.set(deviceInfo->mUid);
	}
}



GrAudioDeviceSelectorItem::~GrAudioDeviceSelectorItem() noexcept {
}

