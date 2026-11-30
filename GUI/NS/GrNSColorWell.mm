//
//  GrNSColorWell.mm
//  GrLib
//
//  Created by Roald Christesen on 10.04.15.
//

#include "GrNSColorWell.h"
#include "GrColorWell.h"



@implementation GrNSColorWell



- (id)initForUI:(GrColorWell *)colorWell {
	
	mComponent = colorWell;

	self = [super initWithFrame:colorWell->nsRect()];
	[self registerForDraggedTypes:[NSArray arrayWithObjects:NSPasteboardTypeColor, nil]];
	
	return self;
}



- (BOOL)acceptsFirstMouse:(NSEvent *)nsEvent { return YES; }
- (BOOL)isFlipped { return YES; }


- (void)drawRect:(NSRect)dirtyRect {
	mComponent->draw(GrRectd(dirtyRect));
}



- (BOOL)shouldDelayWindowOrderingForEvent:(NSEvent *)nsEvent {
	return YES;
}



- (void)mouseDown:(NSEvent *)nsEvent {

	if (!mComponent->isEnabled())
		return;

	
	mComponent->_handleNSEvent(self, nsEvent);

	NSPasteboardItem *pasteboardItem = [NSPasteboardItem new];
	[pasteboardItem setDataProvider:self forTypes:[NSArray arrayWithObjects:NSPasteboardTypeColor, nil]];

	NSDraggingItem *dragItem = [[NSDraggingItem alloc] initWithPasteboardWriter:pasteboardItem];
	[pasteboardItem release];

	NSImage *contentImage = [NSImage imageWithSize:NSMakeSize(24, 24) flipped:NO drawingHandler:^BOOL(NSRect dstRect) {
		NSRect imageRect = NSInsetRect(dstRect, 2, 2);
		NSBezierPath *path = [NSBezierPath bezierPathWithRoundedRect:imageRect xRadius:2 yRadius:2];
		[path setLineWidth:2.0];
        NSColor *fillColor = mComponent->color().createNSColor();
        NSColor *strokeColor = [[NSColor darkGrayColor] colorWithAlphaComponent:0.5];
        [fillColor setFill];
        [strokeColor setStroke];
		[path fill];
		[path stroke];
        [fillColor release];
        [strokeColor release];
		return YES;
	}];
	
	GrVec2d mouseDownPos = [self convertPoint:[nsEvent locationInWindow] fromView:nil];
	
	NSRect dragImageFrame = NSMakeRect(mouseDownPos.mX - 12, mouseDownPos.mY - 12, 24, 24);
	[dragItem setDraggingFrame:dragImageFrame contents:contentImage];
	id source = (id <NSDraggingSource>) self;
	[self beginDraggingSessionWithItems:@[dragItem] event:nsEvent source:source];

	[self setNeedsDisplay:YES];
}



- (NSDragOperation)draggingEntered:(id <NSDraggingInfo>)sender {

	if (mComponent->isEnabled()) {
		mComponent->setDragEntered(true);
		[self setNeedsDisplay: YES];
		return NSDragOperationCopy;
	}
	else
		return NSDragOperationNone;
}



- (void)draggingExited:(id <NSDraggingInfo>)sender {

	if (mComponent->isEnabled()) {
		mComponent->setDragEntered(false);
		[self setNeedsDisplay: YES];
	}
}



- (BOOL)prepareForDragOperation:(id <NSDraggingInfo>)sender {

	mComponent->setDragEntered(false);
	[self setNeedsDisplay: YES];
	return YES;	// Check to see if we can accept the data
}



- (BOOL)performDragOperation:(id <NSDraggingInfo>)sender {
	if ([sender draggingSource] != self) {

//		NSDragOperation sourceDragMask = [sender draggingSourceOperationMask];
		NSPasteboard *pasteboard = [sender draggingPasteboard];

		if ([[pasteboard types] containsObject:NSPasteboardTypeColor]) {
			mComponent->setColor(GrRGB([NSColor colorFromPasteboard:pasteboard]));
			[self setNeedsDisplay:YES];
			mComponent->fireAction();
			return YES;
		}
	}

	return NO;
}



- (NSDragOperation)draggingSession:(NSDraggingSession *)session sourceOperationMaskForDraggingContext:(NSDraggingContext)context {
	switch (context) {
		case NSDraggingContextOutsideApplication:
			return NSDragOperationGeneric;

		case NSDraggingContextWithinApplication:
		default:
			return NSDragOperationCopy;
			break;
	}
}



- (void)pasteboard:(NSPasteboard *)sender item:(NSPasteboardItem *)item provideDataForType:(NSString *)type {

	if (mComponent->isEnabled()) {
		if ([type compare:NSPasteboardTypeColor] == NSOrderedSame) {
			NSColor *nsColor = mComponent->color().createNSColor_sRGB();
			[nsColor writeToPasteboard:sender];
            [nsColor release];
			mComponent->transmit();
		}
	}
}



@end
