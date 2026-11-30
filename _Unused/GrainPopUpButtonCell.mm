//
//  GrainPopUpButtonCell.m
//  Grain
//
//  Created by Roald Christesen on 02.08.12.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#include "GrainPopUpButtonCell.h"
#include "GrainPopUpButton.h"
#include "GrainNSView.h"


@implementation GrainPopUpButtonCell


- (id)init
{
    self = [super init];
    if (self)
	{
    }
    
    return self;
}



- (void)drawTitleWithFrame:(NSRect)cellFrame inView:(NSView *)controlView
{
//	if (![self isBordered])
		[self drawBezelWithFrame:cellFrame inView:controlView];


	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];


	GrainNSView *view = (GrainNSView *)[[self controlView] superview];
//	bool disabled = ![self isEnabled];

	int32_t fgColorIndex = Grain::uiGetFGColorIndex([self isEnabled], false, [self isHighlighted]);

	NSMutableAttributedString *colorTitle =
		[[NSMutableAttributedString alloc] initWithAttributedString:[self attributedTitle]];

	NSRange titleRange = NSMakeRange(0, [colorTitle length]);
/*
	[colorTitle addAttribute:NSForegroundColorAttributeName
					   value:[view getColor:fgColorIndex].getNSColor()
					   range:titleRange];
*/
    [self setAttributedTitle:colorTitle];

	NSRect titleRect;
	titleRect.size = [colorTitle size];
	titleRect.origin.x = 10;
	titleRect.origin.y = round((cellFrame.size.height - titleRect.size.height) / 2) - 2;
	[colorTitle drawInRect:titleRect];

	[gc restoreGraphicsState];
}



- (void)drawBezelWithFrame:(NSRect)frame inView:(NSView *)controlView
{
    NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];


	GrainPopUpButton *popUpButton = (GrainPopUpButton *)controlView;
	GrainNSView *view = (GrainNSView *)[[self controlView] superview];
	GrainRect rect(frame);

	
	int32_t bgColorIndex = Grain::uiGetBGColorIndex([self isEnabled], false, [self isHighlighted]);
	GrainRGB bgColor = [view getColor:bgColorIndex];

	real32_t radius = [popUpButton getRadius];
	real32_t borderSize = [popUpButton getBorderSize];
	
	
	// Background

	bgColor.nsColorSet();
	GrainRect bgRect = rect;
	bgRect.inset(borderSize / 2);
	[[NSBezierPath bezierPathWithRoundedRect:bgRect.getNSRect() xRadius:radius yRadius:radius] fill];


	
	// Triangle

	NSBezierPath *bp = [NSBezierPath bezierPath];
	NSPoint p1 = NSMakePoint(frame.size.width - 12, frame.size.height / 2 + 5);
	NSPoint p2 = NSMakePoint(p1.x + 5, p1.y - 5);
	NSPoint p3 = NSMakePoint(p1.x - 5, p1.y - 5);

	int32_t fgColorIndex = Grain::uiGetFGColorIndex([self isEnabled], false, [self isHighlighted]);
	[view nsColorSet:fgColorIndex];

	[bp moveToPoint:p1];
	[bp lineToPoint:p2];
	[bp lineToPoint:p3];
	[bp closePath];
	[bp fill];
	
	
	// Border

	if (borderSize > 0.0f)
	{
		int32_t borderColorIndex = Grain::uiGetLineColor([self isEnabled]);
		GrainRGB borderColor = [view getColor:borderColorIndex];
		borderColor.nsColorSetStroke();
		GrainRect borderRect = rect;
		borderRect.inset(borderSize / 2);
		
		bp = [NSBezierPath bezierPathWithRoundedRect:borderRect.getNSRect() xRadius:radius yRadius:radius];
		[bp setLineWidth:borderSize];
		[bp stroke];
	}
	
	
	[gc restoreGraphicsState];
}



@end
