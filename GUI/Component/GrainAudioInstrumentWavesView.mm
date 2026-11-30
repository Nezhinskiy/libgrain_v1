//
//  GrainAudioInstrumentWavesView.mm
//  Grain
//
//  Created by Roald Christesen on 30.05.15.
//  Copyright 2015 Roald Christesen. All rights reserved.
//



#include "GrainAudioInstrumentWavesView.h"
#include "GrainAudioInstrumentWave.h"
#include "GrainColor.h"
#include "Grain.h"
#include "GrainNSView.h"
#include "GrainApp.h"



@implementation GrainAudioInstrumentWavesView



- (id)initForUI:(GrainRect)rect
{
    [self initWithFrame:rect.getNSRect()];

    return self;
}



- (id)initWithFrame:(NSRect)frame
{
	[super initWithFrame:frame];
    if (self)
	{
		_instrument = nullptr;
	}

	return self;
}



- (void)drawRect:(NSRect)dirtyRect
{
	NSGraphicsContext *gc = [NSGraphicsContext currentContext];
	[gc saveGraphicsState];


	GrainRect rect(_bounds);
	
	GrainRGB bgColor(1, 0, 0);
	[self fillRoundedRect:&rect radius:3.0f];


	[gc restoreGraphicsState];
}



- (void)handleMouseDown:(NSEvent *)event
{
}



- (void)handleMouseDragged:(NSEvent *)event
{
}



- (void)handleMouseUp:(NSEvent *)event
{
}



- (void)setInstrument:(GrainAudioInstrumentWave *)instrument
{
	if (_instrument != instrument)
	{
		_instrument = instrument;
		[self setNeedsDisplay:YES];
	}
}




@end
