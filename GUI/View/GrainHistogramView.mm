//
//  GrainHistogramView.mm
//  Grain
//
//  Created by Roald Christesen on 25.01.13.
//  Copyright 2012 Roald Christesen. All rights reserved.
//


#import "GrainHistogramView.h"


#import "GrainColor.h"
#import "GrainUtils.h"
#import "ApplicationServices/ApplicationServices.h"



@implementation GrainHistogramView



- (id)initWithFrame:(NSRect)frame 
{
    self = [super initWithFrame:frame];
    if (self)
	{
        // Initialization code here.

		_histogram = nullptr;
	}
    return self;
}



- (NSBezierPath *)buildPath:(uint16_t)componentIndex
{
	if (componentIndex >= _histogram->componentCount)
		return nullptr;

	int32_t resolution = _histogram->resolution;
	real32_t *v = &_histogram->values[componentIndex];
	real32_t xMax = (real32_t)_bounds.size.width - 1;
	real32_t yMax = (real32_t)_bounds.size.height - 1 - 10;

	
	NSBezierPath *line = [NSBezierPath bezierPath];

	[line moveToPoint:NSMakePoint(0.0f, *v * yMax)];
	for (int i = 1; i < resolution; i++)
	{
		float x = (float)i / (float)(resolution - 1) * xMax;
		float y = *v * yMax;
		[line lineToPoint:NSMakePoint(x, y)];
		v += _histogram->componentCount;
	}
	[line lineToPoint:NSMakePoint(xMax, 0.0f)];
	[line lineToPoint:NSMakePoint(0.0f, 0.0f)];
	[line closePath];
	
	return line;
}



- (void)drawRect:(NSRect)dirtyRect
{
    NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	CGContextRef cgc = (CGContextRef)[gc graphicsPort];    
	[gc saveGraphicsState];

//	[super drawRect:dirtyRect];
	

	[[NSColor blackColor] set];
	NSRectFill(_bounds);


	if (_histogram != nullptr)
	{
		NSBezierPath *redLine = [self buildPath:GrainHistogram::COMPONENT_RED];
		NSBezierPath *greenLine = [self buildPath:GrainHistogram::COMPONENT_GREEN];
		NSBezierPath *blueLine = [self buildPath:GrainHistogram::COMPONENT_BLUE];

		
		CGContextSetBlendMode(cgc, kCGBlendModeScreen);

		[redLine setLineWidth:1.0];
		NSColor *color = [NSColor colorWithCalibratedRed:0.8f green:0.0f blue:0.0f alpha:1.0f];
		[color setFill];
		[redLine fill];

		[greenLine setLineWidth:1.0];
		color = [NSColor colorWithCalibratedRed:0.0f green:0.8f blue:0.0f alpha:1.0f];
		[color setFill];
		[greenLine fill];

		[blueLine setLineWidth:1.0];
		color = [NSColor colorWithCalibratedRed:0.0f green:0.0f blue:0.8f alpha:1.0f];
		[color setFill];
		[blueLine fill];

//		color = [NSColor colorWithCalibratedRed:0.0f green:0.0f blue:0.8f alpha:1.0f];
//		[color setStroke];
//		[blueLine stroke];
	}

	
    [gc restoreGraphicsState];
}



- (void)setHistogram:(GrainHistogram *)histogram
{
	_histogram = histogram;
}


@end
