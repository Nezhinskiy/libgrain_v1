//
//  GrWindow.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.06.14.
//

#include "GrWindow.h"

#include "Gr.h"
#include "GrVec2.h"
#include "GrRect.h"
#include "GrView.h"
#include "GrApp.h"
#include "GrComponent.h"



GrWindow::GrWindow(const char *title) noexcept : GrRefOb() {
	
	GrRectd rect(0, 0, 480, 320);

	GrScreen *mainScreen = GrApp::mainScreen();
	if (mainScreen)
		rect = mainScreen->getVisibleRect();

	_init(title, rect, STYLE_DEFAULT, nullptr);
}



GrWindow::GrWindow(const char *title, const GrRectd &rect, u32_t windowStyle, GrScreen *screen) noexcept : GrRefOb() {

	_init(title, rect, windowStyle, screen);
}



GrWindow::~GrWindow() noexcept {

	if (mNSWindow)
		[mNSWindow release];
}



void GrWindow::_init(const char *title, const GrRectd &rect, u32_t windowStyle, GrScreen *screen) noexcept {
	
	BOOL nsDeferFlag = NO;
	NSScreen *nsScreen = screen ? screen->getNSScreen() : nil;
	
	NSUInteger nsWindowStyleMask = NSWindowStyleMaskBorderless;
	if (windowStyle & STYLE_TITLED)
		nsWindowStyleMask |= NSWindowStyleMaskTitled;
	if (windowStyle & STYLE_CLOSABLE)
		nsWindowStyleMask |= NSWindowStyleMaskClosable;
	if (windowStyle & STYLE_MINIATURIZABLE)
		nsWindowStyleMask |= NSWindowStyleMaskMiniaturizable;
	if (windowStyle & STYLE_RESIZABLE)
		nsWindowStyleMask |= NSWindowStyleMaskResizable;
	if (windowStyle & STYLE_UNIFIED_TITLE_AND_TOOLBAR)
		nsWindowStyleMask |= NSWindowStyleMaskUnifiedTitleAndToolbar;
	if (windowStyle & STYLE_FULL_SCREEN)
		nsWindowStyleMask |= NSWindowStyleMaskFullScreen;
	if (windowStyle & STYLE_FULL_SIZE_CONTENT_VIEW)
		nsWindowStyleMask |= NSWindowStyleMaskFullSizeContentView;
	
    
	mNSWindow = [[GrNSWindow alloc] initWithContentRect:rect.nsRect()
											   styleMask:nsWindowStyleMask
												 backing:NSBackingStoreBuffered
												   defer:nsDeferFlag
												  window:this
												  screen:nsScreen];
    
    
	setTitle(title);

	[mNSWindow setAutorecalculatesKeyViewLoop:NO];

	
	// Root View
	
	GrRectd boundsRect = bounds();

	mRootView = new GrView(boundsRect);
//	mRootView->initUiColors();
	

	GrNSView *nsView = (GrNSView *)mRootView->nsView();
	[nsView setAutoresizingMask:NSViewWidthSizable | NSViewHeightSizable];
	[mNSWindow setContentView:nsView];
}



GrRectd GrWindow::bounds() const noexcept {

	return mNSWindow != nil ? GrRectd([[mNSWindow contentView] bounds]) : GrRectd();
}



void GrWindow::setTitle(const GrString &title) noexcept {

    mTitle = title;
	[mNSWindow setTitle:[NSString stringWithUTF8String:title.utf8()]];
}



void GrWindow::orderFront() noexcept { [mNSWindow orderFront:nil]; }
void GrWindow::makeKeyWindow() noexcept { [mNSWindow makeKeyWindow]; }
void GrWindow::makeKeyAndOrderFront() noexcept { [mNSWindow makeKeyAndOrderFront:nil]; }
void GrWindow::close() noexcept { [mNSWindow close]; }
GrRectd GrWindow::rootViewBounds() const noexcept { return mRootView->boundsRect(); }



GrView *GrWindow::setView(const GrRectd &rect) noexcept {
	
	return mRootView->addView(rect);
}



bool GrWindow::hasComponent(const GrComponent *component) const noexcept {

    if (auto rootView = rootViewPtr()) {
        if (rootView->hasDescendant(component))
            return true;
    }

    return false;
}



void GrWindow::setFirstResponder(GrComponent *component) noexcept {

	if (component)
		[mNSWindow setInitialFirstResponder:component->nsView()];
}



void GrWindow::makeFirstResponder(GrComponent *component) noexcept {

	if (component)
		[mNSWindow makeFirstResponder:component->nsView()];
}



void GrWindow::becomeKeyWindow() noexcept {
    
    GrApp::setKeyWindow(this);
    
    mIsKeyWindow = true;
    
}



void GrWindow::resignFirstResponder() noexcept {

	[mNSWindow makeFirstResponder:nil];
    needsDisplay();
}



void GrWindow::needsDisplay() const noexcept {
	
	if (mRootView) {
		mRootView->needsDisplay();
	}
}



void GrWindow::firstResponderNeedsDisplay() const noexcept {
    
    if (mRootView) {
        mRootView->needsDisplay();
    }
}
