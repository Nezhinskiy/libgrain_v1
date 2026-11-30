//
//  GrNSColorPaletteView.mm
//  GrLib
//
//  Created by Roald Christesen on 11.04.15.
//

#include "GrNSColorPaletteView.h"
#include "GrColorPaletteControl.h"



@implementation GrNSColorPaletteView



- (id)initForUI:(GrComponent *)component rect:(GrRectd)rect {
    self = [super initForUI:component rect:rect];

	if (self) {
		[self registerForDraggedTypes:[NSArray arrayWithObjects:NSPasteboardTypeColor, nil]];
	}

	mColorPaletteControl = (GrColorPaletteControl *)component;
	
	return self;
}



- (BOOL)isFlipped { return mComponent->isFlippedView(); }
- (BOOL)shouldDelayWindowOrderingForEvent:(NSEvent *)nsEvent { return YES; }




- (void)mouseDown:(NSEvent *)nsEvent {

	if (!mComponent->isEnabled())
		return;
	
	[super mouseDown:nsEvent];

	GrVec2d mouseDownPos = [self convertPoint:[nsEvent locationInWindow] fromView:nil];
	i32_t wellIndex = mColorPaletteControl->wellIndexAtPos(mouseDownPos);
	if (wellIndex < 0 || wellIndex >= mColorPaletteControl->paletteLength())
		return;

	mColorPaletteControl->setMouseDownWellIndex(wellIndex);
	
	NSPasteboardItem *pasteboardItem = [NSPasteboardItem new];
	[pasteboardItem setDataProvider:self forTypes:[NSArray arrayWithObjects:NSPasteboardTypeColor, nil]];
	
	NSDraggingItem *dragItem = [[NSDraggingItem alloc] initWithPasteboardWriter:pasteboardItem];
	[pasteboardItem release];
	
	NSImage *contentImage = [NSImage imageWithSize:NSMakeSize(24, 24) flipped:NO drawingHandler:^BOOL(NSRect dstRect)
	{
		NSRect imageRect = NSInsetRect(dstRect, 2, 2);
		NSBezierPath *path = [NSBezierPath bezierPathWithRoundedRect:imageRect
															 xRadius:2
															 yRadius:2];
		[path setLineWidth:2.0];
        NSColor *nsStrokeColor = [[NSColor darkGrayColor] colorWithAlphaComponent:0.5];
        NSColor *nsFillColor = mColorPaletteControl->mouseDownWellColor().createNSColor();
        [nsStrokeColor setStroke];
		[nsFillColor setFill];
		[path fill];
		[path stroke];
        [nsStrokeColor release];
        [nsFillColor release];
        [path release];
		return YES;
	}];


	NSRect dragImageFrame = NSMakeRect(mouseDownPos.mX - 12, mouseDownPos.mY - 12, 24, 24);
	[dragItem setDraggingFrame:dragImageFrame contents:contentImage];
	id source = (id <NSDraggingSource>) self;
	[self beginDraggingSessionWithItems:@[dragItem] event:nsEvent source:source];
	
	[self setNeedsDisplay:YES];
}



- (NSDragOperation)draggingEntered:(id <NSDraggingInfo>)sender {

	if (!mComponent->isEnabled())
		return NSDragOperationNone;

	mColorPaletteControl->_setDraggingEntered(true);
	return NSDragOperationCopy;
}



- (NSDragOperation)draggingUpdated:(id <NSDraggingInfo>)sender {

	if (!mComponent->isEnabled())
		return NSDragOperationNone;
	

	CGPoint point = [self convertPoint:[NSEvent mouseLocation] fromView:nil];
	GrVec2d pos(point.x, point.y);

	i32_t index = mColorPaletteControl->wellIndexAtPos(pos);
	mColorPaletteControl->_setMouseWellIndex(index);

	return NSDragOperationCopy;
}



- (void)draggingExited:(id <NSDraggingInfo>)sender {
	
	mColorPaletteControl->_setDraggingEntered(false);
	mColorPaletteControl->_setMouseWellIndex(-1);
}



- (BOOL)prepareForDragOperation:(id <NSDraggingInfo>)sender {

	if (!mComponent->isEnabled())
		return NO;
		
	mColorPaletteControl->_setDraggingEntered(false);
	
	// Check to see if we can accept the data

	return YES;
}



- (BOOL)performDragOperation:(id <NSDraggingInfo>)sender {

	i32_t wellIndex = mColorPaletteControl->mouseWellIndex();
	
	if ([sender draggingSource] != self) {

//		NSDragOperation sourceDragMask = [sender draggingSourceOperationMask];
		NSPasteboard *pasteboard = [sender draggingPasteboard];

		if ([[pasteboard types] containsObject:NSPasteboardTypeColor]) {

			GrRGB color([NSColor colorFromPasteboard:pasteboard]);
			mColorPaletteControl->setWellColor(wellIndex, color);
			mColorPaletteControl->fireAction();
			mColorPaletteControl->setMouseWellIndex(-1);
			return YES;
		}
	}
	else {
		if (wellIndex != mColorPaletteControl->mouseDownWellIndex()) {

			mColorPaletteControl->swapWellAtIndex(wellIndex, mColorPaletteControl->mouseDownWellIndex());
			mColorPaletteControl->setMouseWellIndex(-1);
			return YES;
		}
	}

	mColorPaletteControl->setMouseWellIndex(-1);
	return NO;
}



- (NSDragOperation)draggingSession:(NSDraggingSession *)session sourceOperationMaskForDraggingContext:(NSDraggingContext)context {

	switch (context) {
		case NSDraggingContextOutsideApplication:
			return NSDragOperationCopy;

		case NSDraggingContextWithinApplication:
		default:
			return NSDragOperationCopy;
			break;
	}
}



- (void)pasteboard:(NSPasteboard *)sender item:(NSPasteboardItem *)item provideDataForType:(NSString *)type {

	if ([type compare:NSPasteboardTypeColor] == NSOrderedSame) {
		
		GrRGB color = mColorPaletteControl->wellColor(mColorPaletteControl->mouseDownWellIndex());
		NSColor *nsColor = color.createNSColor_sRGB();
		[nsColor writeToPasteboard:sender];
        [nsColor release];
	}
}



@end
