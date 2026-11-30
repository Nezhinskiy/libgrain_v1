//
//  GrNSMetalView.mm
//  GrLib
//
//  Created by Roald Christesen on 16.06.21.
//

#include "GrNSMetalView.h"
#include "GrMetalView.h"
#include "GrComponent.h"
#include "GrMat4.h"

#import "GrNSWindow.h"



@implementation GrNSMetalView



- (id)initForUI:(GrComponent *)component rect:(GrRectd)rect {

    mComponent = (GrMetalView *)component;

    self = [super initWithFrame:rect.cgRect() device:GrApp::metalDevice()];

    mComponent->_setMetalDevice(self.device);

    _mMetalLayer = (CAMetalLayer *)self.layer;
    _mMetalLayer.device = self.device;
    _mMetalLayer.pixelFormat = MTLPixelFormatBGRA8Unorm;
    _mMetalLayer.opaque = false;

    self.colorPixelFormat = _mMetalLayer.pixelFormat;
    self.depthStencilPixelFormat = MTLPixelFormatDepth32Float;
    self.sampleCount = 4;
    self.clearDepth = 1.0;

    mComponent->_setMetalCommandQueue([self.device newCommandQueue]);
    mComponent->_setDepthAttachmentPixelFormat(self.depthStencilPixelFormat);

    return self;
}



- (void)dealloc {

    
    // TODO: Release the commandQueue!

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

    NSTrackingAreaOptions trackingAreaOptions =
        NSTrackingInVisibleRect |
        NSTrackingCursorUpdate |
        NSTrackingMouseEnteredAndExited |
        NSTrackingMouseMoved |
        NSTrackingActiveAlways;        // NSTrackingActiveInKeyWindow
    
    mTrackingArea = [[NSTrackingArea alloc] initWithRect:self.bounds options:trackingAreaOptions owner:self userInfo:nil];
    [self addTrackingArea:mTrackingArea];
    //    [mTrackingArea release];        // TODO: Is this correct?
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

    if (mComponent->isKeyComponent()) {
        mComponent->resignFirstResponder();
        mComponent->needsDisplay();
        return YES;
    }

    return NO;
}



- (void)insertText:(id)string {
    
    mComponent->insertText([string UTF8String]);
}



- (void)drawRect:(NSRect)dirtyRect {

    if (mComponent->isRectUsable())
        mComponent->metalDraw(GrRectd(dirtyRect));
}



- (id <CAMetalDrawable>)getCurrentDrawable { return self.currentDrawable; }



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
//        GrWindow *window = [nsWindow window];    TODO:?
    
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
 *    Drag and drop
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
                
//        NSDragOperation sourceDragMask = [sender draggingSourceOperationMask];    TODO:?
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


@synthesize description;
@synthesize hash;
@synthesize superclass;



@end
