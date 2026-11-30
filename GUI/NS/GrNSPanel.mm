//
//  GrNSPanel.mm
//  GrLib
//
//  Created by Roald Christesen on 02.06.14.
//

#include "GrNSPanel.h"

#include "Gr.h"
#include "GrVec2.h"
#include "GrNSView.h"
#include "GrPanel.h"



@implementation GrNSPanel



- (id)initWithContentRect:(NSRect)contentRect styleMask:(NSUInteger)aStyle backing:(NSBackingStoreType)bufferingType defer:(BOOL)flag panel:(GrPanel *)panel screen:(NSScreen *)screen {

	GrNSPanel *nsPanel = [super initWithContentRect:contentRect styleMask:aStyle backing:bufferingType defer:flag screen:screen];


	SEL selector = @selector(closePanel);
	NSNotificationCenter *notificationCenter = [NSNotificationCenter defaultCenter];
	[notificationCenter addObserver:self selector:selector name:NSWindowDidResignKeyNotification object:self];
	[notificationCenter addObserver:self selector:selector name:NSWindowDidResignMainNotification object:self];


	[nsPanel setFloatingPanel:YES];
	[nsPanel setHidesOnDeactivate:YES];
	
	mPanel = panel;
	return (id)nsPanel;
}



- (void)dealloc {
	[super dealloc];
}



- (BOOL)canBecomeKeyWindow {
	if (mPanel)
		return mPanel->canBecomeKeyWindow();

	return NO;
}



- (void)closePanel {
	[self close];
}



@end
