//
//  GrNSView.mm
//  GrLib
//
//  Created by Roald Christesen on 06.08.12.
//

#include "GrNSView.h"
#include "GrComponent.h"


#import "GrNSWindow.h"



@implementation GrNSView



- (id)initForUI:(GrComponent *)component rect:(GrRectd)rect {

	mComponent = component;

	self = [super initWithFrame:rect.nsRect()];

    [self setClipsToBounds: TRUE];

	return self;
}



- (void)dealloc {

	NSArray *trackingAreas = [self trackingAreas];
	for (NSTrackingArea *a in trackingAreas)
		[self removeTrackingArea:a];
	
	[super dealloc];
}



- (BOOL)acceptsFirstMouse:(NSEvent *)nsEvent { return mComponent->acceptsFirstMouse(); }
- (BOOL)acceptsFirstResponder { return mComponent->canGetFocus(); }
- (BOOL)canBecomeKeyView { return mComponent->canGetFocus(); }
- (BOOL)isFlipped { return mComponent->isFlippedView(); }
- (BOOL)isOpaque { return mComponent->isOpaque(); }

- (void)cursorUpdate:(NSEvent *)nsEvent { [[NSCursor arrowCursor] set]; }


- (void) viewWillMoveToWindow:(NSWindow *)newWindow {

	// TODO:?
	// Setup a new tracking area when the view is added to the window.
	
//	NSTrackingArea* trackingArea = [[NSTrackingArea alloc] initWithRect:[self bounds] options: (NSTrackingMouseEnteredAndExited | NSTrackingActiveAlways) owner:self userInfo:nil];
//	[self addTrackingArea:trackingArea];
	
	//
	
	NSTrackingAreaOptions trackingAreaOptions =
		NSTrackingInVisibleRect |
		NSTrackingCursorUpdate |
		NSTrackingMouseEnteredAndExited |
		NSTrackingMouseMoved |
		NSTrackingActiveAlways;		// NSTrackingActiveInKeyWindow
	
	mTrackingArea = [[NSTrackingArea alloc] initWithRect:self.bounds options:trackingAreaOptions owner:self userInfo:nil];
	[self addTrackingArea:mTrackingArea];
	//	[mTrackingArea release];

}



- (BOOL)becomeFirstResponder {
	
	if ([self canBecomeKeyView]) {
		mComponent->becomeFirstResponder();
		mComponent->needsDisplay();
		return YES;
	}
	
	return NO;
}



- (BOOL)resignFirstResponder {

    [super resignFirstResponder];

    if (mComponent->isKeyComponent()) {
		mComponent->resignFirstResponder();
		mComponent->needsDisplay();
		return YES;
	}

	return NO;
}



- (BOOL)canResignFirstResponder {
    
    return YES;
}



- (void)insertText:(id)string {
	
	mComponent->insertText([string UTF8String]);
}



- (void)drawRect:(NSRect)dirtyRect {
	
	[super drawRect:dirtyRect];

	if (mComponent) {

		GrRectd rect(dirtyRect);
		mComponent->updateBeforeDrawing(rect);
        if (mComponent->isRectUsable())
            mComponent->draw(rect);
	}
}



- (void)mouseEntered:(NSEvent *)nsEvent {
	
	if (mComponent->isHandlingMouseMoved()) {
		mRememberAcceptingMouseEvents = [[self window] acceptsMouseMovedEvents];
		[[self window] setAcceptsMouseMovedEvents:YES];
	}

	mComponent->_handleNSEvent(self, nsEvent);
}



- (void)mouseExited:(NSEvent *)nsEvent {

	if (mComponent->isHandlingMouseMoved()) {
		[[self window] setAcceptsMouseMovedEvents:mRememberAcceptingMouseEvents];
	}

	mComponent->_handleNSEvent(self, nsEvent);
}



- (void)mouseMoved:(NSEvent *)nsEvent {

	if (mComponent->isHandlingMouseMoved()) {
		mComponent->_handleNSEvent(self, nsEvent);
	}
}



