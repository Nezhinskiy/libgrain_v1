//
//  GrPopover.cpp
//  GrLib
//
//  Created by Roald Christesen on 04.05.17.
//

#include "GrPopover.h"



GrPopover::GrPopover() noexcept : GrOb() {

	_mRootView = [[[GrNSPopoverRootView alloc] initWithFrame:NSMakeRect(0, 0, 200, 100)] retain];
	_mViewController = [[[NSViewController alloc] init] retain];
	[_mViewController setView:_mRootView];

	_mNSPopover = [[[NSPopover alloc] init] retain];
	[_mNSPopover setContentSize:NSMakeSize(200.0, 100.0)];
	[_mNSPopover setBehavior:NSPopoverBehaviorTransient];
	[_mNSPopover setAnimates:NO];
	[_mNSPopover setContentViewController:_mViewController];
}



GrPopover::~GrPopover() noexcept {

	[_mRootView release];
	[_mViewController release];
	[_mNSPopover release];
}



void GrPopover::setView(GrView *view) noexcept {
	
	if (view) {
		[_mRootView addSubview:view->nsView()];
		[_mRootView setFrame:view->nsRect()];
		[_mRootView setBGColor:view->uiColor(Gr::UI_COLOR_VIEW)];
		[_mNSPopover setContentSize:NSMakeSize(view->width(), view->height())];
	}
}



void GrPopover::setBehavior(Behavior behavior) noexcept {
	
	switch (behavior) {
		case Behavior::ApplicationDefined:
			[_mNSPopover setBehavior: NSPopoverBehaviorApplicationDefined];
			break;

		case Behavior::Transient:
			[_mNSPopover setBehavior: NSPopoverBehaviorTransient];
			break;

		case Behavior::Semitransient:
			[_mNSPopover setBehavior: NSPopoverBehaviorSemitransient];
			break;
	}
}



void GrPopover::showRelativeToComponent(GrComponent *component) noexcept {

	if (component) {
		[_mNSPopover showRelativeToRect:[component->nsView() bounds]
								  ofView:component->nsView()
						   preferredEdge:NSMinYEdge];
	}
}



void GrPopover::close() noexcept {
	
	[_mNSPopover close];
}



