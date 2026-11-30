//
//  GrPanel.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.06.14.
//

#include "GrPanel.h"
#include "GrNSPanel.h"
#include "GrView.h"
#include "GrButton.h"



GrPanel::GrPanel(const GrRectd &rect, GrScreen *screen, u32_t panelStyle) noexcept : GrRefOb() {

	mCloseButton = nullptr;


	if (!screen)
		screen = GrApp::mainScreen();

	GrRectd screenRect = screen->getRect();
	GrRectd nsPanelRect = rect;
	nsPanelRect.mX += screenRect.mX;
	nsPanelRect.mY += screenRect.mY;
	nsPanelRect.mY = screenRect.mHeight - nsPanelRect.mY - rect.mHeight;

	NSUInteger styleMask = 0x0;
	if (panelStyle & PanelStyleTitled)
		styleMask |= NSWindowStyleMaskTitled;
	if (panelStyle & PanelStyleClosable)
		styleMask |= NSWindowStyleMaskClosable;
	if (panelStyle & PanelStyleUtility)
		styleMask |= NSWindowStyleMaskUtilityWindow;
	if (panelStyle & PanelStyleNonactivating)
		styleMask |= NSWindowStyleMaskNonactivatingPanel;
	if (panelStyle & PanelStyleResizable)
		styleMask |= NSWindowStyleMaskResizable;

	mNSPanel = [[GrNSPanel alloc] initWithContentRect:nsPanelRect.nsRect()
											 styleMask:styleMask
											   backing:NSBackingStoreBuffered
												 defer:YES
												 panel:this
												screen:nil];

	// Root View
	
	GrRectd rootViewRect(0, 0, rect.mWidth, rect.mHeight);
	mRootView = new GrView(rootViewRect);
//	mRootView->initUiColors();
	
	GrNSView *nsView = (GrNSView *)mRootView->nsView();
	[nsView setAutoresizingMask:NSViewWidthSizable | NSViewHeightSizable];
	[mNSPanel setContentView:nsView];
	
	mCanBecomeKeyWindow = true;
}



GrPanel::~GrPanel() noexcept {
	
	if (mNSPanel != nil)
		[mNSPanel release];
}



void GrPanel::orderFront() noexcept {
	
	[mNSPanel orderFront:nil];
}



void GrPanel::makeKeyAndOrderFront() noexcept {
	
	[mNSPanel makeKeyAndOrderFront:nil];
}



void GrPanel::runModal() noexcept {

	[NSApp runModalForWindow:mNSPanel];
}



void GrPanel::close() noexcept {

	[mNSPanel close];
}



void GrPanel::_closeButtonAction(GrComponent *component, i32_t tag, void *infoPtr) {
	
	if (infoPtr) {
		GrPanel *panel = (GrPanel *)infoPtr;
		panel->close();
	}
}



void GrPanel::addCloseButton(const char *label) noexcept {
	
	mCloseButton = addButton(100, label ? label : "Close");
	mCloseButton->setAction(_closeButtonAction, this);
}



GrButton *GrPanel::addButton(r64_t width, const char *label, i32_t tag) noexcept {
	
	GrView *rootView = getRootView();
	GrRectd rect = rootView->rect();

	if (mButtonX < 0)	// First Button
		mButtonX = rect.mWidth - mMargin - width;
	else
		mButtonX -= width + mSpacing;
	
	GrRectd buttonRect(mButtonX, rect.mHeight - mMargin - 22, width, 22);
	return (GrButton *)rootView->addComponent(new GrButton(buttonRect, label, tag));
}