- (void)mouseDown:(NSEvent *)nsEvent { mComponent->_handleNSEvent(self, nsEvent); }
- (void)mouseDragged:(NSEvent *)nsEvent { mComponent->_handleNSEvent(self, nsEvent); }
- (void)mouseUp:(NSEvent *)nsEvent { mComponent->_handleNSEvent(self, nsEvent); }
- (void)rightMouseDown:(NSEvent *)nsEvent { mComponent->_handleNSEvent(self, nsEvent); }
- (void)rightMouseDragged:(NSEvent *)nsEvent { mComponent->_handleNSEvent(self, nsEvent); }
- (void)rightMouseUp:(NSEvent *)nsEvent { mComponent->_handleNSEvent(self, nsEvent); }
- (void)scrollWheel:(NSEvent *)nsEvent { mComponent->_handleNSEvent(self, nsEvent); }
- (void)magnifyWithEvent:(NSEvent *)nsEvent { mComponent->_handleNSEvent(self, nsEvent); }

- (void)rotateWithEvent:(NSEvent *)nsEvent { mComponent->_handleNSEvent(self, nsEvent); }

- (void)keyDown:(NSEvent *)nsEvent {

    NSString *keyCharacters = [nsEvent charactersIgnoringModifiers];
	i32_t keyCharactersCount = (i32_t)[keyCharacters length];
	
	if (keyCharactersCount > 0) {
		
		i32_t keyChar = (i32_t)[keyCharacters characterAtIndex:0];
		GrNSWindow *nsWindow = (GrNSWindow *)[self window];
//		GrWindow *window = [nsWindow window];	TODO:?
	
		if (keyCharactersCount == 1) {
			switch (keyChar) {
				case NSTabCharacter:
					[nsWindow selectNextKeyView:self];
					return;

				case NSBackTabCharacter:
					[nsWindow selectPreviousKeyView:self];
					return;
			}
		}
	}
	
	mComponent->_handleNSEvent(self, nsEvent);
}



/*
 *	Drag and drop
 *
 ********************************************************************************/



- (NSDragOperation)draggingEntered:(id <NSDraggingInfo>)sender {

	if (mComponent->isEnabled()) {
		mComponent->setDragEntered(true);
		mComponent->handleDraggingEntered();
		return NSDragOperationCopy;
	}
	else
		return NSDragOperationNone;
}



- (NSDragOperation)draggingUpdated:(id <NSDraggingInfo>)sender {
	
	if (mComponent->isEnabled()) {
		mComponent->handleDraggingUpdated();
		return NSDragOperationCopy;
	}
	else
		return NSDragOperationNone;
}



- (void)draggingExited:(id <NSDraggingInfo>)sender {

	if (mComponent->isEnabled()) {
		mComponent->setDragEntered(false);
		mComponent->handleDraggingExited();
	}
}



- (BOOL)prepareForDragOperation:(id <NSDraggingInfo>)sender {

	mComponent->setDragEntered(false);
	mComponent->needsDisplay();
	return YES;
}



- (BOOL)performDragOperation:(id <NSDraggingInfo>)sender {
	
	if ([sender draggingSource] != self) {
				
//		NSDragOperation sourceDragMask = [sender draggingSourceOperationMask];	TODO:?
		NSPasteboard *pasteboard = [sender draggingPasteboard];

		if ([[pasteboard types] containsObject:NSPasteboardTypeFileURL]) {
			
			NSArray<Class> *classes = @[[NSURL class]];
			NSDictionary *options = @{};
			NSArray<NSURL*> *urls = [pasteboard readObjectsForClasses:classes options:options];
			i32_t n = (i32_t)[urls count];
			if (n > 0) {

                GrStringList resultFilePaths(n);
                for (i32_t i = 0; i < n; i++) {
                    resultFilePaths.add([[[urls objectAtIndex:i] path] UTF8String]);
                }

				mComponent->filesDropped(resultFilePaths);
			}

			return YES;
		}
	}
	
	return NO;
}



@end
