//
//  GrNSSplitView.mm
//  libgrain
//
//  Created by Roald Christesen on 06.08.12.
//

#include "GrNSSplitView.h"
#include "GrSplitView.h"



@implementation GrNSSplitView



- (id)initForUI:(GrComponent *)component rect:(GrRectd)rect {

	mComponent = component;
	
	self = [super initWithFrame:rect.getNSRect()];
//	[self setDividerStyle:NSSplitViewDividerStyleThin];
//	[self setDividerStyle:NSSplitViewDividerStyleThick];
	[self setDelegate:(id)self];

	return self;
}



- (CGFloat)dividerThickness {
	
	return 8.0;
}



- (void)drawRect:(NSRect)dirtyRect {

	[super drawRect:dirtyRect];
	mComponent->draw(GrRectd(dirtyRect));
}



- (void)splitViewDidResizeSubviews:(NSNotification *)notification {

	((GrSplitView *)mComponent)->_updateSizes();
}



- (CGFloat)splitView:(NSSplitView *)splitView constrainSplitPosition:(CGFloat)proposedPosition ofSubviewAt:(NSInteger)dividerIndex {
    
    return proposedPosition;
}



@end
