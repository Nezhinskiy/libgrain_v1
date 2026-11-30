//
//  GrainSeparator.mm
//  Grain
//
//  Created by Roald Christesen on 04.02.14.
//  Copyright 2014 Roald Christesen. All rights reserved.
//


#include "GrainSeparator.h"
#include "GrainNSView.h"



@implementation GrainSeparator



- (id)initForUI:(GrainRect)rect
{
	return [self initWithFrame:rect.getNSRect()];
}



- (id)initWithFrame:(NSRect)frame
{
    self = [super initWithFrame:frame];
    if (self)
	{
		_color.set(-1.0f, 0.0f, 0.0f);
	}
    
    return self;
}



- (void)setColor:(GrainRGB *)color
{
	_color = *color;
}



- (GrainRGB)getColor
{
	if (_color.r < 0.0)
	{
		GrainNSView *parentView = (GrainNSView *)[self superview];
		return [parentView getColor:Grain::UI_COLOR_LINE];
	}

	return _color;
}



- (void)drawRect:(NSRect)dirtyRect
{
	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];

	[gc setShouldAntialias:NO];
	
	NSRect rect = _bounds;
	if (rect.size.width > rect.size.height)
	{
		// Horizontal line
		rect.origin.y = (int)(rect.size.height / 2);
		rect.size.height = 1.0;
	}
	else
	{
		// Vertical line
		rect.origin.x = (int)(rect.size.width / 2);
		rect.size.width = 1.0;
	}

	[self getColor].nsColorSet();
	NSRectFill(rect);

	[gc restoreGraphicsState];
}



@end
