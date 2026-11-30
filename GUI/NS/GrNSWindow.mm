//
//  GrNSWindow.cpp
//  GrLib
//
//  Created by Roald Christesen on 02.06.14.
//

#import "GrNSWindow.h"

#include "Gr.h"
#include "GrVec2.h"
#include "GrNSView.h"
#include "GrView.h"
#include "GrWindow.h"



@implementation GrNSWindow



- (id)initWithContentRect:(NSRect)contentRect styleMask:(NSUInteger)aStyle backing:(NSBackingStoreType)bufferingType defer:(BOOL)flag window:(GrWindow *)window screen:(NSScreen *)screen {
	
	GrNSWindow *nsWindow = [super initWithContentRect:contentRect styleMask:aStyle backing:bufferingType defer:flag screen:screen];

	[nsWindow setDelegate:(id)nsWindow];
	[nsWindow setReleasedWhenClosed:FALSE];
    [nsWindow setCollectionBehavior:NSWindowCollectionBehaviorParticipatesInCycle];
    
	mWindow = window;
    
	return (id)nsWindow;
}



- (void)dealloc {

	[super dealloc];
}



- (BOOL)canBecomeKeyWindow {
	
	return mWindow->canBecomeKeyWindow();
}



- (void)becomeKeyWindow {

    GrApp::setKeyWindow(mWindow);

    //    mWindow->becomeKeyWindow();
    
    // TODO: Optimization, only draw Component, which lost the focus
//    GrApp::allWindowsNeedsDisplay();
}




- (void)windowDidResize:(NSNotification *)notification {
	
	r32_t contentWidth = ((NSView *)self.contentView).frame.size.width;
	r32_t contentHeight = ((NSView *)self.contentView).frame.size.height;
	GrView *rootView = mWindow->rootViewPtr();
	rootView->setRect(0, 0, contentWidth, contentHeight);
}



- (GrWindow *)getWindow {
    
    return mWindow;
}



@end
