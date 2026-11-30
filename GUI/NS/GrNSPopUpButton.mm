//
//  GrPopUpButton.mm
//  GrLib
//
//  Created by Roald Christesen on 16.02.14.
//

#include "GrNSPopUpButton.h"
#include "GrNSPopUpButtonCell.h"
#include "GrPopUpButton.h"
#include "GrApp.h"
#include "GrRect.h"
#include "GrComponent.h"



@implementation GrNSPopUpButton



- (id)initForUI:(GrComponent *)component rect:(GrRectd)rect {
	
	mComponent = component;
	mNSPopUpButtonCell = nil;
	
	self = [super initWithFrame:rect.nsRect() pullsDown:true];
	if (self) {
		mNSPopUpButtonCell = [[GrNSPopUpButtonCell alloc] init];
		[mNSPopUpButtonCell setBordered:NO];
		[self setCell:mNSPopUpButtonCell];
	}

	return self;
}



- (void)dealloc {
	
	if (mNSPopUpButtonCell != nil)
		[mNSPopUpButtonCell release];
	
	[super dealloc];
}


/* Todo
- (void)drawRect:(NSRect)dirtyRect {
	
	if (mComponent) {
		
		GrRectd rect(dirtyRect);
		
 mComponent->_setSize(_bounds.size.width, _bounds.size.height);
 mComponent->updateBeforeDrawing(rect);
		
 mComponent->draw(rect);
	}
}
*/

- (GrComponent *)getComponent { return mComponent; }



- (void)itemAction:(id)sender {
	((GrPopUpButton *)mComponent)->_itemAction((i32_t)[(NSMenuItem *)sender tag]);
}



@end
