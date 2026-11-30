//
//  GrainNSPopUpWindow.mm
//  GrainLib
//
//  Created by Roald Christesen on 17.01.16.
//
//

#import "GrainNSPopUpWindow.h"



@implementation GrainNSPopUpWindow



- (id)initForUI {
	
	self = [super initWithContentRect:NSMakeRect(0, 0, 100, 100)
							styleMask:NSBorderlessWindowMask
							  backing:NSBackingStoreBuffered
								defer:NO];
	if (self != nil) {
		[self setAlphaValue:1.0];
		[self setOpaque:NO];
	}
	
	[self setDelegate:(id)self];

	return self;
}



- (BOOL)canBecomeKeyWindow { return YES; }
- (void)windowDidBecomeKey:(NSNotification *)notification { }
- (void)windowDidResignKey:(NSNotification *)notification { [self orderOut:self]; }


- (void)mouseDown:(NSEvent *)theEvent { }




@end
