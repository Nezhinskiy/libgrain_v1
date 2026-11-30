//
//  GrNSPopoverView.cpp
//  GrLib
//
//  Created by Roald Christesen on 03.05.17.
//

#include "GrNSPopoverView.h"



@implementation GrNSPopoverRootView



- (void)viewDidMoveToWindow {
	
	NSView *superView = [[self.window contentView] superview];
	mView = [[GrNSPopoverView alloc] initWithFrame:superView.bounds];
	mView.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable;
	[mView setBGColor:mBGColor];
	[superView addSubview:mView positioned:NSWindowBelow relativeTo:superView];
	[super viewDidMoveToWindow];
}



- (void)setBGColor:(GrRGB)color {
	
	mBGColor = color;
	[mView setBGColor:color];
}



@end



@implementation GrNSPopoverView



- (void)setBGColor:(GrRGB)color {
	
	mBGColor = color;
}



- (void)drawRect:(NSRect)dirtyRect {

    NSColor *color = mBGColor.createNSColor();
    [color set];
	NSRectFill(self.bounds);
    [color release];
}


@end
