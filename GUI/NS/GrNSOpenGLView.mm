//
//  GrNSOpenGLView.mm
//  GrLib
//
//  Created by Roald Christesen on 06.08.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//

#include "GrNSOpenGLView.h"
#include "GrOpenGLView.h"
#include "GrApp.h"
#include "GrColor.h"
#include "GrView.h"
#include "GrEvent.h"
#include "GrTimeStamp.h"
#include "GrGLFrameBuffer.h"

#import <OpenGL/gl3.h>



@implementation GrNSOpenGLView



- (id)initForUI:(GrComponent *)component rect:(GrRect)rect {

	ivComponent = (GrOpenGLView *)component;
	
	GrOpenGLView *openGLView = (GrOpenGLView *)component;

	self = [super initWithFrame:rect.getNSRect()];

	NSTrackingAreaOptions options =
		NSTrackingInVisibleRect |
		NSTrackingCursorUpdate |
		NSTrackingMouseEnteredAndExited |
		NSTrackingMouseMoved |
		NSTrackingActiveInKeyWindow;
	
	NSTrackingArea *area = [[NSTrackingArea alloc] initWithRect:self.bounds options:options owner:self userInfo:nil];
	[self addTrackingArea:area];
	
	
	NSOpenGLPixelFormatAttribute pixelFormatAttributes[100];
	NSOpenGLPixelFormatAttribute *a = pixelFormatAttributes;
	*a++ = NSOpenGLPFAOpenGLProfile;
	*a++ = NSOpenGLProfileVersion3_2Core;
	*a++ = NSOpenGLPFAMultisample;
	*a++ = NSOpenGLPFASampleBuffers;
	*a++ = 1;
	*a++ = NSOpenGLPFASamples;
	*a++ = 4;
	if (openGLView->getDepthBufferFlag()) {
		*a++ = NSOpenGLPFADepthSize;
		switch(openGLView->getDepthBufferBits()) {
			case 32:
				*a++ = 32;
				break;
			default:
				*a++ = 24;
				break;
		}
	}
	*a++ = NSOpenGLPFAColorSize;
	*a++ = 64;
	*a++ = NSOpenGLPFAAlphaSize;
	*a++ = 16;
	*a++ = NSOpenGLPFAAccelerated;
	*a++ = NSOpenGLPFADoubleBuffer;
	*a++ = 0;


	
	ivOpenGLContext = [[GrNSOpenGLContext alloc] initWithAttributes:pixelFormatAttributes shareContext:nil];

	[self setPixelFormat:[ivOpenGLContext pixelFormat]];

	
	// Synchronize buffer swaps with vertical refresh rate
	GLint swapInt = 1;
	[ivOpenGLContext setValues:&swapInt forParameter:NSOpenGLCPSwapInterval];
	
	// Create a display link capable of being used with all active displays
	CVDisplayLinkCreateWithActiveCGDisplays(&ivDisplayLink);
	
	// Set the renderer output callback function
	CVDisplayLinkSetOutputCallback(ivDisplayLink, &MyDisplayLinkCallback, self);
	
	// Set the display link for the current renderer
	CGLContextObj cglContext = [ivOpenGLContext CGLContextObj];
	CGLPixelFormatObj cglPixelFormat = [[ivOpenGLContext pixelFormat] CGLPixelFormatObj];
	CVDisplayLinkSetCurrentCGDisplayFromOpenGLContext(ivDisplayLink, cglContext, cglPixelFormat);


	return self;
}



- (CVReturn)getFrameForTime:(const CVTimeStamp *)outputTime {

	GrTimeStamp timeStamp(outputTime->hostTime / 1000000);
	ivComponent->animationDraw(timeStamp);
	return kCVReturnSuccess;
}



// This is the renderer output callback function

static CVReturn MyDisplayLinkCallback(CVDisplayLinkRef displayLink, const CVTimeStamp *now, const CVTimeStamp *outputTime, CVOptionFlags flagsIn, CVOptionFlags *flagsOut, void *displayLinkContext) {
	
	CVReturn result = [(GrNSOpenGLView *)displayLinkContext getFrameForTime:outputTime];
	return result;
}



- (BOOL)start {
	
	CVDisplayLinkStop(ivDisplayLink);
	CVDisplayLinkStart(ivDisplayLink);
	return TRUE;
}



- (BOOL)stop {
	
	CVDisplayLinkStop(ivDisplayLink);
	return TRUE;
}



- (BOOL)isRunning {
	
	return CVDisplayLinkIsRunning(ivDisplayLink);
}



