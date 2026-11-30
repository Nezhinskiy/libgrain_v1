//
//  GrainPopUpWindow.mm
//  GrainLib
//
//  Created by Roald Christesen on 17.01.16.
//
//

#include "GrainPopUpWindow.h"
#include "GrainPopUpMenu.h"
#include "GrainView.h"



GrainPopUpWindow::GrainPopUpWindow() {
	
	ivNSPopUpWindow = [[GrainNSPopUpWindow alloc] initForUI];
	[ivNSPopUpWindow setLevel: NSStatusWindowLevel];

	ivRect.set(0, 0, 100, 100);
	ivRootView = nullptr;
	
	ivMouseEventMonitor = nil;
}



GrainPopUpWindow::~GrainPopUpWindow() {
	
	if (ivNSPopUpWindow != nil)
		[ivNSPopUpWindow release];
}



void GrainPopUpWindow::setView(GrainView *view) {
	ivRootView = view;
	if (view != nullptr) {
		[ivNSPopUpWindow setContentView:view->getNSView()];
	}
}



void GrainPopUpWindow::show(GrainRect rect) {

	NSEventMask eventMask = NSLeftMouseDownMask | NSLeftMouseDraggedMask;
	ivMouseEventMonitor = [NSEvent addLocalMonitorForEventsMatchingMask:eventMask handler:^(NSEvent *nsEvent)
	{
		if (ivRootView != nullptr) {

			if (ivRootView->isClass(GrainClassID::GrainPopUpMenuView) && ([nsEvent type] == NSLeftMouseDragged)) {
				GrainUIEvent event(ivRootView->getNSView(), nsEvent);
				ivRootView->handleMouseDrag(&event);
			}
			else if (ivRootView->getNSWindow() == [nsEvent window]) {
				GrainUIEvent event(ivRootView->getNSView(), nsEvent);
				ivRootView->handleMouseDown(&event);
			}
			else
				hide();
		}
		else
			hide();

		return (NSEvent *)nil;
	}];
 
	
	ivRect = rect;
	ivRootView->setDimensions(ivRect.ivWidth, ivRect.ivHeight);

	[ivNSPopUpWindow setFrame:ivRect.getNSRect() display:YES];
	[ivNSPopUpWindow orderFrontRegardless];
	[ivNSPopUpWindow makeKeyWindow];
	
	[ivNSPopUpWindow display];
	[ivNSPopUpWindow setHasShadow:NO];
	[ivNSPopUpWindow setHasShadow:YES];
}



void GrainPopUpWindow::hide() {
	[NSEvent removeMonitor:ivMouseEventMonitor];
	[ivNSPopUpWindow orderOut:nil];
}



void GrainPopUpWindow::setY(real32_t y) {
	
	ivRect.ivY = y;
	
	[ivNSPopUpWindow setFrame:ivRect.getNSRect() display:YES];
	[ivNSPopUpWindow orderFrontRegardless];
	[ivNSPopUpWindow makeKeyWindow];
	
	[ivNSPopUpWindow display];
	[ivNSPopUpWindow setHasShadow:NO];
	[ivNSPopUpWindow setHasShadow:YES];
}



void GrainPopUpWindow::moveY(real32_t y) {
	setY(ivRect.ivY + y);
}


