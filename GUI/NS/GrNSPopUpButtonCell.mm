//
//  GrPopUpButtonCell.mm
//  GrLib
//
//  Created by Roald Christesen on 02.08.12.
//

#include "GrNSPopUpButtonCell.h"
#include "GrNSPopUpButton.h"
#include "GrNSView.h"
#include "GrGraphicContext.h"
#include "GrComponent.h"
#include "GrLook.h"



@implementation GrNSPopUpButtonCell



- (void)drawTitleWithFrame:(NSRect)frame inView:(NSView *)controlView {

	GrNSPopUpButton *nsPopUpButton = (GrNSPopUpButton *)controlView;
	GrComponent *component = [nsPopUpButton getComponent];
	
	GrLook *look = component->look();
	if (look) {
		GrGraphicContext context(component);
		
		GrRectd textRect(frame);
		textRect.insetLeft(10);
		look->drawPopUpText(context, (GrPopUpButton *)component, textRect, [[self title] UTF8String]);
	}
}



- (void)drawBezelWithFrame:(NSRect)frame inView:(NSView *)controlView {

	GrNSPopUpButton *nsPopUpButton = (GrNSPopUpButton *)controlView;
	GrComponent *component = [nsPopUpButton getComponent];

	GrLook *look = component->look();
	if (look) {
		GrGraphicContext context(component);
		look->drawPopUpBezel(context, (GrPopUpButton *)component);
	}
}



@end