- (void)timerFired:(id)sender {

	[self setNeedsDisplay:YES];
}



- (void)dealloc {
	
	CVDisplayLinkRelease(ivDisplayLink);	// Release the display link
	
	if (ivOpenGLContext)
		[ivOpenGLContext release];
	
	NSArray *trackingAreas = [self trackingAreas];
	for (NSTrackingArea *a in trackingAreas)
		[self removeTrackingArea:a];

	[super dealloc];
}



- (void)cursorUpdate:(NSEvent *)nsEvent { [[NSCursor arrowCursor] set]; }


- (BOOL)acceptsFirstMouse:(NSEvent *)nsEvent { return ivComponent->acceptsFirstMouse(); }
- (BOOL)acceptsFirstResponder { return ivComponent->canGetFocus(); }
- (BOOL)canBecomeKeyView { return ivComponent->canGetFocus(); }
- (BOOL)isFlipped { return ivComponent->isFlippedView(); }
- (BOOL)isOpaque { return ivComponent->isInvisible(); }



- (BOOL)resignFirstResponder {
	
	if ([self canBecomeKeyView]) {
		[self setNeedsDisplay:YES];
		return YES;
	}
	
	return NO;
}



- (BOOL)becomeFirstResponder {
	
	if ([self canBecomeKeyView]) {
		[self setNeedsDisplay:YES];
		return YES;
	}
	
	return NO;
}



- (void)drawRect:(NSRect)dirtyRect {
/* Todo
	[super drawRect:dirtyRect];
	
	if (ivComponent) {

		ivComponent->_setSize(_bounds.size.width, _bounds.size.height);
		
		if (_bounds.size.width > 0 && _bounds.size.height > 1) {

			GrRect rect(dirtyRect);
			ivComponent->updateBeforeDrawing(rect);
	
			[self.openGLContext makeCurrentContext];
//			[super prepareOpenGL];

//			glEnable(GL_FRAMEBUFFER_SRGB_EXT);

			GrRect _dirtyRect(dirtyRect);
			((GrOpenGLView *)ivComponent)->clear(_dirtyRect);
			ivComponent->draw(_dirtyRect);
		
			[[self openGLContext] flushBuffer];
		}
	}
 */
}



- (void)mouseEntered:(NSEvent *)nsEvent {	ivComponent->_handleNSEvent(self, nsEvent); }
- (void)mouseExited:(NSEvent *)nsEvent { ivComponent->_handleNSEvent(self, nsEvent); }
- (void)mouseMoved:(NSEvent *)nsEvent { ivComponent->_handleNSEvent(self, nsEvent); }
- (void)mouseDown:(NSEvent *)nsEvent { ivComponent->_handleNSEvent(self, nsEvent); }
- (void)mouseDragged:(NSEvent *)nsEvent { ivComponent->_handleNSEvent(self, nsEvent); }
- (void)mouseUp:(NSEvent *)nsEvent { ivComponent->_handleNSEvent(self, nsEvent); }
- (void)rightMouseDown:(NSEvent *)nsEvent { ivComponent->_handleNSEvent(self, nsEvent); }
- (void)rightMouseDragged:(NSEvent *)nsEvent { ivComponent->_handleNSEvent(self, nsEvent); }
- (void)rightMouseUp:(NSEvent *)nsEvent { ivComponent->_handleNSEvent(self, nsEvent); }
- (void)scrollWheel:(NSEvent *)nsEvent { ivComponent->_handleNSEvent(self, nsEvent); }
- (void)magnifyWithEvent:(NSEvent *)nsEvent { ivComponent->_handleNSEvent(self, nsEvent); }
- (void)rotateWithEvent:(NSEvent *)nsEvent { ivComponent->_handleNSEvent(self, nsEvent); }



- (void)keyDown:(NSEvent *)nsEvent {

	NSString *keyCharacters = [nsEvent charactersIgnoringModifiers];
	int32_t keyCharactersCount = (int32_t)[keyCharacters length];

	if (keyCharactersCount > 0 ) {
		int32_t keyChar = (int32_t)[keyCharacters characterAtIndex:0];
	
		if (keyCharactersCount == 1) {
			switch (keyChar) {
				case NSTabCharacter:
					[[self window] selectNextKeyView:self];
					return;
				
				case NSBackTabCharacter:
					[[self window] selectPreviousKeyView:self];
					return;
			}
		}
	}
	
	ivComponent->_handleNSEvent(self, nsEvent);
}


@end
